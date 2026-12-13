#include <nexus.h>

#include "../blaze.h"
#include "./b_internal.h" /* IWYU pragma: keep */

/*
Summary: eliminate one matrix and up to 2 right-hand sides in bounded storage.
*/
static boolean b_matrix2f32_reduce(const BMatrix2f32 *matrix, real32 right[2][2], uint32 right_count) {
  BMatrix2f32 a;
  real32      pivot_value;
  real32      factor;
  real32      temporary;
  uint32      column;
  uint32      row;
  uint32      k;
  uint32      pivot;

  a = *matrix;

  for (row = 0; row < 2; row++) {
    for (k = 0; k < 2; k++) {
      if (!(a.elements[row][k] >= -REAL32_MAX_VAL && a.elements[row][k] <= REAL32_MAX_VAL)) {
        return FALSE;
      }
    }

    for (k = 0; k < right_count; k++) {
      if (!(right[row][k] >= -REAL32_MAX_VAL && right[row][k] <= REAL32_MAX_VAL)) {
        return FALSE;
      }
    }
  }

  for (column = 0; column < 2; column++) {
    pivot = column;

    for (row = column + 1; row < 2; row++) {
      if (blaze_numerics_fabsf32(a.elements[row][column]) > blaze_numerics_fabsf32(a.elements[pivot][column])) {
        pivot = row;
      }
    }

    if (a.elements[pivot][column] == 0) {
      return FALSE;
    }

    if (pivot != column) {
      for (k = column; k < 2; k++) {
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

    for (row = column + 1; row < 2; row++) {
      factor = a.elements[row][column] / pivot_value;

      for (k = column + 1; k < 2; k++) {
        a.elements[row][k] -= factor * a.elements[column][k];

        if (!(a.elements[row][k] >= -REAL32_MAX_VAL && a.elements[row][k] <= REAL32_MAX_VAL)) {
          return FALSE;
        }
      }

      for (k = 0; k < right_count; k++) {
        right[row][k] -= factor * right[column][k];

        if (!(right[row][k] >= -REAL32_MAX_VAL && right[row][k] <= REAL32_MAX_VAL)) {
          return FALSE;
        }
      }
    }
  }

  for (row = 2; row > 0; row--) {
    for (k = 0; k < right_count; k++) {
      temporary = right[row - 1][k];

      for (column = row; column < 2; column++) {
        temporary -= a.elements[row - 1][column] * right[column][k];
      }

      right[row - 1][k] = temporary / a.elements[row - 1][row - 1];

      if (!(right[row - 1][k] >= -REAL32_MAX_VAL && right[row - 1][k] <= REAL32_MAX_VAL)) {
        return FALSE;
      }
    }
  }

  return TRUE;
}

boolean blaze_matrix2f32_solve(const BMatrix2f32 *matrix, const BVector2f32 *right, BVector2f32 *out) {
  real32      work[2][2];
  BVector2f32 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && right != NULL && out != NULL, "Matrix solve pointers must not be NULL");

  work[0][0] = right->x;
  work[1][0] = right->y;

  if (!b_matrix2f32_reduce(matrix, work, 1U)) {
    return FALSE;
  }

  result.x = work[0][0];
  result.y = work[1][0];
  *out     = result;

  return TRUE;
}

boolean blaze_matrix2f32_invert(const BMatrix2f32 *matrix, BMatrix2f32 *out) {
  real32      work[2][2];
  BMatrix2f32 result;
  uint32      i;
  uint32      j;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix inverse pointers must not be NULL");

  for (i = 0; i < 2; i++) {
    for (j = 0; j < 2; j++) {
      work[i][j] = i == j ? 1 : 0;
    }
  }

  if (!b_matrix2f32_reduce(matrix, work, 2U)) {
    return FALSE;
  }

  for (i = 0; i < 2; i++) {
    for (j = 0; j < 2; j++) {
      result.elements[i][j] = work[i][j];
    }
  }

  *out = result;

  return TRUE;
}

/*
Summary: eliminate one matrix and up to 2 right-hand sides in bounded storage.
*/
static boolean b_matrix2f64_reduce(const BMatrix2f64 *matrix, real64 right[2][2], uint32 right_count) {
  BMatrix2f64 a;
  real64      pivot_value;
  real64      factor;
  real64      temporary;
  uint32      column;
  uint32      row;
  uint32      k;
  uint32      pivot;

  a = *matrix;

  for (row = 0; row < 2; row++) {
    for (k = 0; k < 2; k++) {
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

  for (column = 0; column < 2; column++) {
    pivot = column;

    for (row = column + 1; row < 2; row++) {
      if (blaze_numerics_fabsf64(a.elements[row][column]) > blaze_numerics_fabsf64(a.elements[pivot][column])) {
        pivot = row;
      }
    }

    if (a.elements[pivot][column] == 0) {
      return FALSE;
    }

    if (pivot != column) {
      for (k = column; k < 2; k++) {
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

    for (row = column + 1; row < 2; row++) {
      factor = a.elements[row][column] / pivot_value;

      for (k = column + 1; k < 2; k++) {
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

  for (row = 2; row > 0; row--) {
    for (k = 0; k < right_count; k++) {
      temporary = right[row - 1][k];

      for (column = row; column < 2; column++) {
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

boolean blaze_matrix2f64_solve(const BMatrix2f64 *matrix, const BVector2f64 *right, BVector2f64 *out) {
  real64      work[2][2];
  BVector2f64 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && right != NULL && out != NULL, "Matrix solve pointers must not be NULL");

  work[0][0] = right->x;
  work[1][0] = right->y;

  if (!b_matrix2f64_reduce(matrix, work, 1U)) {
    return FALSE;
  }

  result.x = work[0][0];
  result.y = work[1][0];
  *out     = result;

  return TRUE;
}

boolean blaze_matrix2f64_invert(const BMatrix2f64 *matrix, BMatrix2f64 *out) {
  real64      work[2][2];
  BMatrix2f64 result;
  uint32      i;
  uint32      j;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix inverse pointers must not be NULL");

  for (i = 0; i < 2; i++) {
    for (j = 0; j < 2; j++) {
      work[i][j] = i == j ? 1 : 0;
    }
  }

  if (!b_matrix2f64_reduce(matrix, work, 2U)) {
    return FALSE;
  }

  for (i = 0; i < 2; i++) {
    for (j = 0; j < 2; j++) {
      result.elements[i][j] = work[i][j];
    }
  }

  *out = result;

  return TRUE;
}

/*
Summary: eliminate one matrix and up to 3 right-hand sides in bounded storage.
*/
static boolean b_matrix3f32_reduce(const BMatrix3f32 *matrix, real32 right[3][3], uint32 right_count) {
  BMatrix3f32 a;
  real32      pivot_value;
  real32      factor;
  real32      temporary;
  uint32      column;
  uint32      row;
  uint32      k;
  uint32      pivot;

  a = *matrix;

  for (row = 0; row < 3; row++) {
    for (k = 0; k < 3; k++) {
      if (!(a.elements[row][k] >= -REAL32_MAX_VAL && a.elements[row][k] <= REAL32_MAX_VAL)) {
        return FALSE;
      }
    }

    for (k = 0; k < right_count; k++) {
      if (!(right[row][k] >= -REAL32_MAX_VAL && right[row][k] <= REAL32_MAX_VAL)) {
        return FALSE;
      }
    }
  }

  for (column = 0; column < 3; column++) {
    pivot = column;

    for (row = column + 1; row < 3; row++) {
      if (blaze_numerics_fabsf32(a.elements[row][column]) > blaze_numerics_fabsf32(a.elements[pivot][column])) {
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

        if (!(a.elements[row][k] >= -REAL32_MAX_VAL && a.elements[row][k] <= REAL32_MAX_VAL)) {
          return FALSE;
        }
      }

      for (k = 0; k < right_count; k++) {
        right[row][k] -= factor * right[column][k];

        if (!(right[row][k] >= -REAL32_MAX_VAL && right[row][k] <= REAL32_MAX_VAL)) {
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

      if (!(right[row - 1][k] >= -REAL32_MAX_VAL && right[row - 1][k] <= REAL32_MAX_VAL)) {
        return FALSE;
      }
    }
  }

  return TRUE;
}

boolean blaze_matrix3f32_solve(const BMatrix3f32 *matrix, const BVector3f32 *right, BVector3f32 *out) {
  real32      work[3][3];
  BVector3f32 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && right != NULL && out != NULL, "Matrix solve pointers must not be NULL");

  work[0][0] = right->x;
  work[1][0] = right->y;
  work[2][0] = right->z;

  if (!b_matrix3f32_reduce(matrix, work, 1U)) {
    return FALSE;
  }

  result.x = work[0][0];
  result.y = work[1][0];
  result.z = work[2][0];
  *out     = result;

  return TRUE;
}

boolean blaze_matrix3f32_invert(const BMatrix3f32 *matrix, BMatrix3f32 *out) {
  real32      work[3][3];
  BMatrix3f32 result;
  uint32      i;
  uint32      j;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix inverse pointers must not be NULL");

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      work[i][j] = i == j ? 1 : 0;
    }
  }

  if (!b_matrix3f32_reduce(matrix, work, 3U)) {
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

/*
Summary: eliminate one matrix and up to 4 right-hand sides in bounded storage.
*/
static boolean b_matrix4f32_reduce(const BMatrix4f32 *matrix, real32 right[4][4], uint32 right_count) {
  BMatrix4f32 a;
  real32      pivot_value;
  real32      factor;
  real32      temporary;
  uint32      column;
  uint32      row;
  uint32      k;
  uint32      pivot;

  a = *matrix;

  for (row = 0; row < 4; row++) {
    for (k = 0; k < 4; k++) {
      if (!(a.elements[row][k] >= -REAL32_MAX_VAL && a.elements[row][k] <= REAL32_MAX_VAL)) {
        return FALSE;
      }
    }

    for (k = 0; k < right_count; k++) {
      if (!(right[row][k] >= -REAL32_MAX_VAL && right[row][k] <= REAL32_MAX_VAL)) {
        return FALSE;
      }
    }
  }

  for (column = 0; column < 4; column++) {
    pivot = column;

    for (row = column + 1; row < 4; row++) {
      if (blaze_numerics_fabsf32(a.elements[row][column]) > blaze_numerics_fabsf32(a.elements[pivot][column])) {
        pivot = row;
      }
    }

    if (a.elements[pivot][column] == 0) {
      return FALSE;
    }

    if (pivot != column) {
      for (k = column; k < 4; k++) {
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

    for (row = column + 1; row < 4; row++) {
      factor = a.elements[row][column] / pivot_value;

      for (k = column + 1; k < 4; k++) {
        a.elements[row][k] -= factor * a.elements[column][k];

        if (!(a.elements[row][k] >= -REAL32_MAX_VAL && a.elements[row][k] <= REAL32_MAX_VAL)) {
          return FALSE;
        }
      }

      for (k = 0; k < right_count; k++) {
        right[row][k] -= factor * right[column][k];

        if (!(right[row][k] >= -REAL32_MAX_VAL && right[row][k] <= REAL32_MAX_VAL)) {
          return FALSE;
        }
      }
    }
  }

  for (row = 4; row > 0; row--) {
    for (k = 0; k < right_count; k++) {
      temporary = right[row - 1][k];

      for (column = row; column < 4; column++) {
        temporary -= a.elements[row - 1][column] * right[column][k];
      }

      right[row - 1][k] = temporary / a.elements[row - 1][row - 1];

      if (!(right[row - 1][k] >= -REAL32_MAX_VAL && right[row - 1][k] <= REAL32_MAX_VAL)) {
        return FALSE;
      }
    }
  }

  return TRUE;
}

boolean blaze_matrix4f32_solve(const BMatrix4f32 *matrix, const BVector4f32 *right, BVector4f32 *out) {
  real32      work[4][4];
  BVector4f32 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && right != NULL && out != NULL, "Matrix solve pointers must not be NULL");

  work[0][0] = right->x;
  work[1][0] = right->y;
  work[2][0] = right->z;
  work[3][0] = right->w;

  if (!b_matrix4f32_reduce(matrix, work, 1U)) {
    return FALSE;
  }

  result.x = work[0][0];
  result.y = work[1][0];
  result.z = work[2][0];
  result.w = work[3][0];
  *out     = result;

  return TRUE;
}

boolean blaze_matrix4f32_invert(const BMatrix4f32 *matrix, BMatrix4f32 *out) {
  real32      work[4][4];
  BMatrix4f32 result;
  uint32      i;
  uint32      j;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix inverse pointers must not be NULL");

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      work[i][j] = i == j ? 1 : 0;
    }
  }

  if (!b_matrix4f32_reduce(matrix, work, 4U)) {
    return FALSE;
  }

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      result.elements[i][j] = work[i][j];
    }
  }

  *out = result;

  return TRUE;
}

/*
Summary: eliminate one matrix and up to 4 right-hand sides in bounded storage.
*/
static boolean b_matrix4f64_reduce(const BMatrix4f64 *matrix, real64 right[4][4], uint32 right_count) {
  BMatrix4f64 a;
  real64      pivot_value;
  real64      factor;
  real64      temporary;
  uint32      column;
  uint32      row;
  uint32      k;
  uint32      pivot;

  a = *matrix;

  for (row = 0; row < 4; row++) {
    for (k = 0; k < 4; k++) {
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

  for (column = 0; column < 4; column++) {
    pivot = column;

    for (row = column + 1; row < 4; row++) {
      if (blaze_numerics_fabsf64(a.elements[row][column]) > blaze_numerics_fabsf64(a.elements[pivot][column])) {
        pivot = row;
      }
    }

    if (a.elements[pivot][column] == 0) {
      return FALSE;
    }

    if (pivot != column) {
      for (k = column; k < 4; k++) {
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

    for (row = column + 1; row < 4; row++) {
      factor = a.elements[row][column] / pivot_value;

      for (k = column + 1; k < 4; k++) {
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

  for (row = 4; row > 0; row--) {
    for (k = 0; k < right_count; k++) {
      temporary = right[row - 1][k];

      for (column = row; column < 4; column++) {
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

boolean blaze_matrix4f64_solve(const BMatrix4f64 *matrix, const BVector4f64 *right, BVector4f64 *out) {
  real64      work[4][4];
  BVector4f64 result;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && right != NULL && out != NULL, "Matrix solve pointers must not be NULL");

  work[0][0] = right->x;
  work[1][0] = right->y;
  work[2][0] = right->z;
  work[3][0] = right->w;

  if (!b_matrix4f64_reduce(matrix, work, 1U)) {
    return FALSE;
  }

  result.x = work[0][0];
  result.y = work[1][0];
  result.z = work[2][0];
  result.w = work[3][0];
  *out     = result;

  return TRUE;
}

boolean blaze_matrix4f64_invert(const BMatrix4f64 *matrix, BMatrix4f64 *out) {
  real64      work[4][4];
  BMatrix4f64 result;
  uint32      i;
  uint32      j;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL, "Matrix inverse pointers must not be NULL");

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      work[i][j] = i == j ? 1 : 0;
    }
  }

  if (!b_matrix4f64_reduce(matrix, work, 4U)) {
    return FALSE;
  }

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++) {
      result.elements[i][j] = work[i][j];
    }
  }

  *out = result;

  return TRUE;
}

BMathStatus blaze_matrixndf32_view_make(real32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdf32 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(real32), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf32_const_view_make(const real32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                              BMatrixNdConstf32 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(real32), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf32_fill(BMatrixNdf32 *out, real32 value) {
  size_t  out_span;
  uint32  row_count;
  uint32  column_count;
  uint32  i;
  uint32  j;
  real32 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf32_identity_set(BMatrixNdf32 *out) {
  size_t  out_span;
  uint32  row_count;
  uint32  column_count;
  uint32  i;
  uint32  j;
  real32 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != out->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = i == j ? 1 : 0;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf32_add(const BMatrixNdConstf32 *a, const BMatrixNdConstf32 *b, BMatrixNdf32 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  real32       *out_row;
  const real32 *a_row;
  const real32 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real32), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(real32), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = a_row[j] + b_row[j];
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf32_subtract(const BMatrixNdConstf32 *a, const BMatrixNdConstf32 *b, BMatrixNdf32 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  real32       *out_row;
  const real32 *a_row;
  const real32 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real32), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(real32), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = a_row[j] - b_row[j];
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf32_multiply_scalar(const BMatrixNdConstf32 *a, real32 scalar, BMatrixNdf32 *out) {
  size_t        a_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  real32       *out_row;
  const real32 *a_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real32), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = a_row[j] * scalar;
    }
  }

  return BMS_SUCCESS;
}

/* The shape, layout and overlap rules both products share. */
static BMathStatus b_matrices_product_validatef32(const BMatrixNdConstf32 *a, const BMatrixNdConstf32 *b, const BMatrixNdf32 *out) {
  size_t a_span;
  size_t b_span;
  size_t out_span;

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real32), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(real32), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->columns != b->rows || out->rows != a->rows || out->columns != b->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span)) {
    return BMS_OVERLAP;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf32_multiply(const BMatrixNdConstf32 *a, const BMatrixNdConstf32 *b, BMatrixNdf32 *out) {
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  status = b_matrices_product_validatef32(a, b, out);

  if (status != BMS_SUCCESS) {
    return status;
  }

#if BLAZE_BACKEND_OPENBLAS
  if (b_backend_openblas_multiplyf32(a->elements, a->row_stride, b->elements, b->row_stride, out->elements, out->row_stride, out->rows, a->columns,
                                     out->columns)) {
    return BMS_SUCCESS;
  }
#endif

  /* The kernel adds each element's products in the order of the inner index, on one thread. */
  blaze_kernel_matrix_multiplyf32(a->elements, a->row_stride, b->elements, b->row_stride, out->elements, out->row_stride, out->rows, a->columns,
                                  out->columns, NULL);

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf32_multiply_fused(const BMatrixNdConstf32 *a, const BMatrixNdConstf32 *b, BMatrixNdf32 *out) {
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  status = b_matrices_product_validatef32(a, b, out);

  if (status != BMS_SUCCESS) {
    return status;
  }

#if BLAZE_BACKEND_OPENBLAS
  if (b_backend_openblas_multiplyf32(a->elements, a->row_stride, b->elements, b->row_stride, out->elements, out->row_stride, out->rows, a->columns,
                                     out->columns)) {
    return BMS_SUCCESS;
  }
#endif

  /* The same order of the inner index as the unfused product, one rounding per term instead of two. */
  blaze_kernel_matrix_multiply_fusedf32(a->elements, a->row_stride, b->elements, b->row_stride, out->elements, out->row_stride, out->rows, a->columns,
                                        out->columns, NULL);

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf32_transpose(const BMatrixNdConstf32 *a, BMatrixNdf32 *out) {
  size_t        a_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  size_t        a_stride;
  size_t        out_stride;
  const real32 *a_elements;
  real32       *out_elements;
  uint32        i;
  uint32        j;
  real32        temporary;
  uint32        row_block;
  uint32        column_block;
  uint32        row_end;
  uint32        column_end;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real32), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->columns || out->columns != a->rows) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = a->rows;
  column_count = a->columns;
  a_stride     = a->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  out_elements = out->elements;

  if (nexus_memory_ranges_overlap(out_elements, out_span, a_elements, a_span)) {
    if (!(out_elements == a_elements && out_stride == a_stride && column_count == row_count && row_count == column_count) ||
        row_count != column_count) {
      return BMS_OVERLAP;
    }

    for (i = 0; i < column_count; i++) {
      for (j = i + 1U; j < row_count; j++) {
        temporary                                  = out_elements[((size_t)i * out_stride) + j];
        out_elements[((size_t)i * out_stride) + j] = out_elements[((size_t)j * out_stride) + i];
        out_elements[((size_t)j * out_stride) + i] = temporary;
      }
    }

    return BMS_SUCCESS;
  }

  row_block = 0;

  while (row_block < row_count) {
    row_end      = row_block + (row_count - row_block < 32U ? row_count - row_block : 32U);
    column_block = 0;

    while (column_block < column_count) {
      column_end = column_block + (column_count - column_block < 32U ? column_count - column_block : 32U);

      for (i = row_block; i < row_end; i++) {
        for (j = column_block; j < column_end; j++) {
          out_elements[((size_t)j * out_stride) + i] = a_elements[((size_t)i * a_stride) + j];
        }
      }

      column_block = column_end;
    }

    row_block = row_end;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf32_trace_get(const BMatrixNdConstf32 *a, real32 *out) {
  size_t a_span;
  uint32 i;
  real32 value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real32), &a_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  value = 0;

  for (i = 0; i < a->rows && i < a->columns; i++) {
    value += a->elements[((size_t)i * a->row_stride) + i];
  }

  *out = value;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_view_make(real64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdf64 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(real64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_const_view_make(const real64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                              BMatrixNdConstf64 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(real64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_fill(BMatrixNdf64 *out, real64 value) {
  size_t  out_span;
  uint32  row_count;
  uint32  column_count;
  uint32  i;
  uint32  j;
  real64 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_identity_set(BMatrixNdf64 *out) {
  size_t  out_span;
  uint32  row_count;
  uint32  column_count;
  uint32  i;
  uint32  j;
  real64 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != out->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = i == j ? 1 : 0;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_add(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, BMatrixNdf64 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  real64       *out_row;
  const real64 *a_row;
  const real64 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real64), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(real64), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = a_row[j] + b_row[j];
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_subtract(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, BMatrixNdf64 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  real64       *out_row;
  const real64 *a_row;
  const real64 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real64), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(real64), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = a_row[j] - b_row[j];
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_multiply_scalar(const BMatrixNdConstf64 *a, real64 scalar, BMatrixNdf64 *out) {
  size_t        a_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  real64       *out_row;
  const real64 *a_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real64), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = a_row[j] * scalar;
    }
  }

  return BMS_SUCCESS;
}

/* The shape, layout and overlap rules both products share. */
static BMathStatus b_matrices_product_validatef64(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, const BMatrixNdf64 *out) {
  size_t a_span;
  size_t b_span;
  size_t out_span;

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real64), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(real64), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->columns != b->rows || out->rows != a->rows || out->columns != b->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span)) {
    return BMS_OVERLAP;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_multiply(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, BMatrixNdf64 *out) {
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  status = b_matrices_product_validatef64(a, b, out);

  if (status != BMS_SUCCESS) {
    return status;
  }

#if BLAZE_BACKEND_OPENBLAS
  if (b_backend_openblas_multiplyf64(a->elements, a->row_stride, b->elements, b->row_stride, out->elements, out->row_stride, out->rows, a->columns,
                                     out->columns)) {
    return BMS_SUCCESS;
  }
#endif

  /* The kernel adds each element's products in the order of the inner index, on one thread. */
  blaze_kernel_matrix_multiplyf64(a->elements, a->row_stride, b->elements, b->row_stride, out->elements, out->row_stride, out->rows, a->columns,
                                  out->columns, NULL);

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_multiply_fused(const BMatrixNdConstf64 *a, const BMatrixNdConstf64 *b, BMatrixNdf64 *out) {
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  status = b_matrices_product_validatef64(a, b, out);

  if (status != BMS_SUCCESS) {
    return status;
  }

#if BLAZE_BACKEND_OPENBLAS
  if (b_backend_openblas_multiplyf64(a->elements, a->row_stride, b->elements, b->row_stride, out->elements, out->row_stride, out->rows, a->columns,
                                     out->columns)) {
    return BMS_SUCCESS;
  }
#endif

  /* The same order of the inner index as the unfused product, one rounding per term instead of two. */
  blaze_kernel_matrix_multiply_fusedf64(a->elements, a->row_stride, b->elements, b->row_stride, out->elements, out->row_stride, out->rows, a->columns,
                                        out->columns, NULL);

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_transpose(const BMatrixNdConstf64 *a, BMatrixNdf64 *out) {
  size_t        a_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  size_t        a_stride;
  size_t        out_stride;
  const real64 *a_elements;
  real64       *out_elements;
  uint32        i;
  uint32        j;
  real64        temporary;
  uint32        row_block;
  uint32        column_block;
  uint32        row_end;
  uint32        column_end;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real64), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->columns || out->columns != a->rows) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = a->rows;
  column_count = a->columns;
  a_stride     = a->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  out_elements = out->elements;

  if (nexus_memory_ranges_overlap(out_elements, out_span, a_elements, a_span)) {
    if (!(out_elements == a_elements && out_stride == a_stride && column_count == row_count && row_count == column_count) ||
        row_count != column_count) {
      return BMS_OVERLAP;
    }

    for (i = 0; i < column_count; i++) {
      for (j = i + 1U; j < row_count; j++) {
        temporary                                  = out_elements[((size_t)i * out_stride) + j];
        out_elements[((size_t)i * out_stride) + j] = out_elements[((size_t)j * out_stride) + i];
        out_elements[((size_t)j * out_stride) + i] = temporary;
      }
    }

    return BMS_SUCCESS;
  }

  row_block = 0;

  while (row_block < row_count) {
    row_end      = row_block + (row_count - row_block < 32U ? row_count - row_block : 32U);
    column_block = 0;

    while (column_block < column_count) {
      column_end = column_block + (column_count - column_block < 32U ? column_count - column_block : 32U);

      for (i = row_block; i < row_end; i++) {
        for (j = column_block; j < column_end; j++) {
          out_elements[((size_t)j * out_stride) + i] = a_elements[((size_t)i * a_stride) + j];
        }
      }

      column_block = column_end;
    }

    row_block = row_end;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_trace_get(const BMatrixNdConstf64 *a, real64 *out) {
  size_t a_span;
  uint32 i;
  real64 value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(real64), &a_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  value = 0;

  for (i = 0; i < a->rows && i < a->columns; i++) {
    value += a->elements[((size_t)i * a->row_stride) + i];
  }

  *out = value;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi8_view_make(int8 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdi8 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(int8), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi8_const_view_make(const int8 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                             BMatrixNdConsti8 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(int8), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi8_fill(BMatrixNdi8 *out, int8 value) {
  size_t out_span;
  uint32 row_count;
  uint32 column_count;
  uint32 i;
  uint32 j;
  int8  *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int8), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi8_identity_set(BMatrixNdi8 *out) {
  size_t out_span;
  uint32 row_count;
  uint32 column_count;
  uint32 i;
  uint32 j;
  int8  *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int8), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != out->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = i == j ? 1 : 0;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi8_add(const BMatrixNdConsti8 *a, const BMatrixNdConsti8 *b, BMatrixNdi8 *out) {
  size_t      a_span;
  size_t      b_span;
  size_t      out_span;
  uint32      row_count;
  uint32      column_count;
  uint32      i;
  uint32      j;
  int8       *out_row;
  const int8 *a_row;
  const int8 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int8), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(int8), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int8), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (int8)((int64)a_row[j] + (int64)b_row[j]);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi8_subtract(const BMatrixNdConsti8 *a, const BMatrixNdConsti8 *b, BMatrixNdi8 *out) {
  size_t      a_span;
  size_t      b_span;
  size_t      out_span;
  uint32      row_count;
  uint32      column_count;
  uint32      i;
  uint32      j;
  int8       *out_row;
  const int8 *a_row;
  const int8 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int8), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(int8), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int8), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (int8)((int64)a_row[j] - (int64)b_row[j]);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi8_multiply_scalar(const BMatrixNdConsti8 *a, int8 scalar, BMatrixNdi8 *out) {
  size_t      a_span;
  size_t      out_span;
  uint32      row_count;
  uint32      column_count;
  uint32      i;
  uint32      j;
  int8       *out_row;
  const int8 *a_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int8), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int8), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (int8)((int64)a_row[j] * (int64)scalar);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi8_multiply(const BMatrixNdConsti8 *a, const BMatrixNdConsti8 *b, BMatrixNdi8 *out) {
  size_t      a_span;
  size_t      b_span;
  size_t      out_span;
  uint32      row_count;
  uint32      column_count;
  uint32      inner_count;
  size_t      a_stride;
  size_t      b_stride;
  size_t      out_stride;
  const int8 *a_elements;
  const int8 *b_elements;
  int8       *out_elements;
  uint32      i;
  uint32      j;
  uint32      k;
  const int8 *a_row;
  const int8 *b_row;
  int8       *out_row;
  int8        left_value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int8), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(int8), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int8), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->columns != b->rows || out->rows != a->rows || out->columns != b->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span)) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;
  inner_count  = a->columns;
  a_stride     = a->row_stride;
  b_stride     = b->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  b_elements   = b->elements;
  out_elements = out->elements;

  for (i = 0; i < row_count; i++) {
    out_row = &out_elements[(size_t)i * out_stride];
    a_row   = &a_elements[(size_t)i * a_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = 0;
    }

    for (k = 0; k < inner_count; k++) {
      left_value = a_row[k];
      b_row      = &b_elements[(size_t)k * b_stride];

      for (j = 0; j < column_count; j++) {
        out_row[j] = (int8)((int64)out_row[j] + ((int64)left_value * (int64)b_row[j]));
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi8_transpose(const BMatrixNdConsti8 *a, BMatrixNdi8 *out) {
  size_t      a_span;
  size_t      out_span;
  uint32      row_count;
  uint32      column_count;
  size_t      a_stride;
  size_t      out_stride;
  const int8 *a_elements;
  int8       *out_elements;
  uint32      i;
  uint32      j;
  int8        temporary;
  uint32      row_block;
  uint32      column_block;
  uint32      row_end;
  uint32      column_end;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int8), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int8), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->columns || out->columns != a->rows) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = a->rows;
  column_count = a->columns;
  a_stride     = a->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  out_elements = out->elements;

  if (nexus_memory_ranges_overlap(out_elements, out_span, a_elements, a_span)) {
    if (!(out_elements == a_elements && out_stride == a_stride && column_count == row_count && row_count == column_count) ||
        row_count != column_count) {
      return BMS_OVERLAP;
    }

    for (i = 0; i < column_count; i++) {
      for (j = i + 1U; j < row_count; j++) {
        temporary                                  = out_elements[((size_t)i * out_stride) + j];
        out_elements[((size_t)i * out_stride) + j] = out_elements[((size_t)j * out_stride) + i];
        out_elements[((size_t)j * out_stride) + i] = temporary;
      }
    }

    return BMS_SUCCESS;
  }

  row_block = 0;

  while (row_block < row_count) {
    row_end      = row_block + (row_count - row_block < 32U ? row_count - row_block : 32U);
    column_block = 0;

    while (column_block < column_count) {
      column_end = column_block + (column_count - column_block < 32U ? column_count - column_block : 32U);

      for (i = row_block; i < row_end; i++) {
        for (j = column_block; j < column_end; j++) {
          out_elements[((size_t)j * out_stride) + i] = a_elements[((size_t)i * a_stride) + j];
        }
      }

      column_block = column_end;
    }

    row_block = row_end;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi8_trace_get(const BMatrixNdConsti8 *a, int8 *out) {
  size_t a_span;
  uint32 i;
  int64  value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int8), &a_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  value = 0;

  for (i = 0; i < a->rows && i < a->columns; i++) {
    value += (int64)a->elements[((size_t)i * a->row_stride) + i];
  }

  *out = (int8)(value);

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi16_view_make(int16 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdi16 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(int16), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi16_const_view_make(const int16 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                              BMatrixNdConsti16 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(int16), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi16_fill(BMatrixNdi16 *out, int16 value) {
  size_t out_span;
  uint32 row_count;
  uint32 column_count;
  uint32 i;
  uint32 j;
  int16 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi16_identity_set(BMatrixNdi16 *out) {
  size_t out_span;
  uint32 row_count;
  uint32 column_count;
  uint32 i;
  uint32 j;
  int16 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != out->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = i == j ? 1 : 0;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi16_add(const BMatrixNdConsti16 *a, const BMatrixNdConsti16 *b, BMatrixNdi16 *out) {
  size_t       a_span;
  size_t       b_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       i;
  uint32       j;
  int16       *out_row;
  const int16 *a_row;
  const int16 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int16), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(int16), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (int16)((int64)a_row[j] + (int64)b_row[j]);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi16_subtract(const BMatrixNdConsti16 *a, const BMatrixNdConsti16 *b, BMatrixNdi16 *out) {
  size_t       a_span;
  size_t       b_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       i;
  uint32       j;
  int16       *out_row;
  const int16 *a_row;
  const int16 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int16), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(int16), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (int16)((int64)a_row[j] - (int64)b_row[j]);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi16_multiply_scalar(const BMatrixNdConsti16 *a, int16 scalar, BMatrixNdi16 *out) {
  size_t       a_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       i;
  uint32       j;
  int16       *out_row;
  const int16 *a_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int16), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (int16)((int64)a_row[j] * (int64)scalar);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi16_multiply(const BMatrixNdConsti16 *a, const BMatrixNdConsti16 *b, BMatrixNdi16 *out) {
  size_t       a_span;
  size_t       b_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       inner_count;
  size_t       a_stride;
  size_t       b_stride;
  size_t       out_stride;
  const int16 *a_elements;
  const int16 *b_elements;
  int16       *out_elements;
  uint32       i;
  uint32       j;
  uint32       k;
  const int16 *a_row;
  const int16 *b_row;
  int16       *out_row;
  int16        left_value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int16), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(int16), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->columns != b->rows || out->rows != a->rows || out->columns != b->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span)) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;
  inner_count  = a->columns;
  a_stride     = a->row_stride;
  b_stride     = b->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  b_elements   = b->elements;
  out_elements = out->elements;

  for (i = 0; i < row_count; i++) {
    out_row = &out_elements[(size_t)i * out_stride];
    a_row   = &a_elements[(size_t)i * a_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = 0;
    }

    for (k = 0; k < inner_count; k++) {
      left_value = a_row[k];
      b_row      = &b_elements[(size_t)k * b_stride];

      for (j = 0; j < column_count; j++) {
        out_row[j] = (int16)((int64)out_row[j] + ((int64)left_value * (int64)b_row[j]));
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi16_transpose(const BMatrixNdConsti16 *a, BMatrixNdi16 *out) {
  size_t       a_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  size_t       a_stride;
  size_t       out_stride;
  const int16 *a_elements;
  int16       *out_elements;
  uint32       i;
  uint32       j;
  int16        temporary;
  uint32       row_block;
  uint32       column_block;
  uint32       row_end;
  uint32       column_end;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int16), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->columns || out->columns != a->rows) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = a->rows;
  column_count = a->columns;
  a_stride     = a->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  out_elements = out->elements;

  if (nexus_memory_ranges_overlap(out_elements, out_span, a_elements, a_span)) {
    if (!(out_elements == a_elements && out_stride == a_stride && column_count == row_count && row_count == column_count) ||
        row_count != column_count) {
      return BMS_OVERLAP;
    }

    for (i = 0; i < column_count; i++) {
      for (j = i + 1U; j < row_count; j++) {
        temporary                                  = out_elements[((size_t)i * out_stride) + j];
        out_elements[((size_t)i * out_stride) + j] = out_elements[((size_t)j * out_stride) + i];
        out_elements[((size_t)j * out_stride) + i] = temporary;
      }
    }

    return BMS_SUCCESS;
  }

  row_block = 0;

  while (row_block < row_count) {
    row_end      = row_block + (row_count - row_block < 32U ? row_count - row_block : 32U);
    column_block = 0;

    while (column_block < column_count) {
      column_end = column_block + (column_count - column_block < 32U ? column_count - column_block : 32U);

      for (i = row_block; i < row_end; i++) {
        for (j = column_block; j < column_end; j++) {
          out_elements[((size_t)j * out_stride) + i] = a_elements[((size_t)i * a_stride) + j];
        }
      }

      column_block = column_end;
    }

    row_block = row_end;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi16_trace_get(const BMatrixNdConsti16 *a, int16 *out) {
  size_t a_span;
  uint32 i;
  int64  value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int16), &a_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  value = 0;

  for (i = 0; i < a->rows && i < a->columns; i++) {
    value += (int64)a->elements[((size_t)i * a->row_stride) + i];
  }

  *out = (int16)(value);

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi32_view_make(int32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdi32 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(int32), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi32_const_view_make(const int32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                              BMatrixNdConsti32 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(int32), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi32_fill(BMatrixNdi32 *out, int32 value) {
  size_t out_span;
  uint32 row_count;
  uint32 column_count;
  uint32 i;
  uint32 j;
  int32 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi32_identity_set(BMatrixNdi32 *out) {
  size_t out_span;
  uint32 row_count;
  uint32 column_count;
  uint32 i;
  uint32 j;
  int32 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != out->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = i == j ? 1 : 0;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi32_add(const BMatrixNdConsti32 *a, const BMatrixNdConsti32 *b, BMatrixNdi32 *out) {
  size_t       a_span;
  size_t       b_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       i;
  uint32       j;
  int32       *out_row;
  const int32 *a_row;
  const int32 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int32), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(int32), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (int32)((int64)a_row[j] + (int64)b_row[j]);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi32_subtract(const BMatrixNdConsti32 *a, const BMatrixNdConsti32 *b, BMatrixNdi32 *out) {
  size_t       a_span;
  size_t       b_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       i;
  uint32       j;
  int32       *out_row;
  const int32 *a_row;
  const int32 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int32), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(int32), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (int32)((int64)a_row[j] - (int64)b_row[j]);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi32_multiply_scalar(const BMatrixNdConsti32 *a, int32 scalar, BMatrixNdi32 *out) {
  size_t       a_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       i;
  uint32       j;
  int32       *out_row;
  const int32 *a_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int32), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (int32)((int64)a_row[j] * (int64)scalar);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi32_multiply(const BMatrixNdConsti32 *a, const BMatrixNdConsti32 *b, BMatrixNdi32 *out) {
  size_t       a_span;
  size_t       b_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       inner_count;
  size_t       a_stride;
  size_t       b_stride;
  size_t       out_stride;
  const int32 *a_elements;
  const int32 *b_elements;
  int32       *out_elements;
  uint32       i;
  uint32       j;
  uint32       k;
  const int32 *a_row;
  const int32 *b_row;
  int32       *out_row;
  int32        left_value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int32), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(int32), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->columns != b->rows || out->rows != a->rows || out->columns != b->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span)) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;
  inner_count  = a->columns;
  a_stride     = a->row_stride;
  b_stride     = b->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  b_elements   = b->elements;
  out_elements = out->elements;

  for (i = 0; i < row_count; i++) {
    out_row = &out_elements[(size_t)i * out_stride];
    a_row   = &a_elements[(size_t)i * a_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = 0;
    }

    for (k = 0; k < inner_count; k++) {
      left_value = a_row[k];
      b_row      = &b_elements[(size_t)k * b_stride];

      for (j = 0; j < column_count; j++) {
        out_row[j] = (int32)((int64)out_row[j] + ((int64)left_value * (int64)b_row[j]));
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi32_transpose(const BMatrixNdConsti32 *a, BMatrixNdi32 *out) {
  size_t       a_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  size_t       a_stride;
  size_t       out_stride;
  const int32 *a_elements;
  int32       *out_elements;
  uint32       i;
  uint32       j;
  int32        temporary;
  uint32       row_block;
  uint32       column_block;
  uint32       row_end;
  uint32       column_end;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int32), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->columns || out->columns != a->rows) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = a->rows;
  column_count = a->columns;
  a_stride     = a->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  out_elements = out->elements;

  if (nexus_memory_ranges_overlap(out_elements, out_span, a_elements, a_span)) {
    if (!(out_elements == a_elements && out_stride == a_stride && column_count == row_count && row_count == column_count) ||
        row_count != column_count) {
      return BMS_OVERLAP;
    }

    for (i = 0; i < column_count; i++) {
      for (j = i + 1U; j < row_count; j++) {
        temporary                                  = out_elements[((size_t)i * out_stride) + j];
        out_elements[((size_t)i * out_stride) + j] = out_elements[((size_t)j * out_stride) + i];
        out_elements[((size_t)j * out_stride) + i] = temporary;
      }
    }

    return BMS_SUCCESS;
  }

  row_block = 0;

  while (row_block < row_count) {
    row_end      = row_block + (row_count - row_block < 32U ? row_count - row_block : 32U);
    column_block = 0;

    while (column_block < column_count) {
      column_end = column_block + (column_count - column_block < 32U ? column_count - column_block : 32U);

      for (i = row_block; i < row_end; i++) {
        for (j = column_block; j < column_end; j++) {
          out_elements[((size_t)j * out_stride) + i] = a_elements[((size_t)i * a_stride) + j];
        }
      }

      column_block = column_end;
    }

    row_block = row_end;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi32_trace_get(const BMatrixNdConsti32 *a, int32 *out) {
  size_t a_span;
  uint32 i;
  int64  value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int32), &a_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  value = 0;

  for (i = 0; i < a->rows && i < a->columns; i++) {
    value += (int64)a->elements[((size_t)i * a->row_stride) + i];
  }

  *out = (int32)(value);

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi64_view_make(int64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdi64 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(int64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi64_const_view_make(const int64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                              BMatrixNdConsti64 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(int64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi64_fill(BMatrixNdi64 *out, int64 value) {
  size_t out_span;
  uint32 row_count;
  uint32 column_count;
  uint32 i;
  uint32 j;
  int64 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi64_identity_set(BMatrixNdi64 *out) {
  size_t out_span;
  uint32 row_count;
  uint32 column_count;
  uint32 i;
  uint32 j;
  int64 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != out->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = i == j ? 1 : 0;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi64_add(const BMatrixNdConsti64 *a, const BMatrixNdConsti64 *b, BMatrixNdi64 *out) {
  size_t       a_span;
  size_t       b_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       i;
  uint32       j;
  int64       *out_row;
  const int64 *a_row;
  const int64 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int64), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(int64), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = a_row[j] + b_row[j];
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi64_subtract(const BMatrixNdConsti64 *a, const BMatrixNdConsti64 *b, BMatrixNdi64 *out) {
  size_t       a_span;
  size_t       b_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       i;
  uint32       j;
  int64       *out_row;
  const int64 *a_row;
  const int64 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int64), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(int64), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = a_row[j] - b_row[j];
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi64_multiply_scalar(const BMatrixNdConsti64 *a, int64 scalar, BMatrixNdi64 *out) {
  size_t       a_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       i;
  uint32       j;
  int64       *out_row;
  const int64 *a_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int64), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = a_row[j] * scalar;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi64_multiply(const BMatrixNdConsti64 *a, const BMatrixNdConsti64 *b, BMatrixNdi64 *out) {
  size_t       a_span;
  size_t       b_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       inner_count;
  size_t       a_stride;
  size_t       b_stride;
  size_t       out_stride;
  const int64 *a_elements;
  const int64 *b_elements;
  int64       *out_elements;
  uint32       i;
  uint32       j;
  uint32       k;
  const int64 *a_row;
  const int64 *b_row;
  int64       *out_row;
  int64        left_value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int64), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(int64), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->columns != b->rows || out->rows != a->rows || out->columns != b->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span)) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;
  inner_count  = a->columns;
  a_stride     = a->row_stride;
  b_stride     = b->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  b_elements   = b->elements;
  out_elements = out->elements;

  for (i = 0; i < row_count; i++) {
    out_row = &out_elements[(size_t)i * out_stride];
    a_row   = &a_elements[(size_t)i * a_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = 0;
    }

    for (k = 0; k < inner_count; k++) {
      left_value = a_row[k];
      b_row      = &b_elements[(size_t)k * b_stride];

      for (j = 0; j < column_count; j++) {
        out_row[j] = out_row[j] + (left_value * b_row[j]);
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi64_transpose(const BMatrixNdConsti64 *a, BMatrixNdi64 *out) {
  size_t       a_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  size_t       a_stride;
  size_t       out_stride;
  const int64 *a_elements;
  int64       *out_elements;
  uint32       i;
  uint32       j;
  int64        temporary;
  uint32       row_block;
  uint32       column_block;
  uint32       row_end;
  uint32       column_end;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int64), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(int64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->columns || out->columns != a->rows) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = a->rows;
  column_count = a->columns;
  a_stride     = a->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  out_elements = out->elements;

  if (nexus_memory_ranges_overlap(out_elements, out_span, a_elements, a_span)) {
    if (!(out_elements == a_elements && out_stride == a_stride && column_count == row_count && row_count == column_count) ||
        row_count != column_count) {
      return BMS_OVERLAP;
    }

    for (i = 0; i < column_count; i++) {
      for (j = i + 1U; j < row_count; j++) {
        temporary                                  = out_elements[((size_t)i * out_stride) + j];
        out_elements[((size_t)i * out_stride) + j] = out_elements[((size_t)j * out_stride) + i];
        out_elements[((size_t)j * out_stride) + i] = temporary;
      }
    }

    return BMS_SUCCESS;
  }

  row_block = 0;

  while (row_block < row_count) {
    row_end      = row_block + (row_count - row_block < 32U ? row_count - row_block : 32U);
    column_block = 0;

    while (column_block < column_count) {
      column_end = column_block + (column_count - column_block < 32U ? column_count - column_block : 32U);

      for (i = row_block; i < row_end; i++) {
        for (j = column_block; j < column_end; j++) {
          out_elements[((size_t)j * out_stride) + i] = a_elements[((size_t)i * a_stride) + j];
        }
      }

      column_block = column_end;
    }

    row_block = row_end;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndi64_trace_get(const BMatrixNdConsti64 *a, int64 *out) {
  size_t a_span;
  uint32 i;
  int64  value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(int64), &a_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  value = 0;

  for (i = 0; i < a->rows && i < a->columns; i++) {
    value += a->elements[((size_t)i * a->row_stride) + i];
  }

  *out = value;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu8_view_make(uint8 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdu8 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(uint8), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu8_const_view_make(const uint8 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                             BMatrixNdConstu8 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(uint8), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu8_fill(BMatrixNdu8 *out, uint8 value) {
  size_t out_span;
  uint32 row_count;
  uint32 column_count;
  uint32 i;
  uint32 j;
  uint8 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint8), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu8_identity_set(BMatrixNdu8 *out) {
  size_t out_span;
  uint32 row_count;
  uint32 column_count;
  uint32 i;
  uint32 j;
  uint8 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint8), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != out->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = i == j ? 1 : 0;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu8_add(const BMatrixNdConstu8 *a, const BMatrixNdConstu8 *b, BMatrixNdu8 *out) {
  size_t       a_span;
  size_t       b_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       i;
  uint32       j;
  uint8       *out_row;
  const uint8 *a_row;
  const uint8 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint8), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(uint8), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint8), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (uint8)((uint64)a_row[j] + (uint64)b_row[j]);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu8_subtract(const BMatrixNdConstu8 *a, const BMatrixNdConstu8 *b, BMatrixNdu8 *out) {
  size_t       a_span;
  size_t       b_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       i;
  uint32       j;
  uint8       *out_row;
  const uint8 *a_row;
  const uint8 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint8), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(uint8), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint8), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (uint8)((uint64)a_row[j] - (uint64)b_row[j]);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu8_multiply_scalar(const BMatrixNdConstu8 *a, uint8 scalar, BMatrixNdu8 *out) {
  size_t       a_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       i;
  uint32       j;
  uint8       *out_row;
  const uint8 *a_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint8), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint8), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (uint8)((uint64)a_row[j] * (uint64)scalar);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu8_multiply(const BMatrixNdConstu8 *a, const BMatrixNdConstu8 *b, BMatrixNdu8 *out) {
  size_t       a_span;
  size_t       b_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  uint32       inner_count;
  size_t       a_stride;
  size_t       b_stride;
  size_t       out_stride;
  const uint8 *a_elements;
  const uint8 *b_elements;
  uint8       *out_elements;
  uint32       i;
  uint32       j;
  uint32       k;
  const uint8 *a_row;
  const uint8 *b_row;
  uint8       *out_row;
  uint8        left_value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint8), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(uint8), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint8), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->columns != b->rows || out->rows != a->rows || out->columns != b->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span)) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;
  inner_count  = a->columns;
  a_stride     = a->row_stride;
  b_stride     = b->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  b_elements   = b->elements;
  out_elements = out->elements;

  for (i = 0; i < row_count; i++) {
    out_row = &out_elements[(size_t)i * out_stride];
    a_row   = &a_elements[(size_t)i * a_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = 0;
    }

    for (k = 0; k < inner_count; k++) {
      left_value = a_row[k];
      b_row      = &b_elements[(size_t)k * b_stride];

      for (j = 0; j < column_count; j++) {
        out_row[j] = (uint8)((uint64)out_row[j] + ((uint64)left_value * (uint64)b_row[j]));
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu8_transpose(const BMatrixNdConstu8 *a, BMatrixNdu8 *out) {
  size_t       a_span;
  size_t       out_span;
  uint32       row_count;
  uint32       column_count;
  size_t       a_stride;
  size_t       out_stride;
  const uint8 *a_elements;
  uint8       *out_elements;
  uint32       i;
  uint32       j;
  uint8        temporary;
  uint32       row_block;
  uint32       column_block;
  uint32       row_end;
  uint32       column_end;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint8), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint8), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->columns || out->columns != a->rows) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = a->rows;
  column_count = a->columns;
  a_stride     = a->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  out_elements = out->elements;

  if (nexus_memory_ranges_overlap(out_elements, out_span, a_elements, a_span)) {
    if (!(out_elements == a_elements && out_stride == a_stride && column_count == row_count && row_count == column_count) ||
        row_count != column_count) {
      return BMS_OVERLAP;
    }

    for (i = 0; i < column_count; i++) {
      for (j = i + 1U; j < row_count; j++) {
        temporary                                  = out_elements[((size_t)i * out_stride) + j];
        out_elements[((size_t)i * out_stride) + j] = out_elements[((size_t)j * out_stride) + i];
        out_elements[((size_t)j * out_stride) + i] = temporary;
      }
    }

    return BMS_SUCCESS;
  }

  row_block = 0;

  while (row_block < row_count) {
    row_end      = row_block + (row_count - row_block < 32U ? row_count - row_block : 32U);
    column_block = 0;

    while (column_block < column_count) {
      column_end = column_block + (column_count - column_block < 32U ? column_count - column_block : 32U);

      for (i = row_block; i < row_end; i++) {
        for (j = column_block; j < column_end; j++) {
          out_elements[((size_t)j * out_stride) + i] = a_elements[((size_t)i * a_stride) + j];
        }
      }

      column_block = column_end;
    }

    row_block = row_end;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu8_trace_get(const BMatrixNdConstu8 *a, uint8 *out) {
  size_t a_span;
  uint32 i;
  uint64 value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint8), &a_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  value = 0;

  for (i = 0; i < a->rows && i < a->columns; i++) {
    value += (uint64)a->elements[((size_t)i * a->row_stride) + i];
  }

  *out = (uint8)(value);

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_view_make(uint16 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdu16 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(uint16), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_const_view_make(const uint16 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                              BMatrixNdConstu16 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(uint16), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_fill(BMatrixNdu16 *out, uint16 value) {
  size_t  out_span;
  uint32  row_count;
  uint32  column_count;
  uint32  i;
  uint32  j;
  uint16 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_identity_set(BMatrixNdu16 *out) {
  size_t  out_span;
  uint32  row_count;
  uint32  column_count;
  uint32  i;
  uint32  j;
  uint16 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != out->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = i == j ? 1 : 0;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_add(const BMatrixNdConstu16 *a, const BMatrixNdConstu16 *b, BMatrixNdu16 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  uint16       *out_row;
  const uint16 *a_row;
  const uint16 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint16), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(uint16), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (uint16)((uint64)a_row[j] + (uint64)b_row[j]);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_subtract(const BMatrixNdConstu16 *a, const BMatrixNdConstu16 *b, BMatrixNdu16 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  uint16       *out_row;
  const uint16 *a_row;
  const uint16 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint16), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(uint16), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (uint16)((uint64)a_row[j] - (uint64)b_row[j]);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_multiply_scalar(const BMatrixNdConstu16 *a, uint16 scalar, BMatrixNdu16 *out) {
  size_t        a_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  uint16       *out_row;
  const uint16 *a_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint16), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (uint16)((uint64)a_row[j] * (uint64)scalar);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_multiply(const BMatrixNdConstu16 *a, const BMatrixNdConstu16 *b, BMatrixNdu16 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        inner_count;
  size_t        a_stride;
  size_t        b_stride;
  size_t        out_stride;
  const uint16 *a_elements;
  const uint16 *b_elements;
  uint16       *out_elements;
  uint32        i;
  uint32        j;
  uint32        k;
  const uint16 *a_row;
  const uint16 *b_row;
  uint16       *out_row;
  uint16        left_value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint16), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(uint16), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->columns != b->rows || out->rows != a->rows || out->columns != b->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span)) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;
  inner_count  = a->columns;
  a_stride     = a->row_stride;
  b_stride     = b->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  b_elements   = b->elements;
  out_elements = out->elements;

  for (i = 0; i < row_count; i++) {
    out_row = &out_elements[(size_t)i * out_stride];
    a_row   = &a_elements[(size_t)i * a_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = 0;
    }

    for (k = 0; k < inner_count; k++) {
      left_value = a_row[k];
      b_row      = &b_elements[(size_t)k * b_stride];

      for (j = 0; j < column_count; j++) {
        out_row[j] = (uint16)((uint64)out_row[j] + ((uint64)left_value * (uint64)b_row[j]));
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_transpose(const BMatrixNdConstu16 *a, BMatrixNdu16 *out) {
  size_t        a_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  size_t        a_stride;
  size_t        out_stride;
  const uint16 *a_elements;
  uint16       *out_elements;
  uint32        i;
  uint32        j;
  uint16        temporary;
  uint32        row_block;
  uint32        column_block;
  uint32        row_end;
  uint32        column_end;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint16), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint16), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->columns || out->columns != a->rows) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = a->rows;
  column_count = a->columns;
  a_stride     = a->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  out_elements = out->elements;

  if (nexus_memory_ranges_overlap(out_elements, out_span, a_elements, a_span)) {
    if (!(out_elements == a_elements && out_stride == a_stride && column_count == row_count && row_count == column_count) ||
        row_count != column_count) {
      return BMS_OVERLAP;
    }

    for (i = 0; i < column_count; i++) {
      for (j = i + 1U; j < row_count; j++) {
        temporary                                  = out_elements[((size_t)i * out_stride) + j];
        out_elements[((size_t)i * out_stride) + j] = out_elements[((size_t)j * out_stride) + i];
        out_elements[((size_t)j * out_stride) + i] = temporary;
      }
    }

    return BMS_SUCCESS;
  }

  row_block = 0;

  while (row_block < row_count) {
    row_end      = row_block + (row_count - row_block < 32U ? row_count - row_block : 32U);
    column_block = 0;

    while (column_block < column_count) {
      column_end = column_block + (column_count - column_block < 32U ? column_count - column_block : 32U);

      for (i = row_block; i < row_end; i++) {
        for (j = column_block; j < column_end; j++) {
          out_elements[((size_t)j * out_stride) + i] = a_elements[((size_t)i * a_stride) + j];
        }
      }

      column_block = column_end;
    }

    row_block = row_end;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu16_trace_get(const BMatrixNdConstu16 *a, uint16 *out) {
  size_t a_span;
  uint32 i;
  uint64 value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint16), &a_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  value = 0;

  for (i = 0; i < a->rows && i < a->columns; i++) {
    value += (uint64)a->elements[((size_t)i * a->row_stride) + i];
  }

  *out = (uint16)(value);

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu32_view_make(uint32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdu32 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(uint32), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu32_const_view_make(const uint32 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                              BMatrixNdConstu32 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(uint32), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu32_fill(BMatrixNdu32 *out, uint32 value) {
  size_t  out_span;
  uint32  row_count;
  uint32  column_count;
  uint32  i;
  uint32  j;
  uint32 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu32_identity_set(BMatrixNdu32 *out) {
  size_t  out_span;
  uint32  row_count;
  uint32  column_count;
  uint32  i;
  uint32  j;
  uint32 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != out->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = i == j ? 1 : 0;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu32_add(const BMatrixNdConstu32 *a, const BMatrixNdConstu32 *b, BMatrixNdu32 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  uint32       *out_row;
  const uint32 *a_row;
  const uint32 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint32), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(uint32), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (uint32)((uint64)a_row[j] + (uint64)b_row[j]);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu32_subtract(const BMatrixNdConstu32 *a, const BMatrixNdConstu32 *b, BMatrixNdu32 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  uint32       *out_row;
  const uint32 *a_row;
  const uint32 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint32), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(uint32), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (uint32)((uint64)a_row[j] - (uint64)b_row[j]);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu32_multiply_scalar(const BMatrixNdConstu32 *a, uint32 scalar, BMatrixNdu32 *out) {
  size_t        a_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  uint32       *out_row;
  const uint32 *a_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint32), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = (uint32)((uint64)a_row[j] * (uint64)scalar);
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu32_multiply(const BMatrixNdConstu32 *a, const BMatrixNdConstu32 *b, BMatrixNdu32 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        inner_count;
  size_t        a_stride;
  size_t        b_stride;
  size_t        out_stride;
  const uint32 *a_elements;
  const uint32 *b_elements;
  uint32       *out_elements;
  uint32        i;
  uint32        j;
  uint32        k;
  const uint32 *a_row;
  const uint32 *b_row;
  uint32       *out_row;
  uint32        left_value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint32), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(uint32), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->columns != b->rows || out->rows != a->rows || out->columns != b->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span)) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;
  inner_count  = a->columns;
  a_stride     = a->row_stride;
  b_stride     = b->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  b_elements   = b->elements;
  out_elements = out->elements;

  for (i = 0; i < row_count; i++) {
    out_row = &out_elements[(size_t)i * out_stride];
    a_row   = &a_elements[(size_t)i * a_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = 0;
    }

    for (k = 0; k < inner_count; k++) {
      left_value = a_row[k];
      b_row      = &b_elements[(size_t)k * b_stride];

      for (j = 0; j < column_count; j++) {
        out_row[j] = (uint32)((uint64)out_row[j] + ((uint64)left_value * (uint64)b_row[j]));
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu32_transpose(const BMatrixNdConstu32 *a, BMatrixNdu32 *out) {
  size_t        a_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  size_t        a_stride;
  size_t        out_stride;
  const uint32 *a_elements;
  uint32       *out_elements;
  uint32        i;
  uint32        j;
  uint32        temporary;
  uint32        row_block;
  uint32        column_block;
  uint32        row_end;
  uint32        column_end;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint32), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->columns || out->columns != a->rows) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = a->rows;
  column_count = a->columns;
  a_stride     = a->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  out_elements = out->elements;

  if (nexus_memory_ranges_overlap(out_elements, out_span, a_elements, a_span)) {
    if (!(out_elements == a_elements && out_stride == a_stride && column_count == row_count && row_count == column_count) ||
        row_count != column_count) {
      return BMS_OVERLAP;
    }

    for (i = 0; i < column_count; i++) {
      for (j = i + 1U; j < row_count; j++) {
        temporary                                  = out_elements[((size_t)i * out_stride) + j];
        out_elements[((size_t)i * out_stride) + j] = out_elements[((size_t)j * out_stride) + i];
        out_elements[((size_t)j * out_stride) + i] = temporary;
      }
    }

    return BMS_SUCCESS;
  }

  row_block = 0;

  while (row_block < row_count) {
    row_end      = row_block + (row_count - row_block < 32U ? row_count - row_block : 32U);
    column_block = 0;

    while (column_block < column_count) {
      column_end = column_block + (column_count - column_block < 32U ? column_count - column_block : 32U);

      for (i = row_block; i < row_end; i++) {
        for (j = column_block; j < column_end; j++) {
          out_elements[((size_t)j * out_stride) + i] = a_elements[((size_t)i * a_stride) + j];
        }
      }

      column_block = column_end;
    }

    row_block = row_end;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu32_trace_get(const BMatrixNdConstu32 *a, uint32 *out) {
  size_t a_span;
  uint32 i;
  uint64 value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint32), &a_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  value = 0;

  for (i = 0; i < a->rows && i < a->columns; i++) {
    value += (uint64)a->elements[((size_t)i * a->row_stride) + i];
  }

  *out = (uint32)(value);

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu64_view_make(uint64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity, BMatrixNdu64 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(uint64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu64_const_view_make(const uint64 *elements, uint32 rows, uint32 columns, size_t row_stride, size_t capacity,
                                              BMatrixNdConstu64 *out) {
  size_t span;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix view output must not be NULL");

  if (!blaze_matrixnd_layout_validate(elements, rows, columns, row_stride, capacity, sizeof(uint64), &span)) {
    return BMS_INVALID_ARGUMENT;
  }

  out->elements   = elements;
  out->rows       = rows;
  out->columns    = columns;
  out->row_stride = row_stride;
  out->capacity   = capacity;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu64_fill(BMatrixNdu64 *out, uint64 value) {
  size_t  out_span;
  uint32  row_count;
  uint32  column_count;
  uint32  i;
  uint32  j;
  uint64 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu64_identity_set(BMatrixNdu64 *out) {
  size_t  out_span;
  uint32  row_count;
  uint32  column_count;
  uint32  i;
  uint32  j;
  uint64 *out_row;

  NEXUS_PROGRAM_PRECONDITION(out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != out->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = i == j ? 1 : 0;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu64_add(const BMatrixNdConstu64 *a, const BMatrixNdConstu64 *b, BMatrixNdu64 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  uint64       *out_row;
  const uint64 *a_row;
  const uint64 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint64), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(uint64), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = a_row[j] + b_row[j];
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu64_subtract(const BMatrixNdConstu64 *a, const BMatrixNdConstu64 *b, BMatrixNdu64 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  uint64       *out_row;
  const uint64 *a_row;
  const uint64 *b_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint64), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(uint64), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->rows != b->rows || a->columns != b->columns || out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns)) ||
      (nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span) &&
       !(out->elements == b->elements && out->row_stride == b->row_stride && out->rows == b->rows && out->columns == b->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];
    b_row   = &b->elements[(size_t)i * b->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = a_row[j] - b_row[j];
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu64_multiply_scalar(const BMatrixNdConstu64 *a, uint64 scalar, BMatrixNdu64 *out) {
  size_t        a_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        i;
  uint32        j;
  uint64       *out_row;
  const uint64 *a_row;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint64), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->rows || out->columns != a->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if ((nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) &&
       !(out->elements == a->elements && out->row_stride == a->row_stride && out->rows == a->rows && out->columns == a->columns))) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;

  for (i = 0; i < row_count; i++) {
    out_row = &out->elements[(size_t)i * out->row_stride];
    a_row   = &a->elements[(size_t)i * a->row_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = a_row[j] * scalar;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu64_multiply(const BMatrixNdConstu64 *a, const BMatrixNdConstu64 *b, BMatrixNdu64 *out) {
  size_t        a_span;
  size_t        b_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  uint32        inner_count;
  size_t        a_stride;
  size_t        b_stride;
  size_t        out_stride;
  const uint64 *a_elements;
  const uint64 *b_elements;
  uint64       *out_elements;
  uint32        i;
  uint32        j;
  uint32        k;
  const uint64 *a_row;
  const uint64 *b_row;
  uint64       *out_row;
  uint64        left_value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && b != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint64), &a_span) ||
      !blaze_matrixnd_layout_validate(b->elements, b->rows, b->columns, b->row_stride, b->capacity, sizeof(uint64), &b_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (a->columns != b->rows || out->rows != a->rows || out->columns != b->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  if (nexus_memory_ranges_overlap(out->elements, out_span, a->elements, a_span) ||
      nexus_memory_ranges_overlap(out->elements, out_span, b->elements, b_span)) {
    return BMS_OVERLAP;
  }

  row_count    = out->rows;
  column_count = out->columns;
  inner_count  = a->columns;
  a_stride     = a->row_stride;
  b_stride     = b->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  b_elements   = b->elements;
  out_elements = out->elements;

  for (i = 0; i < row_count; i++) {
    out_row = &out_elements[(size_t)i * out_stride];
    a_row   = &a_elements[(size_t)i * a_stride];

    for (j = 0; j < column_count; j++) {
      out_row[j] = 0;
    }

    for (k = 0; k < inner_count; k++) {
      left_value = a_row[k];
      b_row      = &b_elements[(size_t)k * b_stride];

      for (j = 0; j < column_count; j++) {
        out_row[j] = out_row[j] + (left_value * b_row[j]);
      }
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu64_transpose(const BMatrixNdConstu64 *a, BMatrixNdu64 *out) {
  size_t        a_span;
  size_t        out_span;
  uint32        row_count;
  uint32        column_count;
  size_t        a_stride;
  size_t        out_stride;
  const uint64 *a_elements;
  uint64       *out_elements;
  uint32        i;
  uint32        j;
  uint64        temporary;
  uint32        row_block;
  uint32        column_block;
  uint32        row_end;
  uint32        column_end;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint64), &a_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(uint64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  if (out->rows != a->columns || out->columns != a->rows) {
    return BMS_SHAPE_MISMATCH;
  }

  row_count    = a->rows;
  column_count = a->columns;
  a_stride     = a->row_stride;
  out_stride   = out->row_stride;
  a_elements   = a->elements;
  out_elements = out->elements;

  if (nexus_memory_ranges_overlap(out_elements, out_span, a_elements, a_span)) {
    if (!(out_elements == a_elements && out_stride == a_stride && column_count == row_count && row_count == column_count) ||
        row_count != column_count) {
      return BMS_OVERLAP;
    }

    for (i = 0; i < column_count; i++) {
      for (j = i + 1U; j < row_count; j++) {
        temporary                                  = out_elements[((size_t)i * out_stride) + j];
        out_elements[((size_t)i * out_stride) + j] = out_elements[((size_t)j * out_stride) + i];
        out_elements[((size_t)j * out_stride) + i] = temporary;
      }
    }

    return BMS_SUCCESS;
  }

  row_block = 0;

  while (row_block < row_count) {
    row_end      = row_block + (row_count - row_block < 32U ? row_count - row_block : 32U);
    column_block = 0;

    while (column_block < column_count) {
      column_end = column_block + (column_count - column_block < 32U ? column_count - column_block : 32U);

      for (i = row_block; i < row_end; i++) {
        for (j = column_block; j < column_end; j++) {
          out_elements[((size_t)j * out_stride) + i] = a_elements[((size_t)i * a_stride) + j];
        }
      }

      column_block = column_end;
    }

    row_block = row_end;
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndu64_trace_get(const BMatrixNdConstu64 *a, uint64 *out) {
  size_t a_span;
  uint32 i;
  uint64 value;

  NEXUS_PROGRAM_PRECONDITION(a != NULL && out != NULL, "Matrix descriptors/output must not be NULL");

  if (!blaze_matrixnd_layout_validate(a->elements, a->rows, a->columns, a->row_stride, a->capacity, sizeof(uint64), &a_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  value = 0;

  for (i = 0; i < a->rows && i < a->columns; i++) {
    value += a->elements[((size_t)i * a->row_stride) + i];
  }

  *out = value;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf32_workspace_count_get(uint32 dimension, uint32 right_columns, size_t *out_count) {
  size_t maximum_count;
  size_t square;
  size_t right_count;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "Workspace count output must not be NULL");

  maximum_count = (size_t)-1 / sizeof(real32);

  if (dimension == 0 || (size_t)dimension > maximum_count / dimension || (size_t)right_columns > maximum_count / dimension) {
    return BMS_INVALID_ARGUMENT;
  }

  square      = (size_t)dimension * dimension;
  right_count = (size_t)dimension * right_columns;

  if (square > maximum_count - right_count) {
    return BMS_INVALID_ARGUMENT;
  }

  *out_count = square + right_count;

  return BMS_SUCCESS;
}

/*
Summary: eliminate packed finite matrices and right-hand sides with partial pivoting.
*/
static BMathStatus b_matrices_reduce_ndf32(real32 *a, real32 *right, uint32 dimension, uint32 right_columns, boolean *out_odd) {
  real32 pivot_magnitude;
  real32 magnitude;
  real32 pivot_value;
  real32 factor;
  real32 temporary;
  uint32 column;
  uint32 row;
  uint32 k;
  uint32 pivot;

  *out_odd = FALSE;

  for (column = 0; column < dimension; column++) {
    pivot           = column;
    pivot_magnitude = blaze_numerics_fabsf32(a[((size_t)column * dimension) + column]);

    for (row = column + 1U; row < dimension; row++) {
      magnitude = blaze_numerics_fabsf32(a[((size_t)row * dimension) + column]);

      if (magnitude > pivot_magnitude) {
        pivot           = row;
        pivot_magnitude = magnitude;
      }
    }

    if (pivot_magnitude == 0) {
      return BMS_SINGULAR;
    }

    if (pivot != column) {
      *out_odd = *out_odd ? FALSE : TRUE;

      for (k = column; k < dimension; k++) {
        temporary                           = a[((size_t)column * dimension) + k];
        a[((size_t)column * dimension) + k] = a[((size_t)pivot * dimension) + k];
        a[((size_t)pivot * dimension) + k]  = temporary;
      }

      for (k = 0; k < right_columns; k++) {
        temporary                                   = right[((size_t)column * right_columns) + k];
        right[((size_t)column * right_columns) + k] = right[((size_t)pivot * right_columns) + k];
        right[((size_t)pivot * right_columns) + k]  = temporary;
      }
    }

    pivot_value = a[((size_t)column * dimension) + column];

    for (row = column + 1U; row < dimension; row++) {
      factor = a[((size_t)row * dimension) + column] / pivot_value;

      for (k = column + 1U; k < dimension; k++) {
        a[((size_t)row * dimension) + k] -= factor * a[((size_t)column * dimension) + k];

        if (!(a[((size_t)row * dimension) + k] >= -REAL32_MAX_VAL && a[((size_t)row * dimension) + k] <= REAL32_MAX_VAL)) {
          return BMS_NONFINITE;
        }
      }

      for (k = 0; k < right_columns; k++) {
        right[((size_t)row * right_columns) + k] -= factor * right[((size_t)column * right_columns) + k];

        if (!(right[((size_t)row * right_columns) + k] >= -REAL32_MAX_VAL && right[((size_t)row * right_columns) + k] <= REAL32_MAX_VAL)) {
          return BMS_NONFINITE;
        }
      }
    }
  }

  for (row = dimension; row > 0; row--) {
    for (k = 0; k < right_columns; k++) {
      temporary = right[((size_t)(row - 1U) * right_columns) + k];

      for (column = row; column < dimension; column++) {
        temporary -= a[((size_t)(row - 1U) * dimension) + column] * right[((size_t)column * right_columns) + k];
      }

      right[((size_t)(row - 1U) * right_columns) + k] = temporary / a[((size_t)(row - 1U) * dimension) + (row - 1U)];

      if (!(right[((size_t)(row - 1U) * right_columns) + k] >= -REAL32_MAX_VAL &&
            right[((size_t)(row - 1U) * right_columns) + k] <= REAL32_MAX_VAL)) {
        return BMS_NONFINITE;
      }
    }
  }

  return BMS_SUCCESS;
}

/*
Summary: perform one checked, transactional solve, using an identity RHS for inversion.
*/
static BMathStatus b_matrices_solve_ndf32(const BMatrixNdConstf32 *matrix, const BMatrixNdConstf32 *right, BMatrixNdf32 *out, real32 *workspace,
                                          size_t workspace_count) {
  BMathStatus status;
  size_t      matrix_span;
  size_t      right_span;
  size_t      out_span;
  size_t      required_count;
  size_t      square;
  real32     *right_work;
  uint32      dimension;
  uint32      right_columns;
  uint32      i;
  uint32      j;
  boolean     odd;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL && workspace != NULL, "Matrix solve descriptors/workspace must not be NULL");

  if (!blaze_matrixnd_layout_validate(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, sizeof(real32),
                                      &matrix_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real32), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  dimension     = matrix->rows;
  right_columns = right != NULL ? right->columns : dimension;

  if (matrix->columns != dimension || out->rows != dimension || out->columns != right_columns) {
    return BMS_SHAPE_MISMATCH;
  }

  right_span = 0;

  if (right != NULL) {
    if (!blaze_matrixnd_layout_validate(right->elements, right->rows, right->columns, right->row_stride, right->capacity, sizeof(real32),
                                        &right_span)) {
      return BMS_INVALID_ARGUMENT;
    }

    if (right->rows != dimension) {
      return BMS_SHAPE_MISMATCH;
    }
  }

  status = blaze_matrixndf32_workspace_count_get(dimension, right_columns, &required_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (workspace_count < required_count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (workspace_count > (size_t)-1 / sizeof(real32) || required_count * sizeof(real32) > (size_t)-1 - (size_t)workspace) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(workspace, required_count * sizeof(real32), matrix->elements, matrix_span) ||
      nexus_memory_ranges_overlap(workspace, required_count * sizeof(real32), out->elements, out_span) ||
      (right != NULL && nexus_memory_ranges_overlap(workspace, required_count * sizeof(real32), right->elements, right_span))) {
    return BMS_OVERLAP;
  }

  square     = (size_t)dimension * dimension;
  right_work = &workspace[square];

  for (i = 0; i < dimension; i++) {
    for (j = 0; j < dimension; j++) {
      workspace[((size_t)i * dimension) + j] = matrix->elements[((size_t)i * matrix->row_stride) + j];

      if (!(workspace[((size_t)i * dimension) + j] >= -REAL32_MAX_VAL && workspace[((size_t)i * dimension) + j] <= REAL32_MAX_VAL)) {
        return BMS_NONFINITE;
      }
    }

    for (j = 0; j < right_columns; j++) {
      if (right != NULL) {
        right_work[((size_t)i * right_columns) + j] = right->elements[((size_t)i * right->row_stride) + j];
      } else {
        right_work[((size_t)i * right_columns) + j] = i == j ? 1.0F : 0.0F;
      }

      if (!(right_work[((size_t)i * right_columns) + j] >= -REAL32_MAX_VAL && right_work[((size_t)i * right_columns) + j] <= REAL32_MAX_VAL)) {
        return BMS_NONFINITE;
      }
    }
  }

  status = b_matrices_reduce_ndf32(workspace, right_work, dimension, right_columns, &odd);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (i = 0; i < dimension; i++) {
    for (j = 0; j < right_columns; j++) {
      out->elements[((size_t)i * out->row_stride) + j] = right_work[((size_t)i * right_columns) + j];
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf32_solve(const BMatrixNdConstf32 *matrix, const BMatrixNdConstf32 *right, BMatrixNdf32 *out, real32 *workspace,
                                    size_t workspace_count) {
  NEXUS_PROGRAM_PRECONDITION(right != NULL, "Matrix solve RHS must not be NULL");

  return b_matrices_solve_ndf32(matrix, right, out, workspace, workspace_count);
}

BMathStatus blaze_matrixndf32_invert(const BMatrixNdConstf32 *matrix, BMatrixNdf32 *out, real32 *workspace, size_t workspace_count) {
  return b_matrices_solve_ndf32(matrix, NULL, out, workspace, workspace_count);
}

BMathStatus blaze_matrixndf32_determinant_get(const BMatrixNdConstf32 *matrix, real32 *out, real32 *workspace, size_t workspace_count) {
  BMathStatus status;
  size_t      matrix_span;
  size_t      required_count;
  uint32      dimension;
  uint32      i;
  uint32      j;
  boolean     odd;
  real32      mantissa;
  real32      fraction;
  real32      value;
  int32       pivot_exponent;
  int32       normalization_exponent;
  int64       exponent_sum;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL && workspace != NULL, "Determinant descriptors/output/workspace must not be NULL");

  if (!blaze_matrixnd_layout_validate(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, sizeof(real32),
                                      &matrix_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  dimension = matrix->rows;

  if (matrix->columns != dimension) {
    return BMS_SHAPE_MISMATCH;
  }

  status = blaze_matrixndf32_workspace_count_get(dimension, 0U, &required_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (workspace_count < required_count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (workspace_count > (size_t)-1 / sizeof(real32) || required_count * sizeof(real32) > (size_t)-1 - (size_t)workspace) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(workspace, required_count * sizeof(real32), matrix->elements, matrix_span) ||
      nexus_memory_ranges_overlap(workspace, required_count * sizeof(real32), out, sizeof(real32))) {
    return BMS_OVERLAP;
  }

  for (i = 0; i < dimension; i++) {
    for (j = 0; j < dimension; j++) {
      value = matrix->elements[((size_t)i * matrix->row_stride) + j];

      if (!(value >= -REAL32_MAX_VAL && value <= REAL32_MAX_VAL)) {
        return BMS_NONFINITE;
      }

      workspace[((size_t)i * dimension) + j] = value;
    }
  }

  status = b_matrices_reduce_ndf32(workspace, NULL, dimension, 0U, &odd);

  if (status == BMS_SINGULAR) {
    *out = 0;

    return BMS_SUCCESS;
  }

  if (status != BMS_SUCCESS) {
    return status;
  }

  mantissa     = odd ? -1 : 1;
  exponent_sum = 0;

  for (i = 0; i < dimension; i++) {
    fraction = blaze_numerics_frexpf32(workspace[((size_t)i * dimension) + i], &pivot_exponent);
    mantissa = blaze_numerics_frexpf32(mantissa * fraction, &normalization_exponent);
    exponent_sum += (int64)pivot_exponent + (int64)normalization_exponent;
  }

  if (exponent_sum > INT32_MAX_VAL) {
    return BMS_NONFINITE;
  }

  value = exponent_sum < INT32_MIN_VAL ? mantissa * 0 : blaze_numerics_ldexpf32(mantissa, (int32)exponent_sum);

  if (!(value >= -REAL32_MAX_VAL && value <= REAL32_MAX_VAL)) {
    return BMS_NONFINITE;
  }

  *out = value;

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_workspace_count_get(uint32 dimension, uint32 right_columns, size_t *out_count) {
  size_t maximum_count;
  size_t square;
  size_t right_count;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "Workspace count output must not be NULL");

  maximum_count = (size_t)-1 / sizeof(real64);

  if (dimension == 0 || (size_t)dimension > maximum_count / dimension || (size_t)right_columns > maximum_count / dimension) {
    return BMS_INVALID_ARGUMENT;
  }

  square      = (size_t)dimension * dimension;
  right_count = (size_t)dimension * right_columns;

  if (square > maximum_count - right_count) {
    return BMS_INVALID_ARGUMENT;
  }

  *out_count = square + right_count;

  return BMS_SUCCESS;
}

/*
Summary: eliminate packed finite matrices and right-hand sides with partial pivoting.
*/
static BMathStatus b_matrices_reduce_ndf64(real64 *a, real64 *right, uint32 dimension, uint32 right_columns, boolean *out_odd) {
  real64 pivot_magnitude;
  real64 magnitude;
  real64 pivot_value;
  real64 factor;
  real64 temporary;
  uint32 column;
  uint32 row;
  uint32 k;
  uint32 pivot;

  *out_odd = FALSE;

  for (column = 0; column < dimension; column++) {
    pivot           = column;
    pivot_magnitude = blaze_numerics_fabsf64(a[((size_t)column * dimension) + column]);

    for (row = column + 1U; row < dimension; row++) {
      magnitude = blaze_numerics_fabsf64(a[((size_t)row * dimension) + column]);

      if (magnitude > pivot_magnitude) {
        pivot           = row;
        pivot_magnitude = magnitude;
      }
    }

    if (pivot_magnitude == 0) {
      return BMS_SINGULAR;
    }

    if (pivot != column) {
      *out_odd = *out_odd ? FALSE : TRUE;

      for (k = column; k < dimension; k++) {
        temporary                           = a[((size_t)column * dimension) + k];
        a[((size_t)column * dimension) + k] = a[((size_t)pivot * dimension) + k];
        a[((size_t)pivot * dimension) + k]  = temporary;
      }

      for (k = 0; k < right_columns; k++) {
        temporary                                   = right[((size_t)column * right_columns) + k];
        right[((size_t)column * right_columns) + k] = right[((size_t)pivot * right_columns) + k];
        right[((size_t)pivot * right_columns) + k]  = temporary;
      }
    }

    pivot_value = a[((size_t)column * dimension) + column];

    for (row = column + 1U; row < dimension; row++) {
      factor = a[((size_t)row * dimension) + column] / pivot_value;

      for (k = column + 1U; k < dimension; k++) {
        a[((size_t)row * dimension) + k] -= factor * a[((size_t)column * dimension) + k];

        if (!(a[((size_t)row * dimension) + k] >= -REAL64_MAX_VAL && a[((size_t)row * dimension) + k] <= REAL64_MAX_VAL)) {
          return BMS_NONFINITE;
        }
      }

      for (k = 0; k < right_columns; k++) {
        right[((size_t)row * right_columns) + k] -= factor * right[((size_t)column * right_columns) + k];

        if (!(right[((size_t)row * right_columns) + k] >= -REAL64_MAX_VAL && right[((size_t)row * right_columns) + k] <= REAL64_MAX_VAL)) {
          return BMS_NONFINITE;
        }
      }
    }
  }

  for (row = dimension; row > 0; row--) {
    for (k = 0; k < right_columns; k++) {
      temporary = right[((size_t)(row - 1U) * right_columns) + k];

      for (column = row; column < dimension; column++) {
        temporary -= a[((size_t)(row - 1U) * dimension) + column] * right[((size_t)column * right_columns) + k];
      }

      right[((size_t)(row - 1U) * right_columns) + k] = temporary / a[((size_t)(row - 1U) * dimension) + (row - 1U)];

      if (!(right[((size_t)(row - 1U) * right_columns) + k] >= -REAL64_MAX_VAL &&
            right[((size_t)(row - 1U) * right_columns) + k] <= REAL64_MAX_VAL)) {
        return BMS_NONFINITE;
      }
    }
  }

  return BMS_SUCCESS;
}

/*
Summary: perform one checked, transactional solve, using an identity RHS for inversion.
*/
static BMathStatus b_matrices_solve_ndf64(const BMatrixNdConstf64 *matrix, const BMatrixNdConstf64 *right, BMatrixNdf64 *out, real64 *workspace,
                                          size_t workspace_count) {
  BMathStatus status;
  size_t      matrix_span;
  size_t      right_span;
  size_t      out_span;
  size_t      required_count;
  size_t      square;
  real64     *right_work;
  uint32      dimension;
  uint32      right_columns;
  uint32      i;
  uint32      j;
  boolean     odd;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL && workspace != NULL, "Matrix solve descriptors/workspace must not be NULL");

  if (!blaze_matrixnd_layout_validate(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, sizeof(real64),
                                      &matrix_span) ||
      !blaze_matrixnd_layout_validate(out->elements, out->rows, out->columns, out->row_stride, out->capacity, sizeof(real64), &out_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  dimension     = matrix->rows;
  right_columns = right != NULL ? right->columns : dimension;

  if (matrix->columns != dimension || out->rows != dimension || out->columns != right_columns) {
    return BMS_SHAPE_MISMATCH;
  }

  right_span = 0;

  if (right != NULL) {
    if (!blaze_matrixnd_layout_validate(right->elements, right->rows, right->columns, right->row_stride, right->capacity, sizeof(real64),
                                        &right_span)) {
      return BMS_INVALID_ARGUMENT;
    }

    if (right->rows != dimension) {
      return BMS_SHAPE_MISMATCH;
    }
  }

  status = blaze_matrixndf64_workspace_count_get(dimension, right_columns, &required_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (workspace_count < required_count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (workspace_count > (size_t)-1 / sizeof(real64) || required_count * sizeof(real64) > (size_t)-1 - (size_t)workspace) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(workspace, required_count * sizeof(real64), matrix->elements, matrix_span) ||
      nexus_memory_ranges_overlap(workspace, required_count * sizeof(real64), out->elements, out_span) ||
      (right != NULL && nexus_memory_ranges_overlap(workspace, required_count * sizeof(real64), right->elements, right_span))) {
    return BMS_OVERLAP;
  }

  square     = (size_t)dimension * dimension;
  right_work = &workspace[square];

  for (i = 0; i < dimension; i++) {
    for (j = 0; j < dimension; j++) {
      workspace[((size_t)i * dimension) + j] = matrix->elements[((size_t)i * matrix->row_stride) + j];

      if (!(workspace[((size_t)i * dimension) + j] >= -REAL64_MAX_VAL && workspace[((size_t)i * dimension) + j] <= REAL64_MAX_VAL)) {
        return BMS_NONFINITE;
      }
    }

    for (j = 0; j < right_columns; j++) {
      if (right != NULL) {
        right_work[((size_t)i * right_columns) + j] = right->elements[((size_t)i * right->row_stride) + j];
      } else {
        right_work[((size_t)i * right_columns) + j] = i == j ? 1.0F : 0.0F;
      }

      if (!(right_work[((size_t)i * right_columns) + j] >= -REAL64_MAX_VAL && right_work[((size_t)i * right_columns) + j] <= REAL64_MAX_VAL)) {
        return BMS_NONFINITE;
      }
    }
  }

  status = b_matrices_reduce_ndf64(workspace, right_work, dimension, right_columns, &odd);

  if (status != BMS_SUCCESS) {
    return status;
  }

  for (i = 0; i < dimension; i++) {
    for (j = 0; j < right_columns; j++) {
      out->elements[((size_t)i * out->row_stride) + j] = right_work[((size_t)i * right_columns) + j];
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_matrixndf64_solve(const BMatrixNdConstf64 *matrix, const BMatrixNdConstf64 *right, BMatrixNdf64 *out, real64 *workspace,
                                    size_t workspace_count) {
  NEXUS_PROGRAM_PRECONDITION(right != NULL, "Matrix solve RHS must not be NULL");

  return b_matrices_solve_ndf64(matrix, right, out, workspace, workspace_count);
}

BMathStatus blaze_matrixndf64_invert(const BMatrixNdConstf64 *matrix, BMatrixNdf64 *out, real64 *workspace, size_t workspace_count) {
  return b_matrices_solve_ndf64(matrix, NULL, out, workspace, workspace_count);
}

BMathStatus blaze_matrixndf64_determinant_get(const BMatrixNdConstf64 *matrix, real64 *out, real64 *workspace, size_t workspace_count) {
  BMathStatus status;
  size_t      matrix_span;
  size_t      required_count;
  uint32      dimension;
  uint32      i;
  uint32      j;
  boolean     odd;
  real64      mantissa;
  real64      fraction;
  real64      value;
  int32       pivot_exponent;
  int32       normalization_exponent;
  int64       exponent_sum;

  NEXUS_PROGRAM_PRECONDITION(matrix != NULL && out != NULL && workspace != NULL, "Determinant descriptors/output/workspace must not be NULL");

  if (!blaze_matrixnd_layout_validate(matrix->elements, matrix->rows, matrix->columns, matrix->row_stride, matrix->capacity, sizeof(real64),
                                      &matrix_span)) {
    return BMS_INVALID_ARGUMENT;
  }

  dimension = matrix->rows;

  if (matrix->columns != dimension) {
    return BMS_SHAPE_MISMATCH;
  }

  status = blaze_matrixndf64_workspace_count_get(dimension, 0U, &required_count);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (workspace_count < required_count) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  if (workspace_count > (size_t)-1 / sizeof(real64) || required_count * sizeof(real64) > (size_t)-1 - (size_t)workspace) {
    return BMS_INVALID_ARGUMENT;
  }

  if (nexus_memory_ranges_overlap(workspace, required_count * sizeof(real64), matrix->elements, matrix_span) ||
      nexus_memory_ranges_overlap(workspace, required_count * sizeof(real64), out, sizeof(real64))) {
    return BMS_OVERLAP;
  }

  for (i = 0; i < dimension; i++) {
    for (j = 0; j < dimension; j++) {
      value = matrix->elements[((size_t)i * matrix->row_stride) + j];

      if (!(value >= -REAL64_MAX_VAL && value <= REAL64_MAX_VAL)) {
        return BMS_NONFINITE;
      }

      workspace[((size_t)i * dimension) + j] = value;
    }
  }

  status = b_matrices_reduce_ndf64(workspace, NULL, dimension, 0U, &odd);

  if (status == BMS_SINGULAR) {
    *out = 0;

    return BMS_SUCCESS;
  }

  if (status != BMS_SUCCESS) {
    return status;
  }

  mantissa     = odd ? -1 : 1;
  exponent_sum = 0;

  for (i = 0; i < dimension; i++) {
    fraction = blaze_numerics_frexpf64(workspace[((size_t)i * dimension) + i], &pivot_exponent);
    mantissa = blaze_numerics_frexpf64(mantissa * fraction, &normalization_exponent);
    exponent_sum += (int64)pivot_exponent + (int64)normalization_exponent;
  }

  if (exponent_sum > INT32_MAX_VAL) {
    return BMS_NONFINITE;
  }

  value = exponent_sum < INT32_MIN_VAL ? mantissa * 0 : blaze_numerics_ldexpf64(mantissa, (int32)exponent_sum);

  if (!(value >= -REAL64_MAX_VAL && value <= REAL64_MAX_VAL)) {
    return BMS_NONFINITE;
  }

  *out = value;

  return BMS_SUCCESS;
}
