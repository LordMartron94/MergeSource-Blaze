#include <nexus.h>

#include "../blaze.h"

/*
Summary: evaluate one embedded Gauss-Kronrod interval with error rescaling.
*/
static boolean b_calculus_intervalf32(BFunctionf32 *function, const void *context, real32 left, real32 right, BCalculusIntervalf32 *out,
                                      uint32 *evaluations) {
  static const real32 nodes[8]         = {(real32)0.991455371120812639206854697526329, (real32)0.949107912342758524526189684047851,
                                          (real32)0.864864423359769072789712788640926, (real32)0.741531185599394439863864773280788,
                                          (real32)0.586087235467691130294144838258730, (real32)0.405845151377397166906606412076961,
                                          (real32)0.207784955007898467600689403773245, (real32)0};
  static const real32 weights[8]       = {(real32)0.022935322010529224963732008058970, (real32)0.063092092629978553290700663189204,
                                          (real32)0.104790010322250183839876322541518, (real32)0.140653259715525918745189590510238,
                                          (real32)0.169004726639267902826583426598550, (real32)0.190350578064785409913256402421014,
                                          (real32)0.204432940075298892414161999234649, (real32)0.209482141084727828012999174891714};
  static const real32 gauss_weights[4] = {(real32)0.129484966168869693270611432679082, (real32)0.279705391489276667901467771423780,
                                          (real32)0.381830050505118944950369775488975, (real32)0.417959183673469387755102040816327};
  real32              center;
  real32              half;
  real32              middle_value;
  real32              minus_values[7];
  real32              plus_values[7];
  real32              gauss;
  real32              kronrod;
  real32              absolute;
  real32              deviation;
  real32              mean;
  real32              pair;
  real32              error;
  real32              ratio;
  real32              floor_error;
  uint32              i;

  center = blaze_numerics_midpointf32(left, right);

  if (left < 0 && right > REAL32_MAX_VAL + left) {
    half = (right * 0.5F) - (left * 0.5F);
  } else {
    half = (right - left) * 0.5F;
  }

  middle_value = function(center, context);
  (*evaluations)++;

  if (!(middle_value >= -REAL32_MAX_VAL && middle_value <= REAL32_MAX_VAL)) {
    return FALSE;
  }

  gauss    = gauss_weights[3] * middle_value;
  kronrod  = weights[7] * middle_value;
  absolute = weights[7] * blaze_numerics_fabsf32(middle_value);

  for (i = 0; i < 7; i++) {
    minus_values[i] = function(center - (half * nodes[i]), context);
    (*evaluations)++;
    plus_values[i] = function(center + (half * nodes[i]), context);
    (*evaluations)++;

    if (!(minus_values[i] >= -REAL32_MAX_VAL && minus_values[i] <= REAL32_MAX_VAL && plus_values[i] >= -REAL32_MAX_VAL &&
          plus_values[i] <= REAL32_MAX_VAL)) {
      return FALSE;
    }

    pair = minus_values[i] + plus_values[i];
    kronrod += weights[i] * pair;
    absolute += weights[i] * (blaze_numerics_fabsf32(minus_values[i]) + blaze_numerics_fabsf32(plus_values[i]));

    if (i % 2U == 1U) {
      gauss += gauss_weights[i / 2U] * pair;
    }
  }

  mean      = kronrod * (real32)0.5;
  deviation = weights[7] * blaze_numerics_fabsf32(middle_value - mean);

  for (i = 0; i < 7; i++) {
    deviation += weights[i] * (blaze_numerics_fabsf32(minus_values[i] - mean) + blaze_numerics_fabsf32(plus_values[i] - mean));
  }

  error = blaze_numerics_fabsf32((kronrod - gauss) * half);
  absolute *= half;
  deviation *= half;

  if (deviation > 0 && error > 0) {
    ratio = (real32)200 * (error / deviation);
    error = ratio < (real32)1 ? deviation * ratio * blaze_numerics_sqrtf32(ratio) : deviation;
  }

  floor_error = (real32)50 * REAL32_EPSILON * absolute;

  if (error < floor_error) {
    error = floor_error;
  }

  out->left  = left;
  out->right = right;
  out->value = kronrod * half;
  out->error = error;

  return out->value >= -REAL32_MAX_VAL && out->value <= REAL32_MAX_VAL && error >= 0 && error <= REAL32_MAX_VAL;
}

