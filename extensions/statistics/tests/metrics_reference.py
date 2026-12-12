#!/usr/bin/env python3
"""Compare Blaze metrics with scikit-learn."""
import argparse
import ctypes as C
import warnings
from pathlib import Path

import numpy as np
import sklearn
from sklearn import metrics

POINTER = C.POINTER(C.c_double)
WORDS = C.POINTER(C.c_uint32)


class Matrix(C.Structure):
    _fields_ = [('elements', POINTER), ('rows', C.c_uint32), ('columns', C.c_uint32), ('row_stride', C.c_size_t), ('capacity', C.c_size_t)]


def doubles(*names):
    class Filled(C.Structure):
        _fields_ = [(name, C.c_double) for name in names]

    return Filled


Regression = doubles('mse', 'rmse', 'mae', 'maximum', 'mape', 'r2', 'explained')
Classification = doubles('accuracy', 'balanced', 'precision', 'recall', 'f1', 'weighted', 'matthews', 'kappa')
Ranking = doubles('auc', 'ap')
Probability = doubles('loss', 'brier')
Agreement = doubles('ari', 'nmi', 'homogeneity', 'completeness', 'v', 'fmi')
Dispersion = doubles('db', 'ch')


class Class(C.Structure):
    _fields_ = [('precision', C.c_double), ('recall', C.c_double), ('f1', C.c_double), ('support', C.c_uint64)]


def data(array):
    return array.ctypes.data_as(POINTER)


def words(array):
    return array.ctypes.data_as(WORDS)


