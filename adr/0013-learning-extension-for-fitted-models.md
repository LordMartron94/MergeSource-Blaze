# 0013. A learning extension for fitted models

## Status
*Accepted*

## Context and Problem Statement
The roadmap adds models fitted to data: regression, principal components, and later clustering, classifiers and time
series. Extensions are split by meaning, and none of the existing ones means this.

## Decision Outcome
`extensions/learning/` with `Blaze::Learning` and `blaze_learning.h`. It depends on the core and on
`Blaze::Optimization`, whose Newton method fits logistic regression. Each model family is a system of its own
(`blaze_regression_*`, `blaze_pca_*`). Calls take borrowed matrices and caller scratch and keep no model object: the
fitted model is the arrays the caller owns.

Putting these in statistics was the alternative. It would make every consumer of a mean or a quantile load the fitted
models and the optimizers too.

## Consequences
One more target and header. The next families (clustering, classifiers) join here.

## Related Decisions
Follows [0011](./0011-core-with-optional-domain-extensions.md).