BMathStatus blaze_calculus_differentiatef32(BFunctionf32 *function, const void *context, real32 x, real32 step, uint32 order,
                                            real32 absolute_tolerance, real32 relative_tolerance, uint32 maximum_evaluations,
                                            BCalculusResultf32 *out) {
  real32 table[12][12];
  real32 center_value;
  real32 plus;
  real32 minus;
  real32 estimate;
  real32 error;
  real32 roundoff;
  real32 factor;
  real32 tolerance;
  real32 previous_error;
  uint32 level;
  uint32 k;

  NEXUS_PROGRAM_PRECONDITION(function != NULL && out != NULL, "Calculus function and output must not be NULL");

  out->value          = 0;
  out->absolute_error = REAL32_MAX_VAL;
  out->evaluations    = 0;
  out->iterations     = 0;

  if (!(x >= -REAL32_MAX_VAL && x <= REAL32_MAX_VAL && step > 0 && step <= REAL32_MAX_VAL && (order == 1U || order == 2U) &&
        absolute_tolerance >= 0 && absolute_tolerance <= REAL32_MAX_VAL && relative_tolerance >= 0 && relative_tolerance <= 1 &&
        (absolute_tolerance > 0 || relative_tolerance > 0))) {
    return BMS_INVALID_ARGUMENT;
  }

  center_value = 0;

  if (order == 2U) {
    if (maximum_evaluations == 0) {
      return BMS_LIMIT;
    }

    center_value = function(x, context);
    out->evaluations++;

    if (!(center_value >= -REAL32_MAX_VAL && center_value <= REAL32_MAX_VAL)) {
      return BMS_NONFINITE;
    }
  }

  previous_error = REAL32_MAX_VAL;

  for (level = 0; level < 12U; level++) {
    if (maximum_evaluations - out->evaluations < 2U) {
      return BMS_LIMIT;
    }

    if (x + step == x || x - step == x) {
      return BMS_ROUNDOFF;
    }

    if (!(x + step <= REAL32_MAX_VAL && x - step >= -REAL32_MAX_VAL)) {
      return BMS_NONFINITE;
    }

    plus = function(x + step, context);
    out->evaluations++;
    minus = function(x - step, context);
    out->evaluations++;

    if (!(plus >= -REAL32_MAX_VAL && plus <= REAL32_MAX_VAL && minus >= -REAL32_MAX_VAL && minus <= REAL32_MAX_VAL)) {
      return BMS_NONFINITE;
    }

    if (order == 1U) {
      estimate = ((plus - minus) / step) * (real32)0.5;
      roundoff = REAL32_EPSILON * (blaze_numerics_fabsf32(plus) + blaze_numerics_fabsf32(minus)) / step;
    } else {
      estimate = ((plus - center_value) + (minus - center_value)) / step / step;
      roundoff = REAL32_EPSILON * (blaze_numerics_fabsf32(plus) + blaze_numerics_fabsf32(minus) + (real32)2 * blaze_numerics_fabsf32(center_value)) /
                 step / step;
    }

    if (!(estimate >= -REAL32_MAX_VAL && estimate <= REAL32_MAX_VAL && roundoff >= 0 && roundoff <= REAL32_MAX_VAL)) {
      return BMS_NONFINITE;
    }

    table[level][0] = estimate;

    if (level == 0) {
      out->value = estimate;
    }

    factor = 4;

    for (k = 1; k <= level; k++) {
      table[level][k] = table[level][k - 1] + ((table[level][k - 1] - table[level - 1][k - 1]) / (factor - (real32)1));
      error           = blaze_numerics_maxf32(blaze_numerics_fabsf32(table[level][k] - table[level][k - 1]),
                                              blaze_numerics_fabsf32(table[level][k] - table[level - 1][k - 1]));
      error           = blaze_numerics_maxf32(error, (real32)4 * roundoff);

      if (table[level][k] >= -REAL32_MAX_VAL && table[level][k] <= REAL32_MAX_VAL && error < out->absolute_error) {
        out->value          = table[level][k];
        out->absolute_error = error;
      }

      factor *= (real32)4;
    }

    out->iterations = level;
    tolerance       = blaze_numerics_maxf32(absolute_tolerance, relative_tolerance * blaze_numerics_fabsf32(out->value));

    if (level > 0 && out->absolute_error <= tolerance) {
      return BMS_SUCCESS;
    }

    if (level > 2U && roundoff >= previous_error) {
      return BMS_ROUNDOFF;
    }

    previous_error = out->absolute_error;
    step *= (real32)0.5;
  }

  return BMS_ROUNDOFF;
}

