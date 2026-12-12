#!/usr/bin/env python3
"""Compare Blaze trees, forests and boosting with scikit-learn and a brute-force split search."""
import argparse
import ctypes as C
from pathlib import Path

import numpy as np
import sklearn
from sklearn.ensemble import GradientBoostingRegressor, RandomForestClassifier
from sklearn.tree import DecisionTreeClassifier, DecisionTreeRegressor

POINTER = C.POINTER(C.c_double)
WORDS = C.POINTER(C.c_uint32)


class Matrix(C.Structure):
    _fields_ = [('elements', POINTER), ('rows', C.c_uint32), ('columns', C.c_uint32), ('row_stride', C.c_size_t), ('capacity', C.c_size_t)]


class Node(C.Structure):
    _fields_ = [('feature', C.c_uint32), ('left', C.c_uint32), ('threshold', C.c_double)]


class Options(C.Structure):
    _fields_ = [('maximum_depth', C.c_uint32), ('minimum_leaf', C.c_uint32), ('features_per_split', C.c_uint32), ('seed', C.c_uint64)]


class Data(C.Structure):
    _fields_ = [('observations', C.POINTER(Matrix)), ('targets', POINTER), ('labels', WORDS), ('classes', C.c_uint32)]


class Model(C.Structure):
    _fields_ = [('nodes', C.POINTER(Node)), ('values', POINTER), ('node_counts', WORDS), ('tree_count', C.c_uint32),
                ('node_capacity', C.c_uint32), ('outputs', C.c_uint32), ('base', C.c_double), ('scale', C.c_double)]


def data(array):
    return array.ctypes.data_as(POINTER)


def view(array):
    return Matrix(data(array), array.shape[0], array.shape[1], array.shape[1], array.size)


class Blaze:
    def __init__(self, path):
        library = C.CDLL(str(path.resolve()))

        def api(name, *arguments):
            function = getattr(library, name)
            function.restype = C.c_int
            function.argtypes = arguments
            return function

        self.capacity = api('blaze_tree_node_capacity_get', C.c_uint32, C.c_uint32, C.c_uint32, WORDS)
        self.size = api('blaze_tree_workspace_count_get', C.c_uint32, C.c_uint32, C.c_uint32, C.c_uint32, C.c_uint32, C.POINTER(C.c_size_t))
        self.forest = api('blaze_tree_forest_fit', C.POINTER(Data), C.c_int, C.POINTER(Options), C.c_int, C.POINTER(Model), POINTER,
                          C.c_size_t, C.c_void_p)
        self.boost = api('blaze_tree_boost_fit', C.POINTER(Data), C.c_int, C.c_double, C.c_double, C.POINTER(Options), C.POINTER(Model),
                         POINTER, C.c_size_t)
        self.predict = api('blaze_tree_model_predict', C.POINTER(Model), C.POINTER(Matrix), C.POINTER(Matrix))

    def model(self, rows, columns, classes, trees, options):
        capacity = C.c_uint32()
        assert self.capacity(rows, options.maximum_depth, options.minimum_leaf, C.byref(capacity)) == 0
        outputs = max(classes, 1)
        nodes = (Node * (trees * capacity.value))()
        values = np.zeros(trees * capacity.value * outputs)
        counts = np.zeros(trees, np.uint32)
        model = Model(nodes, data(values), counts.ctypes.data_as(WORDS), trees, capacity.value, outputs, 0, 0)
        needed = C.c_size_t()
        assert self.size(rows, columns, outputs, capacity.value, 1, C.byref(needed)) == 0
        model.keep = (nodes, values, counts)
        return model, np.zeros(needed.value)

    def evaluate(self, model, x):
        out = np.zeros((x.shape[0], model.outputs))
        assert self.predict(C.byref(model), C.byref(view(x)), C.byref(view(out))) == 0
        return out


