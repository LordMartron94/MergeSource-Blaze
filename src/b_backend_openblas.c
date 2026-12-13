/*
Summary: the OpenBLAS backend, built only when BLAZE_BACKEND is openblas.
Description: each function does one operation through CBLAS or LAPACKE and
  returns FALSE when it cannot, so that the caller runs Blaze's own code. The
  callers have validated every argument. Nothing here allocates.
See: THIRD_PARTY_NOTICES.md for the licences of what this links.
*/
/* Before Nexus, whose poisoned malloc and free lapacke.h names in macros this file never uses. */
#include <cblas.h>
#include <lapacke.h>

#include <nexus.h>

#include "../blaze.h"
#include "./b_internal.h"

/* Above this dimension the workspace of the eigen and singular value routines passes LAPACK's integers. */
#define B_BACKEND_OPENBLAS_EIGEN_LIMIT    32000U
#define B_BACKEND_OPENBLAS_SINGULAR_LIMIT 20000U

/* A product no dimension of which passes this is quicker in Blaze's own loops than through a call. */
#define B_BACKEND_OPENBLAS_PRODUCT_SMALL 5U

/* Tile of the in-place transposition around the LU factorisation. */
#define B_BACKEND_OPENBLAS_TILE 32U

/* The interfaces take 32-bit counts. */
static boolean b_backend_openblas_is_addressable(size_t value) {
  return (boolean)(value <= (size_t)INT32_MAX_VAL);
}

boolean b_backend_openblas_multiplyf32(const real32 *left, size_t left_stride, const real32 *right, size_t right_stride, real32 *out,
                                       size_t out_stride, uint32 rows, uint32 inner, uint32 columns) {
  if (rows <= B_BACKEND_OPENBLAS_PRODUCT_SMALL && inner <= B_BACKEND_OPENBLAS_PRODUCT_SMALL && columns <= B_BACKEND_OPENBLAS_PRODUCT_SMALL) {
    return FALSE;
  }

  if (!b_backend_openblas_is_addressable(left_stride) || !b_backend_openblas_is_addressable(right_stride) ||
      !b_backend_openblas_is_addressable(out_stride) || !b_backend_openblas_is_addressable(rows) || !b_backend_openblas_is_addressable(inner) ||
      !b_backend_openblas_is_addressable(columns)) {
    return FALSE;
  }

  cblas_sgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, (int)rows, (int)columns, (int)inner, 1.0F, left, (int)left_stride, right, (int)right_stride,
              0.0F, out, (int)out_stride);
  return TRUE;
}

boolean b_backend_openblas_multiplyf64(const real64 *left, size_t left_stride, const real64 *right, size_t right_stride, real64 *out,
                                       size_t out_stride, uint32 rows, uint32 inner, uint32 columns) {
  if (rows <= B_BACKEND_OPENBLAS_PRODUCT_SMALL && inner <= B_BACKEND_OPENBLAS_PRODUCT_SMALL && columns <= B_BACKEND_OPENBLAS_PRODUCT_SMALL) {
    return FALSE;
  }

  if (!b_backend_openblas_is_addressable(left_stride) || !b_backend_openblas_is_addressable(right_stride) ||
      !b_backend_openblas_is_addressable(out_stride) || !b_backend_openblas_is_addressable(rows) || !b_backend_openblas_is_addressable(inner) ||
      !b_backend_openblas_is_addressable(columns)) {
    return FALSE;
  }

  cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, (int)rows, (int)columns, (int)inner, 1.0, left, (int)left_stride, right, (int)right_stride,
              0.0, out, (int)out_stride);
  return TRUE;
}

boolean b_backend_openblas_triangular_solvef32(const real32 *factor, size_t factor_stride, uint32 dimension, boolean lower, boolean transpose,
                                               boolean unit_diagonal, real32 *right, size_t right_stride, uint32 columns) {
  CBLAS_UPLO      triangle  = CblasUpper;
  CBLAS_TRANSPOSE operation = CblasNoTrans;
  CBLAS_DIAG      diagonal  = CblasNonUnit;

  if (!b_backend_openblas_is_addressable(factor_stride) || !b_backend_openblas_is_addressable(right_stride) ||
      !b_backend_openblas_is_addressable(dimension) || !b_backend_openblas_is_addressable(columns)) {
    return FALSE;
  }

  if (lower) {
    triangle = CblasLower;
  }

  if (transpose) {
    operation = CblasTrans;
  }

  if (unit_diagonal) {
    diagonal = CblasUnit;
  }

  cblas_strsm(CblasRowMajor, CblasLeft, triangle, operation, diagonal, (int)dimension, (int)columns, 1.0F, factor, (int)factor_stride, right,
              (int)right_stride);
  return TRUE;
}

