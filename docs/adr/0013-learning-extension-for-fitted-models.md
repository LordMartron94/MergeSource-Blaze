# Put fitted models in the learning extension

Following the [domain split (ADR 0011)](0011-core-with-optional-domain-extensions.md),
Blaze puts regression and PCA in `Blaze::Learning` so clients computing
means or quantiles need no optimizer dependency. Learning uses the core
and `Blaze::Optimization` for logistic regression’s Newton method.
Each family has its own system and returns fitted arrays in caller storage
using borrowed matrices and scratch.
