# Stage parameter updates and store Adam’s second moment as a root

Blaze stages gradient and Adam updates in caller scratch so a failed step
cannot partially change parameters or optimizer state. Adam stores the
square root of its second moment and updates it with
`hypot(sqrt(beta2)*root, sqrt(1-beta2)*g)` to avoid overflow or underflow
from squaring the gradient. Callers retain control of rates, batches and
stopping rules.

## Consequences

Gradient steps need D scratch slots and Adam needs 3D plus a `hypot` per
coordinate. Reconstructing the second moment by squaring the root can
still overflow.