boolean b_backend_openblas_triangular_solvef64(const real64 *factor, size_t factor_stride, uint32 dimension, boolean lower, boolean transpose,
                                               boolean unit_diagonal, real64 *right, size_t right_stride, uint32 columns) {
  CBLAS_UPLO      triangle  = CblasUpper;
  CBLAS_TRANSPOSE operation = CblasNoTrans;
  CBLAS_DIAG      diagonal  = CblasNonUnit;

  if (!b_backend_openblas_is_addressable(factor_stride) || !b_backend_openblas_is_addressable(right_stride) ||
      !b_backend_openblas_is_addressable(dimension) || !b_backend_openblas_is_addressable(columns)) {
    return FALSE;
  }

  if (lower) {
    triangle = CblasLower;
  }

  if (transpose) {
    operation = CblasTrans;
  }

  if (unit_diagonal) {
    diagonal = CblasUnit;
  }

  cblas_dtrsm(CblasRowMajor, CblasLeft, triangle, operation, diagonal, (int)dimension, (int)columns, 1.0, factor, (int)factor_stride, right,
              (int)right_stride);
  return TRUE;
}

/* Read column by column, the row-major lower triangle is LAPACK's upper one, so the factor lands where Blaze wants it. */
boolean b_backend_openblas_cholesky_factorf32(real32 *matrix, size_t stride, uint32 dimension, BMathStatus *out_status) {
  /* NOLINTNEXTLINE(misc-include-cleaner): which LAPACKE header declares this varies by version. */
  lapack_int info;

  if (!b_backend_openblas_is_addressable(stride) || !b_backend_openblas_is_addressable(dimension)) {
    return FALSE;
  }

  info = LAPACKE_spotrf_work(LAPACK_COL_MAJOR, 'U', (lapack_int)dimension, matrix, (lapack_int)stride);
  NEXUS_PROGRAM_ASSERT_ALWAYS(info >= 0, "%s", "LAPACK refused the Cholesky arguments");
  *out_status = info == 0 ? BMS_SUCCESS : BMS_NOT_POSITIVE_DEFINITE;
  return TRUE;
}

boolean b_backend_openblas_cholesky_factorf64(real64 *matrix, size_t stride, uint32 dimension, BMathStatus *out_status) {
  lapack_int info;

  if (!b_backend_openblas_is_addressable(stride) || !b_backend_openblas_is_addressable(dimension)) {
    return FALSE;
  }

  info = LAPACKE_dpotrf_work(LAPACK_COL_MAJOR, 'U', (lapack_int)dimension, matrix, (lapack_int)stride);
  NEXUS_PROGRAM_ASSERT_ALWAYS(info >= 0, "%s", "LAPACK refused the Cholesky arguments");
  *out_status = info == 0 ? BMS_SUCCESS : BMS_NOT_POSITIVE_DEFINITE;
  return TRUE;
}

/* A square matrix becomes its own column-major form and back, tile by tile. */
static void b_backend_openblas_transposef32(real32 *matrix, size_t stride, uint32 dimension) {
  uint32 block;
  uint32 other;
  uint32 row;
  uint32 column;

  for (block = 0; block < dimension; block += B_BACKEND_OPENBLAS_TILE) {
    for (other = block; other < dimension; other += B_BACKEND_OPENBLAS_TILE) {
      for (row = block; row < dimension && row < block + B_BACKEND_OPENBLAS_TILE; row++) {
        for (column = other > row ? other : row + 1U; column < dimension && column < other + B_BACKEND_OPENBLAS_TILE; column++) {
          real32 kept = matrix[((size_t)row * stride) + column];

          matrix[((size_t)row * stride) + column] = matrix[((size_t)column * stride) + row];
          matrix[((size_t)column * stride) + row] = kept;
        }
      }
    }
  }
}

static void b_backend_openblas_transposef64(real64 *matrix, size_t stride, uint32 dimension) {
  uint32 block;
  uint32 other;
  uint32 row;
  uint32 column;

  for (block = 0; block < dimension; block += B_BACKEND_OPENBLAS_TILE) {
    for (other = block; other < dimension; other += B_BACKEND_OPENBLAS_TILE) {
      for (row = block; row < dimension && row < block + B_BACKEND_OPENBLAS_TILE; row++) {
        for (column = other > row ? other : row + 1U; column < dimension && column < other + B_BACKEND_OPENBLAS_TILE; column++) {
          real64 kept = matrix[((size_t)row * stride) + column];

          matrix[((size_t)row * stride) + column] = matrix[((size_t)column * stride) + row];
          matrix[((size_t)column * stride) + row] = kept;
        }
      }
    }
  }
}

