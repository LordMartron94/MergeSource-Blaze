#include <nexus.h>

#include "../blaze.h"

real32 blaze_polynomial_evaluatef32(const real32 *coefficients, uint32 count, real32 x) {
  uint32 i;
  real32 value;

  NEXUS_PROGRAM_PRECONDITION(coefficients != NULL && count > 0, "Polynomial requires coefficients and positive count");

  value = coefficients[count - 1];

  for (i = count - 1; i > 0; i--) {
    value = (value * x) + coefficients[i - 1];
  }

  return value;
}

real32 blaze_polynomial_derivative_evaluatef32(const real32 *coefficients, uint32 count, real32 x) {
  uint32 i;
  real32 value;

  NEXUS_PROGRAM_PRECONDITION(coefficients != NULL && count > 0, "Polynomial requires coefficients and positive count");

  value = 0;

  for (i = count - 1; i > 0; i--) {
    value = (value * x) + ((real32)i * coefficients[i]);
  }

  return value;
}

void blaze_polynomial_derivative_getf32(const real32 *coefficients, uint32 count, real32 *out) {
  uint32 i;

  NEXUS_PROGRAM_PRECONDITION(coefficients != NULL && count > 0, "Polynomial requires coefficients and positive count");
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Polynomial output must not be NULL");

  if (count == 1) {
    out[0] = 0;
    return;
  }

  for (i = 1; i < count; i++) {
    out[i - 1] = (real32)i * coefficients[i];
  }
}

void blaze_polynomial_antiderivative_getf32(const real32 *coefficients, uint32 count, real32 constant, real32 *out) {
  uint32 i;

  NEXUS_PROGRAM_PRECONDITION(coefficients != NULL && count > 0, "Polynomial requires coefficients and positive count");
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Polynomial output must not be NULL");

  for (i = count; i > 0; i--) {
    out[i] = coefficients[i - 1] / (real32)i;
  }

  out[0] = constant;
}

real32 blaze_polynomial_integral_betweenf32(const real32 *coefficients, uint32 count, real32 left, real32 right) {
  uint32 i;
  real32 left_value;
  real32 right_value;

  NEXUS_PROGRAM_PRECONDITION(coefficients != NULL && count > 0, "Polynomial requires coefficients and positive count");

  left_value  = 0;
  right_value = 0;

  for (i = count; i > 0; i--) {
    left_value  = (left_value * left) + (coefficients[i - 1] / (real32)i);
    right_value = (right_value * right) + (coefficients[i - 1] / (real32)i);
  }

  return (right_value * right) - (left_value * left);
}

real64 blaze_polynomial_evaluatef64(const real64 *coefficients, uint32 count, real64 x) {
  uint32 i;
  real64 value;

  NEXUS_PROGRAM_PRECONDITION(coefficients != NULL && count > 0, "Polynomial requires coefficients and positive count");

  value = coefficients[count - 1];

  for (i = count - 1; i > 0; i--) {
    value = (value * x) + coefficients[i - 1];
  }

  return value;
}

real64 blaze_polynomial_derivative_evaluatef64(const real64 *coefficients, uint32 count, real64 x) {
  uint32 i;
  real64 value;

  NEXUS_PROGRAM_PRECONDITION(coefficients != NULL && count > 0, "Polynomial requires coefficients and positive count");

  value = 0;

  for (i = count - 1; i > 0; i--) {
    value = (value * x) + ((real64)i * coefficients[i]);
  }

  return value;
}

void blaze_polynomial_derivative_getf64(const real64 *coefficients, uint32 count, real64 *out) {
  uint32 i;

  NEXUS_PROGRAM_PRECONDITION(coefficients != NULL && count > 0, "Polynomial requires coefficients and positive count");
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Polynomial output must not be NULL");

  if (count == 1) {
    out[0] = 0;
    return;
  }

  for (i = 1; i < count; i++) {
    out[i - 1] = (real64)i * coefficients[i];
  }
}

void blaze_polynomial_antiderivative_getf64(const real64 *coefficients, uint32 count, real64 constant, real64 *out) {
  uint32 i;

  NEXUS_PROGRAM_PRECONDITION(coefficients != NULL && count > 0, "Polynomial requires coefficients and positive count");
  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Polynomial output must not be NULL");

  for (i = count; i > 0; i--) {
    out[i] = coefficients[i - 1] / (real64)i;
  }

  out[0] = constant;
}

real64 blaze_polynomial_integral_betweenf64(const real64 *coefficients, uint32 count, real64 left, real64 right) {
  uint32 i;
  real64 left_value;
  real64 right_value;

  NEXUS_PROGRAM_PRECONDITION(coefficients != NULL && count > 0, "Polynomial requires coefficients and positive count");

  left_value  = 0;
  right_value = 0;

  for (i = count; i > 0; i--) {
    left_value  = (left_value * left) + (coefficients[i - 1] / (real64)i);
    right_value = (right_value * right) + (coefficients[i - 1] / (real64)i);
  }

  return (right_value * right) - (left_value * left);
}
