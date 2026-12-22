#include <nexus.h>

#include "../blaze.h"

/*
Summary: eliminate one matrix and up to 3 right-hand sides in bounded storage.
*/
static boolean b_matrix3f64_reduce(const BMatrix3f64 *matrix, real64 right[3][3], uint32 right_count) {
  BMatrix3f64 a;
  real64      pivot_value;
  real64      factor;
  real64      temporary;
  uint32      column;
  uint32      row;
  uint32      k;
  uint32      pivot;

  a = *matrix;

  for (row = 0; row < 3; row++) {
    for (k = 0; k < 3; k++) {
      if (!(a.elements[row][k] >= -REAL64_MAX_VAL && a.elements[row][k] <= REAL64_MAX_VAL)) {
        return FALSE;
      }
    }

    for (k = 0; k < right_count; k++) {
      if (!(right[row][k] >= -REAL64_MAX_VAL && right[row][k] <= REAL64_MAX_VAL)) {
        return FALSE;
      }
    }
  }

  for (column = 0; column < 3; column++) {
    pivot = column;

    for (row = column + 1; row < 3; row++) {
      if (blaze_numerics_fabsf64(a.elements[row][column]) > blaze_numerics_fabsf64(a.elements[pivot][column])) {
        pivot = row;
      }
    }

    if (a.elements[pivot][column] == 0) {
      return FALSE;
    }

    if (pivot != column) {
      for (k = column; k < 3; k++) {
        temporary             = a.elements[column][k];
        a.elements[column][k] = a.elements[pivot][k];
        a.elements[pivot][k]  = temporary;
      }

      for (k = 0; k < right_count; k++) {
        temporary        = right[column][k];
        right[column][k] = right[pivot][k];
        right[pivot][k]  = temporary;
      }
    }

    pivot_value = a.elements[column][column];

    for (row = column + 1; row < 3; row++) {
      factor = a.elements[row][column] / pivot_value;

      for (k = column + 1; k < 3; k++) {
        a.elements[row][k] -= factor * a.elements[column][k];

        if (!(a.elements[row][k] >= -REAL64_MAX_VAL && a.elements[row][k] <= REAL64_MAX_VAL)) {
          return FALSE;
        }
      }

      for (k = 0; k < right_count; k++) {
        right[row][k] -= factor * right[column][k];

        if (!(right[row][k] >= -REAL64_MAX_VAL && right[row][k] <= REAL64_MAX_VAL)) {
          return FALSE;
        }
      }
    }
  }

  for (row = 3; row > 0; row--) {
    for (k = 0; k < right_count; k++) {
      temporary = right[row - 1][k];

      for (column = row; column < 3; column++) {
        temporary -= a.elements[row - 1][column] * right[column][k];
      }

      right[row - 1][k] = temporary / a.elements[row - 1][row - 1];

      if (!(right[row - 1][k] >= -REAL64_MAX_VAL && right[row - 1][k] <= REAL64_MAX_VAL)) {
        return FALSE;
      }
    }
  }

  return TRUE;
}

boolean blaze_matrix3f64_solve(const BMatrix3f64 *matrix, const BVector3f64 *right, BVector3f64 *out) {
  real64      work[3][3];
  BVector3f64 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && right != NULL && out != NULL, "Matrix solve pointers must not be NULL");

  work[0][0] = right->x;
  work[1][0] = right->y;
  work[2][0] = right->z;

  if (!b_matrix3f64_reduce(matrix, work, 1U)) {
    return FALSE;
  }

  result.x = work[0][0];
  result.y = work[1][0];
  result.z = work[2][0];
  *out     = result;

  return TRUE;
}

boolean blaze_matrix3f64_invert(const BMatrix3f64 *matrix, BMatrix3f64 *out) {
  real64      work[3][3];
  BMatrix3f64 result;
  uint32      i;
  uint32      j;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix inverse pointers must not be NULL");

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      work[i][j] = i == j ? 1 : 0;
    }
  }

  if (!b_matrix3f64_reduce(matrix, work, 3U)) {
    return FALSE;
  }

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      result.elements[i][j] = work[i][j];
    }
  }

  *out = result;

  return TRUE;
}