boolean b_backend_openblas_lu_factorf32(real32 *matrix, size_t stride, uint32 dimension, uint32 *pivots, BMathStatus *out_status) {
  lapack_int *order = (lapack_int *)pivots;
  lapack_int  info;
  uint32      index;

  /* The pivots are written in place, which needs LAPACK's integers to be as wide as Blaze's. */
  if (sizeof(lapack_int) != sizeof(uint32) || !b_backend_openblas_is_addressable(stride) || !b_backend_openblas_is_addressable(dimension)) {
    return FALSE;
  }

  b_backend_openblas_transposef32(matrix, stride, dimension);
  info = LAPACKE_sgetrf_work(LAPACK_COL_MAJOR, (lapack_int)dimension, (lapack_int)dimension, matrix, (lapack_int)stride, order);
  b_backend_openblas_transposef32(matrix, stride, dimension);
  NEXUS_PROGRAM_ASSERT_ALWAYS(info >= 0, "%s", "LAPACK refused the LU arguments");

  for (index = 0; index < dimension; index++) {
    pivots[index] = (uint32)(order[index] - 1);
  }

  *out_status = info == 0 ? BMS_SUCCESS : BMS_SINGULAR;
  return TRUE;
}

boolean b_backend_openblas_lu_factorf64(real64 *matrix, size_t stride, uint32 dimension, uint32 *pivots, BMathStatus *out_status) {
  lapack_int *order = (lapack_int *)pivots;
  lapack_int  info;
  uint32      index;

  /* The pivots are written in place, which needs LAPACK's integers to be as wide as Blaze's. */
  if (sizeof(lapack_int) != sizeof(uint32) || !b_backend_openblas_is_addressable(stride) || !b_backend_openblas_is_addressable(dimension)) {
    return FALSE;
  }

  b_backend_openblas_transposef64(matrix, stride, dimension);
  info = LAPACKE_dgetrf_work(LAPACK_COL_MAJOR, (lapack_int)dimension, (lapack_int)dimension, matrix, (lapack_int)stride, order);
  b_backend_openblas_transposef64(matrix, stride, dimension);
  NEXUS_PROGRAM_ASSERT_ALWAYS(info >= 0, "%s", "LAPACK refused the LU arguments");

  for (index = 0; index < dimension; index++) {
    pivots[index] = (uint32)(order[index] - 1);
  }

  *out_status = info == 0 ? BMS_SUCCESS : BMS_SINGULAR;
  return TRUE;
}

/* The workspace of syevd with vectors, then its integers, one per element. */
boolean b_backend_openblas_eigen_workspace_count_get(uint32 dimension, size_t *out_count) {
  size_t order = dimension;

  if (sizeof(lapack_int) != sizeof(uint32) || dimension > B_BACKEND_OPENBLAS_EIGEN_LIMIT) {
    return FALSE;
  }

  *out_count = 1U + (6U * order) + (2U * order * order) + 3U + (5U * order);
  return TRUE;
}

/* The matrix is symmetric, so its column-major reading is itself; the eigenvectors come back as its rows. */
boolean b_backend_openblas_eigen_symmetricf32(real32 *matrix, uint32 dimension, real32 *values, real32 *workspace, BMathStatus *out_status) {
  size_t     order = dimension;
  size_t     reals;
  lapack_int info;

  if (sizeof(lapack_int) != sizeof(uint32) || dimension > B_BACKEND_OPENBLAS_EIGEN_LIMIT) {
    return FALSE;
  }

  reals = 1U + (6U * order) + (2U * order * order);
  info  = LAPACKE_ssyevd_work(LAPACK_COL_MAJOR, 'V', 'U', (lapack_int)dimension, matrix, (lapack_int)dimension, values, workspace, (lapack_int)reals,
                              (lapack_int *)(workspace + reals), (lapack_int)(3U + (5U * order)));
  NEXUS_PROGRAM_ASSERT_ALWAYS(info >= 0, "%s", "LAPACK refused the eigen arguments");
  *out_status = info == 0 ? BMS_SUCCESS : BMS_LIMIT;
  return TRUE;
}

boolean b_backend_openblas_eigen_symmetricf64(real64 *matrix, uint32 dimension, real64 *values, real64 *workspace, BMathStatus *out_status) {
  size_t     order = dimension;
  size_t     reals;
  lapack_int info;

  if (sizeof(lapack_int) != sizeof(uint32) || dimension > B_BACKEND_OPENBLAS_EIGEN_LIMIT) {
    return FALSE;
  }

  reals = 1U + (6U * order) + (2U * order * order);
  info  = LAPACKE_dsyevd_work(LAPACK_COL_MAJOR, 'V', 'U', (lapack_int)dimension, matrix, (lapack_int)dimension, values, workspace, (lapack_int)reals,
                              (lapack_int *)(workspace + reals), (lapack_int)(3U + (5U * order)));
  NEXUS_PROGRAM_ASSERT_ALWAYS(info >= 0, "%s", "LAPACK refused the eigen arguments");
  *out_status = info == 0 ? BMS_SUCCESS : BMS_LIMIT;
  return TRUE;
}