def compare_trees(model, tree, x, y, classes, name):
    """Walk both trees; where the splits differ their gains must tie. Returns (nodes compared, ties)."""

    def impurity_score(rows):
        if name == 'squared_error':
            return y[rows].sum() ** 2 / len(rows)
        counts = np.bincount(y[rows], minlength=classes).astype(float)
        if name == 'gini':
            return (counts ** 2).sum() / len(rows)
        counts = counts[counts > 0]
        return (counts * np.log(counts / len(rows))).sum()

    def gain(rows, feature, threshold):
        goes = x[rows, feature] <= threshold
        return impurity_score(rows[goes]) + impurity_score(rows[~goes]) - impurity_score(rows)

    compared = ties = 0
    stack = [(0, 0, np.arange(len(x)))]
    while stack:
        mine, theirs, rows = stack.pop()
        node = model.nodes[mine]
        leaf = node.feature == 0xFFFFFFFF
        other_leaf = tree.children_left[theirs] < 0
        values = np.array([model.values[mine * model.outputs + output] for output in range(model.outputs)])
        expected = y[rows].mean(keepdims=True) if name == 'squared_error' else np.bincount(y[rows], minlength=classes) / len(rows)
        np.testing.assert_allclose(values, expected, rtol=1e-10, atol=1e-10)
        compared += 1
        if leaf or other_leaf:
            if leaf != other_leaf:
                # One side stopped where the other made a split that gains nothing.
                split = (node.feature, node.threshold) if other_leaf else (tree.feature[theirs], tree.threshold[theirs])
                assert abs(gain(rows, *split)) <= 1e-9, (name, 'split against leaf', gain(rows, *split))
                ties += 1
            continue
        feature, threshold = tree.feature[theirs], tree.threshold[theirs]
        if np.array_equal(x[rows, node.feature] <= node.threshold, x[rows, feature] <= threshold):
            goes = x[rows, node.feature] <= node.threshold
            stack.append((node.left, tree.children_left[theirs], rows[goes]))
            stack.append((node.left + 1, tree.children_right[theirs], rows[~goes]))
        else:
            ours, reference = gain(rows, node.feature, node.threshold), gain(rows, feature, threshold)
            np.testing.assert_allclose(ours, reference, rtol=1e-9, atol=1e-10, err_msg=f'{name}: splits differ and do not tie')
            ties += 1
    return compared, ties