BMathStatus blaze_calculus_integratef32(BFunctionf32 *function, const void *context, real32 left, real32 right, real32 absolute_tolerance,
                                        real32 relative_tolerance, uint32 maximum_evaluations, BCalculusResultf32 *out,
                                        BCalculusIntervalf32 *workspace, uint32 workspace_count) {
  BCalculusIntervalf32 parent;
  BCalculusIntervalf32 first;
  BCalculusIntervalf32 second;
  BCalculusIntervalf32 temporary;
  real32               direction;
  real32               midpoint;
  real32               total;
  real32               total_error;
  real32               tolerance;
  real32               replacement;
  uint32               count;
  uint32               index;
  uint32               child;
  uint32               roundoffs;

  NEXUS_PROGRAM_PRECONDITION(function != NULL && out != NULL && workspace != NULL, "Calculus function, output and workspace must not be NULL");

  out->value          = 0;
  out->absolute_error = REAL32_MAX_VAL;
  out->evaluations    = 0;
  out->iterations     = 0;

  if (!(left >= -REAL32_MAX_VAL && left <= REAL32_MAX_VAL && right >= -REAL32_MAX_VAL && right <= REAL32_MAX_VAL && workspace_count > 0 &&
        absolute_tolerance >= 0 && absolute_tolerance <= REAL32_MAX_VAL && relative_tolerance >= 0 && relative_tolerance <= 1 &&
        (absolute_tolerance > 0 || relative_tolerance > 0))) {
    return BMS_INVALID_ARGUMENT;
  }

  if (left == right) {
    out->absolute_error = 0;

    return BMS_SUCCESS;
  }

  if (maximum_evaluations < 15U) {
    return BMS_LIMIT;
  }

  direction = 1;

  if (right < left) {
    midpoint  = left;
    left      = right;
    right     = midpoint;
    direction = -1;
  }

  midpoint = blaze_numerics_midpointf32(left, right);

  if (midpoint == left || midpoint == right) {
    return BMS_ROUNDOFF;
  }

  if (!b_calculus_intervalf32(function, context, left, right, &workspace[0], &out->evaluations)) {
    return BMS_NONFINITE;
  }

  total       = workspace[0].value;
  total_error = workspace[0].error;
  count       = 1;
  roundoffs   = 0;

  for (;;) {
    out->value          = direction * total;
    out->absolute_error = total_error;
    tolerance           = blaze_numerics_maxf32(absolute_tolerance, relative_tolerance * blaze_numerics_fabsf32(total));

    if (total_error <= tolerance) {
      return BMS_SUCCESS;
    }

    if (count >= workspace_count || maximum_evaluations - out->evaluations < 30U) {
      return BMS_LIMIT;
    }

    if (roundoffs >= 12U) {
      return BMS_ROUNDOFF;
    }

    parent   = workspace[0];
    midpoint = blaze_numerics_midpointf32(parent.left, parent.right);

    if (midpoint == parent.left || midpoint == parent.right) {
      return BMS_ROUNDOFF;
    }

    if (!b_calculus_intervalf32(function, context, parent.left, midpoint, &first, &out->evaluations) ||
        !b_calculus_intervalf32(function, context, midpoint, parent.right, &second, &out->evaluations)) {
      return BMS_NONFINITE;
    }

    replacement = first.value + second.value;

    if (blaze_numerics_fabsf32(replacement - parent.value) <= (real32)16 * REAL32_EPSILON * blaze_numerics_fabsf32(replacement) &&
        first.error + second.error >= (real32)0.99 * parent.error) {
      roundoffs++;
    }

    total += replacement - parent.value;
    total_error = blaze_numerics_maxf32((real32)0, total_error + (first.error + second.error - parent.error));

    if (!(total >= -REAL32_MAX_VAL && total <= REAL32_MAX_VAL && total_error <= REAL32_MAX_VAL)) {
      return BMS_NONFINITE;
    }

    /* Replace the old maximum, restore the heap downwards, then append upwards. */
    workspace[0] = first;
    index        = 0;

    while (index < count / 2U) {
      child = (index * 2U) + 1U;

      if (child + 1U < count && workspace[child + 1U].error > workspace[child].error) {
        child++;
      }

      if (workspace[index].error >= workspace[child].error) {
        break;
      }

      temporary        = workspace[index];
      workspace[index] = workspace[child];
      workspace[child] = temporary;
      index            = child;
    }

    index              = count;
    workspace[count++] = second;

    while (index > 0) {
      child = (index - 1U) / 2U;

      if (workspace[child].error >= workspace[index].error) {
        break;
      }

      temporary        = workspace[index];
      workspace[index] = workspace[child];
      workspace[child] = temporary;
      index            = child;
    }

    out->iterations++;
  }
}