/*
gesdd reads the row-major input as its transpose: its left vectors are then Blaze's V^T, row by row, and its
V^T is Blaze's U, row by row. The workspace holds what LAPACK asks for, then 8 * min(rows, columns) integers.
*/
boolean b_backend_openblas_svd_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count) {
  lapack_int small = (lapack_int)(rows < columns ? rows : columns);
  size_t     wide  = rows < columns ? columns : rows;
  size_t     thin  = (size_t)small;
  size_t     least;
  double     asked_double  = 0;
  float      asked_single  = 0;
  double     unused_double = 0;
  float      unused_single = 0;
  lapack_int integers      = 0;

  if (sizeof(lapack_int) != sizeof(uint32) || thin > B_BACKEND_OPENBLAS_SINGULAR_LIMIT || wide > (size_t)INT32_MAX_VAL / 64U) {
    return FALSE;
  }

  if (LAPACKE_dgesdd_work(LAPACK_COL_MAJOR, 'S', (lapack_int)columns, (lapack_int)rows, &unused_double, (lapack_int)columns, &unused_double,
                          &unused_double, (lapack_int)columns, &unused_double, small, &asked_double, -1, &integers) != 0 ||
      LAPACKE_sgesdd_work(LAPACK_COL_MAJOR, 'S', (lapack_int)columns, (lapack_int)rows, &unused_single, (lapack_int)columns, &unused_single,
                          &unused_single, (lapack_int)columns, &unused_single, small, &asked_single, -1, &integers) != 0) {
    return FALSE;
  }

  /* Never less than the documented minimum; a single-precision answer can round a large count down. */
  least = (4U * thin * thin) + (7U * thin) + wide;
  if (asked_double > (double)least) {
    least = (size_t)asked_double;
  }
  if ((double)asked_single * 1.000001 > (double)least) {
    least = (size_t)((double)asked_single * 1.000001) + 1U;
  }
  if (least > (size_t)INT32_MAX_VAL) {
    return FALSE;
  }

  *out_count = least + (8U * thin);
  return TRUE;
}

boolean b_backend_openblas_svdf32(real32 *matrix, uint32 rows, uint32 columns, real32 *values, real32 *left, real32 *right, real32 *workspace,
                                  size_t workspace_count, BMathStatus *out_status) {
  uint32     thin = rows < columns ? rows : columns;
  size_t     reals;
  lapack_int info;

  NEXUS_PROGRAM_PRECONDITION(workspace_count > 8U * (size_t)thin, "%s", "SVD backend workspace is too small");
  reals = workspace_count - (8U * (size_t)thin);
  info  = LAPACKE_sgesdd_work(LAPACK_COL_MAJOR, 'S', (lapack_int)columns, (lapack_int)rows, matrix, (lapack_int)columns, values, right,
                              (lapack_int)columns, left, (lapack_int)thin, workspace, (lapack_int)reals, (lapack_int *)(workspace + reals));
  NEXUS_PROGRAM_ASSERT_ALWAYS(info >= 0, "%s", "LAPACK refused the SVD arguments");
  *out_status = info == 0 ? BMS_SUCCESS : BMS_LIMIT;
  return TRUE;
}

boolean b_backend_openblas_svdf64(real64 *matrix, uint32 rows, uint32 columns, real64 *values, real64 *left, real64 *right, real64 *workspace,
                                  size_t workspace_count, BMathStatus *out_status) {
  uint32     thin = rows < columns ? rows : columns;
  size_t     reals;
  lapack_int info;

  NEXUS_PROGRAM_PRECONDITION(workspace_count > 8U * (size_t)thin, "%s", "SVD backend workspace is too small");
  reals = workspace_count - (8U * (size_t)thin);
  info  = LAPACKE_dgesdd_work(LAPACK_COL_MAJOR, 'S', (lapack_int)columns, (lapack_int)rows, matrix, (lapack_int)columns, values, right,
                              (lapack_int)columns, left, (lapack_int)thin, workspace, (lapack_int)reals, (lapack_int *)(workspace + reals));
  NEXUS_PROGRAM_ASSERT_ALWAYS(info >= 0, "%s", "LAPACK refused the SVD arguments");
  *out_status = info == 0 ? BMS_SUCCESS : BMS_LIMIT;
  return TRUE;
}