def verify_boost(model, x, y, rounds, rate, penalty, depth, minimum):
    """Check logistic boosting tree by tree: each split reaches the best gain over all splits, each leaf is the Newton step.

    Equal gains are common here (equal weights in the first round), so the trees are verified rather than rebuilt.
    Returns the training scores the verified trees add up to.
    """
    base = np.log(y.mean() / (1 - y.mean()))
    np.testing.assert_allclose(model.base, base, rtol=1e-12)
    scores = np.full(len(y), base)

    for tree in range(rounds):
        chance = 1 / (1 + np.exp(-scores))
        g, h = y - chance, chance * (1 - chance)
        first = tree * model.node_capacity
        stack = [(0, 0, np.arange(len(y)))]
        while stack:
            index, level, rows = stack.pop()
            node = model.nodes[first + index]
            total, weight = g[rows].sum(), h[rows].sum()
            parent = total * total / (weight + penalty)
            slack = 1e-9 * max(1, parent)
            best = -np.inf
            if level < depth and np.ptp(g[rows]) + np.ptp(h[rows]) > 0 and len(rows) >= 2 * minimum:
                for column in range(x.shape[1]):
                    order = rows[np.argsort(x[rows, column], kind='stable')]
                    left = np.cumsum(g[order])[:-1]
                    behind = np.cumsum(h[order])[:-1]
                    gains = left ** 2 / (behind + penalty) + (total - left) ** 2 / (weight - behind + penalty) - parent
                    allowed = x[order[1:], column] > x[order[:-1], column]
                    allowed[:minimum - 1] = False
                    allowed[len(rows) - minimum:] = False
                    if allowed.any():
                        best = max(best, gains[allowed].max())
            if node.feature == 0xFFFFFFFF:
                assert best <= slack, ('a leaf where a split gains', best)
                value = rate * total / (weight + penalty)
                np.testing.assert_allclose(model.values[first + index], value, rtol=1e-9, atol=1e-11)
                scores[rows] += model.values[first + index]
                continue
            goes = x[rows, node.feature] <= node.threshold
            assert min(goes.sum(), (~goes).sum()) >= minimum
            gain = g[rows[goes]].sum() ** 2 / (h[rows[goes]].sum() + penalty)
            gain += g[rows[~goes]].sum() ** 2 / (h[rows[~goes]].sum() + penalty) - parent
            assert gain >= best - slack, ('not the best split', gain, best)
            stack.append((node.left, level + 1, rows[goes]))
            stack.append((node.left + 1, level + 1, rows[~goes]))
    return scores


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('library', type=Path)
    blaze = Blaze(parser.parse_args().library)
    rng = np.random.default_rng(20261212)
    checks = ties = 0

    for trial in range(120):
        rows, columns = int(rng.integers(80, 600)), int(rng.integers(1, 7))
        x = np.ascontiguousarray(rng.random((rows, columns)).astype(np.float32).astype(np.float64))
        options = Options(int(rng.integers(1, 5)), int(rng.integers(5, 12)), 0, trial)
        classes = int(rng.integers(2, 5))
        signal = x @ rng.normal(size=columns) * 3
        labels = np.ascontiguousarray(np.minimum((np.abs(signal + rng.normal(size=rows))).astype(np.int64), classes - 1), np.uint32)
        labels[:classes] = np.arange(classes)
        targets = np.ascontiguousarray(signal + rng.normal(size=rows))
        source = view(x)
        package = Data(C.pointer(source), data(targets), labels.ctypes.data_as(WORDS), classes)
        for criterion, name in enumerate(['squared_error', 'gini', 'entropy']):
            model, workspace = blaze.model(rows, columns, 0 if criterion == 0 else classes, 1, options)
            assert blaze.forest(C.byref(package), criterion, C.byref(options), 0, C.byref(model), data(workspace), workspace.size, None) == 0
            kind = DecisionTreeRegressor if criterion == 0 else DecisionTreeClassifier
            reference = kind(criterion=name, max_depth=options.maximum_depth, min_samples_leaf=options.minimum_leaf, random_state=0)
            reference.fit(x, targets if criterion == 0 else labels)
            blaze.evaluate(model, x)
            compared, tied = compare_trees(model, reference.tree_, x, targets if criterion == 0 else labels.astype(np.int64),
                                           0 if criterion == 0 else classes, name)
            checks += compared
            ties += tied

        if trial % 3 == 0:
            rate = float(rng.uniform(0.05, 0.6))
            model, workspace = blaze.model(rows, columns, 0, 12, options)
            assert blaze.boost(C.byref(package), 0, rate, 0.0, C.byref(options), C.byref(model), data(workspace), workspace.size) == 0
            reference = GradientBoostingRegressor(n_estimators=12, learning_rate=rate,
                                                  max_depth=options.maximum_depth, min_samples_leaf=options.minimum_leaf, random_state=0)
            np.testing.assert_allclose(blaze.evaluate(model, x)[:, 0], reference.fit(x, targets).predict(x), rtol=1e-8, atol=1e-8)
            checks += 1

        if trial % 4 == 0:
            binary = np.ascontiguousarray(labels > 0, np.uint32)
            if 0 < binary.sum() < rows:
                package = Data(C.pointer(source), None, binary.ctypes.data_as(WORDS), 2)
                penalty = float(rng.uniform(0.5, 2))
                model, workspace = blaze.model(rows, columns, 0, 6, options)
                assert blaze.boost(C.byref(package), 1, 0.3, penalty, C.byref(options), C.byref(model), data(workspace),
                                   workspace.size) == 0
                expected = verify_boost(model, x, binary.astype(float), 6, 0.3, penalty, options.maximum_depth, options.minimum_leaf)
                np.testing.assert_allclose(blaze.evaluate(model, x)[:, 0], expected, rtol=1e-8, atol=1e-8)
                checks += 1

    # A forest should be about as good on unseen data as scikit-learn's.
    worst = 0.0
    for trial in range(12):
        rows, columns = 1500, 8
        x = np.ascontiguousarray(rng.random((2 * rows, columns)))
        weights = rng.normal(size=columns)
        labels = np.ascontiguousarray((x @ weights + 0.3 * rng.normal(size=2 * rows) > np.median(x @ weights)), np.uint32)
        options = Options(0, 1, 3, trial)
        train = np.ascontiguousarray(x[:rows])
        source = view(train)
        package = Data(C.pointer(source), None, labels[:rows].ctypes.data_as(WORDS), 2)
        model, workspace = blaze.model(rows, columns, 2, 100, options)
        assert blaze.forest(C.byref(package), 1, C.byref(options), 1, C.byref(model), data(workspace), workspace.size, None) == 0
        test = np.ascontiguousarray(x[rows:])
        ours = (blaze.evaluate(model, test).argmax(1) == labels[rows:]).mean()
        theirs = RandomForestClassifier(100, max_features=3, random_state=trial).fit(train, labels[:rows]).score(test, labels[rows:])
        worst = max(worst, theirs - ours)
        assert ours > theirs - 0.02, (trial, ours, theirs)
        checks += 1

    print(f'Tree checks passed: {checks}, {ties} tied splits; largest forest accuracy shortfall {worst:.4f}; scikit-learn {sklearn.__version__}')


if __name__ == '__main__':
    main()