BMathStatus blaze_calculus_root_findf32(BFunctionf32 *function, const void *context, real32 left, real32 right, real32 absolute_tolerance,
                                        real32 relative_tolerance, uint32 maximum_evaluations, BCalculusResultf32 *out) {
  real32 left_value;
  real32 right_value;
  real32 candidate;
  real32 value;
  real32 midpoint;
  real32 half;
  real32 tolerance;
  real32 scale;
  real32 weight;

  NEXUS_PROGRAM_PRECONDITION(function != NULL && out != NULL, "Calculus function and output must not be NULL");

  out->value          = 0;
  out->absolute_error = REAL32_MAX_VAL;
  out->evaluations    = 0;
  out->iterations     = 0;

  if (!(left >= -REAL32_MAX_VAL && left <= REAL32_MAX_VAL && right >= -REAL32_MAX_VAL && right <= REAL32_MAX_VAL && left < right &&
        absolute_tolerance >= 0 && absolute_tolerance <= REAL32_MAX_VAL && relative_tolerance >= 0 && relative_tolerance <= 1 &&
        (absolute_tolerance > 0 || relative_tolerance > 0))) {
    return BMS_INVALID_ARGUMENT;
  }

  if (maximum_evaluations < 2U) {
    return BMS_LIMIT;
  }

  left_value = function(left, context);
  out->evaluations++;
  right_value = function(right, context);
  out->evaluations++;

  if (!(left_value >= -REAL32_MAX_VAL && left_value <= REAL32_MAX_VAL && right_value >= -REAL32_MAX_VAL && right_value <= REAL32_MAX_VAL)) {
    return BMS_NONFINITE;
  }

  if (left_value == 0 || right_value == 0) {
    out->value          = left_value == 0 ? left : right;
    out->absolute_error = 0;

    return BMS_SUCCESS;
  }

  if ((left_value < 0) == (right_value < 0)) {
    return BMS_NOT_BRACKETED;
  }

  for (;;) {
    midpoint = blaze_numerics_midpointf32(left, right);

    if (left < 0 && right > REAL32_MAX_VAL + left) {
      half = (right * 0.5F) - (left * 0.5F);
    } else {
      half = (right - left) * 0.5F;
    }

    out->value          = midpoint;
    out->absolute_error = blaze_numerics_maxf32(midpoint - left, right - midpoint);
    tolerance           = blaze_numerics_maxf32(absolute_tolerance, relative_tolerance * blaze_numerics_fabsf32(midpoint));

    if (out->absolute_error <= tolerance) {
      return BMS_SUCCESS;
    }

    if (out->evaluations == maximum_evaluations) {
      return BMS_LIMIT;
    }

    if (midpoint == left || midpoint == right || half == 0) {
      return BMS_ROUNDOFF;
    }

    candidate = midpoint;

    if (out->iterations % 2U == 1U) {
      scale  = blaze_numerics_maxf32(blaze_numerics_fabsf32(left_value), blaze_numerics_fabsf32(right_value));
      weight = (blaze_numerics_fabsf32(left_value) / scale) /
               ((blaze_numerics_fabsf32(left_value) / scale) + (blaze_numerics_fabsf32(right_value) / scale));
      value = blaze_numerics_lerpf32(left, right, weight);

      if (value > left && value < right) {
        candidate = value;
      }
    }

    value = function(candidate, context);
    out->evaluations++;

    if (!(value >= -REAL32_MAX_VAL && value <= REAL32_MAX_VAL)) {
      return BMS_NONFINITE;
    }

    out->iterations++;

    if (value == 0) {
      out->value          = candidate;
      out->absolute_error = 0;

      return BMS_SUCCESS;
    }

    if ((value < 0) == (left_value < 0)) {
      left       = candidate;
      left_value = value;
    } else {
      right       = candidate;
      right_value = value;
    }
  }
}

