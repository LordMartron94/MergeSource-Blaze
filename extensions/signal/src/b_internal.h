#pragma once

#include <nexus.h>

#include "../blaze_signal.h"

/* Summary: the segment length of a plan, and whether it transforms reals. */
extern size_t blaze_fourier_plan_length_get(const BFourierPlan *plan, BFourierKind *kind);