def view(array):
    return Matrix(data(array), array.shape[0], array.shape[1], array.shape[1], array.size)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('library', type=Path)
    library = C.CDLL(str(parser.parse_args().library.resolve()))
    rng = np.random.default_rng(20261212)
    checks = 0
    warnings.filterwarnings('ignore')

    def api(name, *arguments):
        function = getattr(library, 'blaze_metrics_' + name)
        function.restype = C.c_int
        function.argtypes = arguments
        return function

    U64 = C.POINTER(C.c_uint64)
    regression = api('regression_compute', POINTER, POINTER, POINTER, C.c_size_t, C.POINTER(Regression))
    confusion = api('confusion_compute', WORDS, WORDS, C.c_size_t, C.c_uint32, U64)
    classification = api('classification_compute', U64, C.c_uint32, C.POINTER(Class), C.POINTER(Classification))
    ranking = api('ranking_compute', POINTER, WORDS, C.c_size_t, POINTER, C.c_size_t, C.POINTER(Ranking))
    probability = api('probability_compute', C.POINTER(Matrix), WORDS, C.POINTER(Probability))
    agreement = api('agreement_compute', WORDS, WORDS, C.c_size_t, C.c_uint32, C.c_uint32, POINTER, C.c_size_t, C.POINTER(Agreement))
    silhouette = api('silhouette_compute', C.POINTER(Matrix), WORDS, C.c_uint32, POINTER, POINTER, C.c_size_t, POINTER)
    dispersion = api('dispersion_compute', C.POINTER(Matrix), WORDS, C.c_uint32, POINTER, C.c_size_t, C.POINTER(Dispersion))

    def close(actual, expected, tolerance=1e-10):
        nonlocal checks
        np.testing.assert_allclose(actual, expected, rtol=tolerance, atol=tolerance, equal_nan=True)
        checks += 1

    for trial in range(400):
        rows = int(rng.integers(3, 200))
        y = np.ascontiguousarray(rng.normal(size=rows) * 3 + 1)
        p = np.ascontiguousarray(y + rng.normal(size=rows) * rng.uniform(0, 2) + rng.normal())
        w = np.ascontiguousarray(rng.random(rows)) if trial % 2 else None
        out = Regression()
        assert regression(data(y), data(p), None if w is None else data(w), rows, C.byref(out)) == 0
        close(out.mse, metrics.mean_squared_error(y, p, sample_weight=w))
        close(out.rmse, np.sqrt(metrics.mean_squared_error(y, p, sample_weight=w)))
        close(out.mae, metrics.mean_absolute_error(y, p, sample_weight=w))
        close(out.maximum, metrics.max_error(y, p))
        close(out.mape, metrics.mean_absolute_percentage_error(y, p, sample_weight=w))
        close(out.r2, metrics.r2_score(y, p, sample_weight=w))
        close(out.explained, metrics.explained_variance_score(y, p, sample_weight=w))

        classes = int(rng.integers(2, 7))
        truth = np.ascontiguousarray(rng.integers(classes, size=rows), np.uint32)
        guess = np.ascontiguousarray(np.where(rng.random(rows) < 0.6, truth, rng.integers(classes, size=rows)), np.uint32)
        table = np.zeros((classes, classes), np.uint64)
        assert confusion(words(truth), words(guess), rows, classes, table.ctypes.data_as(U64)) == 0
        np.testing.assert_array_equal(table, metrics.confusion_matrix(truth, guess, labels=range(classes)))
        per_class, summary = (Class * classes)(), Classification()
        assert classification(table.ctypes.data_as(U64), classes, per_class, C.byref(summary)) == 0
        precision, recall, f1, support = metrics.precision_recall_fscore_support(truth, guess, labels=range(classes), zero_division=0)
        close([c.precision for c in per_class], precision)
        close([c.recall for c in per_class], recall)
        close([c.f1 for c in per_class], f1)
        close([c.support for c in per_class], support)
        close(summary.accuracy, metrics.accuracy_score(truth, guess))
        close(summary.balanced, metrics.balanced_accuracy_score(truth, guess))
        close(summary.precision, metrics.precision_score(truth, guess, average='macro', zero_division=0))
        close(summary.recall, metrics.recall_score(truth, guess, average='macro', zero_division=0))
        close(summary.f1, metrics.f1_score(truth, guess, average='macro', zero_division=0))
        close(summary.weighted, metrics.f1_score(truth, guess, average='weighted', zero_division=0))
        close(summary.matthews, metrics.matthews_corrcoef(truth, guess))
        close(summary.kappa, metrics.cohen_kappa_score(truth, guess))

        labels = np.ascontiguousarray(rng.permutation(np.arange(rows) % 2), np.uint32)
        scores = np.ascontiguousarray(labels * rng.uniform(0, 1) + rng.normal(size=rows))
        if trial % 3 == 0:
            scores = np.round(scores)  # many ties, including both signs of zero
        workspace, ranked = np.zeros(3 * rows), Ranking()
        assert ranking(data(scores), words(labels), rows, data(workspace), workspace.size, C.byref(ranked)) == 0
        close(ranked.auc, metrics.roc_auc_score(labels, scores))
        close(ranked.ap, metrics.average_precision_score(labels, scores))

        chances = np.ascontiguousarray(rng.dirichlet(np.ones(classes), rows))
        truth[:classes if rows >= classes else 0] = np.arange(classes if rows >= classes else 0)
        judged = Probability()
        assert probability(view(chances), words(truth), C.byref(judged)) == 0
        close(judged.loss, metrics.log_loss(truth, chances, labels=range(classes)))
        close(judged.brier, ((chances - np.eye(classes)[truth]) ** 2).sum(1).mean())

        found = int(rng.integers(1, 7))
        other = np.ascontiguousarray(rng.integers(found, size=rows) if trial % 2 else truth % found, np.uint32)
        workspace = np.zeros(classes * found + 2 * (classes + found))
        agreed = Agreement()
        assert agreement(words(truth), words(other), rows, classes, found, data(workspace), workspace.size, C.byref(agreed)) == 0
        close(agreed.ari, metrics.adjusted_rand_score(truth, other))
        close(agreed.nmi, metrics.normalized_mutual_info_score(truth, other), 1e-9)
        close(agreed.homogeneity, metrics.homogeneity_score(truth, other), 1e-9)
        close(agreed.completeness, metrics.completeness_score(truth, other), 1e-9)
        close(agreed.v, metrics.v_measure_score(truth, other), 1e-9)
        close(agreed.fmi, metrics.fowlkes_mallows_score(truth, other))

        clusters = int(rng.integers(2, min(rows, 8)))
        columns = int(rng.integers(1, 6))
        x = np.ascontiguousarray(rng.normal(size=(rows, columns)))
        groups = np.ascontiguousarray(rng.permutation(np.arange(rows) % clusters), np.uint32)
        if trial % 4 == 0:
            clusters = rows - 1  # clusters of one
            groups = np.ascontiguousarray(rng.permutation(np.arange(rows) % clusters), np.uint32)
        workspace, each, mean = np.zeros(rows * clusters + clusters), np.zeros(rows), np.zeros(1)
        assert silhouette(view(x), words(groups), clusters, data(each), data(workspace), workspace.size, data(mean)) == 0
        close(each, metrics.silhouette_samples(x, groups), 1e-7)
        close(mean[0], metrics.silhouette_score(x, groups), 1e-7)
        workspace, spread = np.zeros(clusters * columns + 2 * clusters + columns), Dispersion()
        assert dispersion(view(x), words(groups), clusters, data(workspace), workspace.size, C.byref(spread)) == 0
        close(spread.db, metrics.davies_bouldin_score(x, groups), 1e-7)
        close(spread.ch, metrics.calinski_harabasz_score(x, groups), 1e-9)

    print(f'Metric checks passed: {checks}; NumPy {np.__version__}, scikit-learn {sklearn.__version__}')


if __name__ == '__main__':
    main()