/*
Summary: evaluate one embedded Gauss-Kronrod interval with error rescaling.
*/
static boolean b_calculus_intervalf64(BFunctionf64 *function, const void *context, real64 left, real64 right, BCalculusIntervalf64 *out,
                                      uint32 *evaluations) {
  static const real64 nodes[8]         = {(real64)0.991455371120812639206854697526329, (real64)0.949107912342758524526189684047851,
                                          (real64)0.864864423359769072789712788640926, (real64)0.741531185599394439863864773280788,
                                          (real64)0.586087235467691130294144838258730, (real64)0.405845151377397166906606412076961,
                                          (real64)0.207784955007898467600689403773245, (real64)0};
  static const real64 weights[8]       = {(real64)0.022935322010529224963732008058970, (real64)0.063092092629978553290700663189204,
                                          (real64)0.104790010322250183839876322541518, (real64)0.140653259715525918745189590510238,
                                          (real64)0.169004726639267902826583426598550, (real64)0.190350578064785409913256402421014,
                                          (real64)0.204432940075298892414161999234649, (real64)0.209482141084727828012999174891714};
  static const real64 gauss_weights[4] = {(real64)0.129484966168869693270611432679082, (real64)0.279705391489276667901467771423780,
                                          (real64)0.381830050505118944950369775488975, (real64)0.417959183673469387755102040816327};
  real64              center;
  real64              half;
  real64              middle_value;
  real64              minus_values[7];
  real64              plus_values[7];
  real64              gauss;
  real64              kronrod;
  real64              absolute;
  real64              deviation;
  real64              mean;
  real64              pair;
  real64              error;
  real64              ratio;
  real64              floor_error;
  uint32              i;

  center = blaze_numerics_midpointf64(left, right);

  if (left < 0 && right > REAL64_MAX_VAL + left) {
    half = (right * 0.5F) - (left * 0.5F);
  } else {
    half = (right - left) * 0.5F;
  }

  middle_value = function(center, context);
  (*evaluations)++;

  if (!(middle_value >= -REAL64_MAX_VAL && middle_value <= REAL64_MAX_VAL)) {
    return FALSE;
  }

  gauss    = gauss_weights[3] * middle_value;
  kronrod  = weights[7] * middle_value;
  absolute = weights[7] * blaze_numerics_fabsf64(middle_value);

  for (i = 0; i < 7; i++) {
    minus_values[i] = function(center - (half * nodes[i]), context);
    (*evaluations)++;
    plus_values[i] = function(center + (half * nodes[i]), context);
    (*evaluations)++;

    if (!(minus_values[i] >= -REAL64_MAX_VAL && minus_values[i] <= REAL64_MAX_VAL && plus_values[i] >= -REAL64_MAX_VAL &&
          plus_values[i] <= REAL64_MAX_VAL)) {
      return FALSE;
    }

    pair = minus_values[i] + plus_values[i];
    kronrod += weights[i] * pair;
    absolute += weights[i] * (blaze_numerics_fabsf64(minus_values[i]) + blaze_numerics_fabsf64(plus_values[i]));

    if (i % 2U == 1U) {
      gauss += gauss_weights[i / 2U] * pair;
    }
  }

  mean      = kronrod * (real64)0.5;
  deviation = weights[7] * blaze_numerics_fabsf64(middle_value - mean);

  for (i = 0; i < 7; i++) {
    deviation += weights[i] * (blaze_numerics_fabsf64(minus_values[i] - mean) + blaze_numerics_fabsf64(plus_values[i] - mean));
  }

  error = blaze_numerics_fabsf64((kronrod - gauss) * half);
  absolute *= half;
  deviation *= half;

  if (deviation > 0 && error > 0) {
    ratio = (real64)200 * (error / deviation);
    error = ratio < (real64)1 ? deviation * ratio * blaze_numerics_sqrtf64(ratio) : deviation;
  }

  floor_error = (real64)50 * REAL64_EPSILON * absolute;

  if (error < floor_error) {
    error = floor_error;
  }

  out->left  = left;
  out->right = right;
  out->value = kronrod * half;
  out->error = error;

  return out->value >= -REAL64_MAX_VAL && out->value <= REAL64_MAX_VAL && error >= 0 && error <= REAL64_MAX_VAL;
}

BMathStatus blaze_calculus_differentiatef64(BFunctionf64 *function, const void *context, real64 x, real64 step, uint32 order,
                                            real64 absolute_tolerance, real64 relative_tolerance, uint32 maximum_evaluations,
                                            BCalculusResultf64 *out) {
  real64 table[12][12];
  real64 center_value;
  real64 plus;
  real64 minus;
  real64 estimate;
  real64 error;
  real64 roundoff;
  real64 factor;
  real64 tolerance;
  real64 previous_error;
  uint32 level;
  uint32 k;

  NEXUS_PROGRAM_PRECONDITION(function != NULL && out != NULL, "Calculus function and output must not be NULL");

  out->value          = 0;
  out->absolute_error = REAL64_MAX_VAL;
  out->evaluations    = 0;
  out->iterations     = 0;

  if (!(x >= -REAL64_MAX_VAL && x <= REAL64_MAX_VAL && step > 0 && step <= REAL64_MAX_VAL && (order == 1U || order == 2U) &&
        absolute_tolerance >= 0 && absolute_tolerance <= REAL64_MAX_VAL && relative_tolerance >= 0 && relative_tolerance <= 1 &&
        (absolute_tolerance > 0 || relative_tolerance > 0))) {
    return BMS_INVALID_ARGUMENT;
  }

  center_value = 0;

  if (order == 2U) {
    if (maximum_evaluations == 0) {
      return BMS_LIMIT;
    }

    center_value = function(x, context);
    out->evaluations++;

    if (!(center_value >= -REAL64_MAX_VAL && center_value <= REAL64_MAX_VAL)) {
      return BMS_NONFINITE;
    }
  }

  previous_error = REAL64_MAX_VAL;

  for (level = 0; level < 12U; level++) {
    if (maximum_evaluations - out->evaluations < 2U) {
      return BMS_LIMIT;
    }

    if (x + step == x || x - step == x) {
      return BMS_ROUNDOFF;
    }

    if (!(x + step <= REAL64_MAX_VAL && x - step >= -REAL64_MAX_VAL)) {
      return BMS_NONFINITE;
    }

    plus = function(x + step, context);
    out->evaluations++;
    minus = function(x - step, context);
    out->evaluations++;

    if (!(plus >= -REAL64_MAX_VAL && plus <= REAL64_MAX_VAL && minus >= -REAL64_MAX_VAL && minus <= REAL64_MAX_VAL)) {
      return BMS_NONFINITE;
    }

    if (order == 1U) {
      estimate = ((plus - minus) / step) * (real64)0.5;
      roundoff = REAL64_EPSILON * (blaze_numerics_fabsf64(plus) + blaze_numerics_fabsf64(minus)) / step;
    } else {
      estimate = ((plus - center_value) + (minus - center_value)) / step / step;
      roundoff = REAL64_EPSILON * (blaze_numerics_fabsf64(plus) + blaze_numerics_fabsf64(minus) + (real64)2 * blaze_numerics_fabsf64(center_value)) /
                 step / step;
    }

    if (!(estimate >= -REAL64_MAX_VAL && estimate <= REAL64_MAX_VAL && roundoff >= 0 && roundoff <= REAL64_MAX_VAL)) {
      return BMS_NONFINITE;
    }

    table[level][0] = estimate;

    if (level == 0) {
      out->value = estimate;
    }

    factor = 4;

    for (k = 1; k <= level; k++) {
      table[level][k] = table[level][k - 1] + ((table[level][k - 1] - table[level - 1][k - 1]) / (factor - (real64)1));
      error           = blaze_numerics_maxf64(blaze_numerics_fabsf64(table[level][k] - table[level][k - 1]),
                                              blaze_numerics_fabsf64(table[level][k] - table[level - 1][k - 1]));
      error           = blaze_numerics_maxf64(error, (real64)4 * roundoff);

      if (table[level][k] >= -REAL64_MAX_VAL && table[level][k] <= REAL64_MAX_VAL && error < out->absolute_error) {
        out->value          = table[level][k];
        out->absolute_error = error;
      }

      factor *= (real64)4;
    }

    out->iterations = level;
    tolerance       = blaze_numerics_maxf64(absolute_tolerance, relative_tolerance * blaze_numerics_fabsf64(out->value));

    if (level > 0 && out->absolute_error <= tolerance) {
      return BMS_SUCCESS;
    }

    if (level > 2U && roundoff >= previous_error) {
      return BMS_ROUNDOFF;
    }

    previous_error = out->absolute_error;
    step *= (real64)0.5;
  }

  return BMS_ROUNDOFF;
}

BMathStatus blaze_calculus_integratef64(BFunctionf64 *function, const void *context, real64 left, real64 right, real64 absolute_tolerance,
                                        real64 relative_tolerance, uint32 maximum_evaluations, BCalculusResultf64 *out,
                                        BCalculusIntervalf64 *workspace, uint32 workspace_count) {
  BCalculusIntervalf64 parent;
  BCalculusIntervalf64 first;
  BCalculusIntervalf64 second;
  BCalculusIntervalf64 temporary;
  real64               direction;
  real64               midpoint;
  real64               total;
  real64               total_error;
  real64               tolerance;
  real64               replacement;
  uint32               count;
  uint32               index;
  uint32               child;
  uint32               roundoffs;

  NEXUS_PROGRAM_PRECONDITION(function != NULL && out != NULL && workspace != NULL, "Calculus function, output and workspace must not be NULL");

  out->value          = 0;
  out->absolute_error = REAL64_MAX_VAL;
  out->evaluations    = 0;
  out->iterations     = 0;

  if (!(left >= -REAL64_MAX_VAL && left <= REAL64_MAX_VAL && right >= -REAL64_MAX_VAL && right <= REAL64_MAX_VAL && workspace_count > 0 &&
        absolute_tolerance >= 0 && absolute_tolerance <= REAL64_MAX_VAL && relative_tolerance >= 0 && relative_tolerance <= 1 &&
        (absolute_tolerance > 0 || relative_tolerance > 0))) {
    return BMS_INVALID_ARGUMENT;
  }

  if (left == right) {
    out->absolute_error = 0;

    return BMS_SUCCESS;
  }

  if (maximum_evaluations < 15U) {
    return BMS_LIMIT;
  }

  direction = 1;

  if (right < left) {
    midpoint  = left;
    left      = right;
    right     = midpoint;
    direction = -1;
  }

  midpoint = blaze_numerics_midpointf64(left, right);

  if (midpoint == left || midpoint == right) {
    return BMS_ROUNDOFF;
  }

  if (!b_calculus_intervalf64(function, context, left, right, &workspace[0], &out->evaluations)) {
    return BMS_NONFINITE;
  }

  total       = workspace[0].value;
  total_error = workspace[0].error;
  count       = 1;
  roundoffs   = 0;

  for (;;) {
    out->value          = direction * total;
    out->absolute_error = total_error;
    tolerance           = blaze_numerics_maxf64(absolute_tolerance, relative_tolerance * blaze_numerics_fabsf64(total));

    if (total_error <= tolerance) {
      return BMS_SUCCESS;
    }

    if (count >= workspace_count || maximum_evaluations - out->evaluations < 30U) {
      return BMS_LIMIT;
    }

    if (roundoffs >= 12U) {
      return BMS_ROUNDOFF;
    }

    parent   = workspace[0];
    midpoint = blaze_numerics_midpointf64(parent.left, parent.right);

    if (midpoint == parent.left || midpoint == parent.right) {
      return BMS_ROUNDOFF;
    }

    if (!b_calculus_intervalf64(function, context, parent.left, midpoint, &first, &out->evaluations) ||
        !b_calculus_intervalf64(function, context, midpoint, parent.right, &second, &out->evaluations)) {
      return BMS_NONFINITE;
    }

    replacement = first.value + second.value;

    if (blaze_numerics_fabsf64(replacement - parent.value) <= (real64)16 * REAL64_EPSILON * blaze_numerics_fabsf64(replacement) &&
        first.error + second.error >= (real64)0.99 * parent.error) {
      roundoffs++;
    }

    total += replacement - parent.value;
    total_error = blaze_numerics_maxf64((real64)0, total_error + (first.error + second.error - parent.error));

    if (!(total >= -REAL64_MAX_VAL && total <= REAL64_MAX_VAL && total_error <= REAL64_MAX_VAL)) {
      return BMS_NONFINITE;
    }

    /* Replace the old maximum, restore the heap downwards, then append upwards. */
    workspace[0] = first;
    index        = 0;

    while (index < count / 2U) {
      child = (index * 2U) + 1U;

      if (child + 1U < count && workspace[child + 1U].error > workspace[child].error) {
        child++;
      }

      if (workspace[index].error >= workspace[child].error) {
        break;
      }

      temporary        = workspace[index];
      workspace[index] = workspace[child];
      workspace[child] = temporary;
      index            = child;
    }

    index              = count;
    workspace[count++] = second;

    while (index > 0) {
      child = (index - 1U) / 2U;

      if (workspace[child].error >= workspace[index].error) {
        break;
      }

      temporary        = workspace[index];
      workspace[index] = workspace[child];
      workspace[child] = temporary;
      index            = child;
    }

    out->iterations++;
  }
}

BMathStatus blaze_calculus_root_findf64(BFunctionf64 *function, const void *context, real64 left, real64 right, real64 absolute_tolerance,
                                        real64 relative_tolerance, uint32 maximum_evaluations, BCalculusResultf64 *out) {
  real64 left_value;
  real64 right_value;
  real64 candidate;
  real64 value;
  real64 midpoint;
  real64 half;
  real64 tolerance;
  real64 scale;
  real64 weight;

  NEXUS_PROGRAM_PRECONDITION(function != NULL && out != NULL, "Calculus function and output must not be NULL");

  out->value          = 0;
  out->absolute_error = REAL64_MAX_VAL;
  out->evaluations    = 0;
  out->iterations     = 0;

  if (!(left >= -REAL64_MAX_VAL && left <= REAL64_MAX_VAL && right >= -REAL64_MAX_VAL && right <= REAL64_MAX_VAL && left < right &&
        absolute_tolerance >= 0 && absolute_tolerance <= REAL64_MAX_VAL && relative_tolerance >= 0 && relative_tolerance <= 1 &&
        (absolute_tolerance > 0 || relative_tolerance > 0))) {
    return BMS_INVALID_ARGUMENT;
  }

  if (maximum_evaluations < 2U) {
    return BMS_LIMIT;
  }

  left_value = function(left, context);
  out->evaluations++;
  right_value = function(right, context);
  out->evaluations++;

  if (!(left_value >= -REAL64_MAX_VAL && left_value <= REAL64_MAX_VAL && right_value >= -REAL64_MAX_VAL && right_value <= REAL64_MAX_VAL)) {
    return BMS_NONFINITE;
  }

  if (left_value == 0 || right_value == 0) {
    out->value          = left_value == 0 ? left : right;
    out->absolute_error = 0;

    return BMS_SUCCESS;
  }

  if ((left_value < 0) == (right_value < 0)) {
    return BMS_NOT_BRACKETED;
  }

  for (;;) {
    midpoint = blaze_numerics_midpointf64(left, right);

    if (left < 0 && right > REAL64_MAX_VAL + left) {
      half = (right * 0.5F) - (left * 0.5F);
    } else {
      half = (right - left) * 0.5F;
    }

    out->value          = midpoint;
    out->absolute_error = blaze_numerics_maxf64(midpoint - left, right - midpoint);
    tolerance           = blaze_numerics_maxf64(absolute_tolerance, relative_tolerance * blaze_numerics_fabsf64(midpoint));

    if (out->absolute_error <= tolerance) {
      return BMS_SUCCESS;
    }

    if (out->evaluations == maximum_evaluations) {
      return BMS_LIMIT;
    }

    if (midpoint == left || midpoint == right || half == 0) {
      return BMS_ROUNDOFF;
    }

    candidate = midpoint;

    if (out->iterations % 2U == 1U) {
      scale  = blaze_numerics_maxf64(blaze_numerics_fabsf64(left_value), blaze_numerics_fabsf64(right_value));
      weight = (blaze_numerics_fabsf64(left_value) / scale) /
               ((blaze_numerics_fabsf64(left_value) / scale) + (blaze_numerics_fabsf64(right_value) / scale));
      value = blaze_numerics_lerpf64(left, right, weight);

      if (value > left && value < right) {
        candidate = value;
      }
    }

    value = function(candidate, context);
    out->evaluations++;

    if (!(value >= -REAL64_MAX_VAL && value <= REAL64_MAX_VAL)) {
      return BMS_NONFINITE;
    }

    out->iterations++;

    if (value == 0) {
      out->value          = candidate;
      out->absolute_error = 0;

      return BMS_SUCCESS;
    }

    if ((value < 0) == (left_value < 0)) {
      left       = candidate;
      left_value = value;
    } else {
      right       = candidate;
      right_value = value;
    }
  }
}
