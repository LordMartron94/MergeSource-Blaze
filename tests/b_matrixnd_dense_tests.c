/*
Products, factorisations and the fast spectral routines at sizes where the block code and the OpenBLAS backend
run, checked by their residuals and against the Jacobi routines. Built in both precisions.
*/
#include <nexus.h>

#include "../blaze.h"

#define B_TEST_SIDE   130U
#define B_TEST_CELLS  (B_TEST_SIDE * B_TEST_SIDE)
#define B_TEST_SHAPES 14U

static f_real b_test_first[B_TEST_CELLS];
static f_real b_test_second[B_TEST_CELLS];
static f_real b_test_product[B_TEST_CELLS];
static f_real b_test_other[B_TEST_CELLS];
static f_real b_test_left[B_TEST_CELLS];
static f_real b_test_right[B_TEST_CELLS];
static f_real b_test_values[B_TEST_SIDE];
static f_real b_test_reference[B_TEST_SIDE];
static uint64 b_test_state = 0x9E3779B97F4A7C15ULL;

/* A value in [-1, 1). */
static f_real b_test_random(void) {
  b_test_state = (b_test_state * 6364136223846793005ULL) + 1442695040888963407ULL;
  return (f_real)(((real64)(b_test_state >> 11) / 4503599627370496.0) - 1.0);
}

/* Fills rows by columns; rank below the smaller side repeats the first rows. */
static void b_test_fill(f_real *elements, uint32 rows, uint32 columns, uint32 distinct, f_real scale) {
  uint32 row;
  uint32 column;

  for (row = 0; row < rows; row++) {
    for (column = 0; column < columns; column++) {
      elements[((size_t)row * columns) + column] =
          row < distinct ? b_test_random() * scale : elements[((size_t)(row % (distinct > 0 ? distinct : 1U)) * columns) + column];
    }
  }

  if (distinct == 0) {
    nexus_memory_bytes_clear(elements, (size_t)rows * columns * NEXUS_SIZEOF(f_real));
  }
}

/* The largest |a - b| over two runs, divided by the largest |a|. */
static real64 b_test_difference(const f_real *first, const f_real *second, size_t count) {
  real64 worst   = 0;
  real64 largest = 0;
  size_t index;

  for (index = 0; index < count; index++) {
    worst   = blaze_numerics_fmaxf64(worst, blaze_numerics_fabsf64((real64)first[index] - (real64)second[index]));
    largest = blaze_numerics_fmaxf64(largest, blaze_numerics_fabsf64((real64)first[index]));
  }

  return largest > 0 ? worst / largest : worst;
}

/* How far the inner products of 'count' vectors of 'length' are from the identity's. */
static real64 b_test_orthogonality(const f_real *vectors, uint32 count, uint32 length, size_t step, size_t stride) {
  real64 worst = 0;
  uint32 first;
  uint32 second;
  uint32 index;

  for (first = 0; first < count; first++) {
    for (second = first; second < count; second++) {
      real64 sum = 0;

      for (index = 0; index < length; index++) {
        sum += (real64)vectors[(first * stride) + (index * step)] * (real64)vectors[(second * stride) + (index * step)];
      }

      worst = blaze_numerics_fmaxf64(worst, blaze_numerics_fabsf64(sum - (first == second ? 1 : 0)));
    }
  }

  return worst;
}

static void b_test_multiply(uint32 rows, uint32 inner, uint32 columns, real64 limit) {
  BMatrixNdConstf first;
  BMatrixNdConstf second;
  BMatrixNdf      out;
  uint32          row;
  uint32          column;
  uint32          index;
  uint32          pass;

  b_test_fill(b_test_first, rows, inner, rows, 1);
  b_test_fill(b_test_second, inner, columns, inner, 1);
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_matrixndf_const_view_make(b_test_first, rows, inner, inner, (size_t)rows * inner, &first) == BMS_SUCCESS &&
                                  blaze_matrixndf_const_view_make(b_test_second, inner, columns, columns, (size_t)inner * columns, &second) ==
                                      BMS_SUCCESS &&
                                  blaze_matrixndf_view_make(b_test_product, rows, columns, columns, (size_t)rows * columns, &out) == BMS_SUCCESS,
                              "%s", "product views failed");

  for (row = 0; row < rows; row++) {
    for (column = 0; column < columns; column++) {
      real64 sum = 0;

      for (index = 0; index < inner; index++) {
        sum += (real64)b_test_first[(row * inner) + index] * (real64)b_test_second[(index * columns) + column];
      }

      b_test_other[(row * columns) + column] = (f_real)sum;
    }
  }

  for (pass = 0; pass < 2U; pass++) {
    BMathStatus status = pass == 0 ? blaze_matrixndf_multiply(&first, &second, &out) : blaze_matrixndf_multiply_fused(&first, &second, &out);

    NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && b_test_difference(b_test_other, b_test_product, (size_t)rows * columns) < limit, "%s",
                                "product differs from the plain sums");
  }
}

static void b_test_factorisations(uint32 size, real64 limit) {
  BMatrixNdf      factor;
  BMatrixNdf      right;
  BMatrixNdConstf constant;
  uint32          pivots[B_TEST_SIDE];
  uint32          row;
  uint32          column;
  uint32          index;

  /* LU: solve A x = b and compare b back. */
  b_test_fill(b_test_first, size, size, size, 1);
  for (row = 0; row < size; row++) {
    b_test_first[(row * size) + row] += 4;
  }
  b_test_fill(b_test_second, size, 3U, size, 1);
  nexus_memory_bytes_copy(b_test_first, b_test_product, (size_t)size * size * NEXUS_SIZEOF(f_real));
  nexus_memory_bytes_copy(b_test_second, b_test_other, (size_t)size * 3U * NEXUS_SIZEOF(f_real));
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_matrixndf_view_make(b_test_product, size, size, size, (size_t)size * size, &factor) == BMS_SUCCESS &&
                                  blaze_matrixndf_view_make(b_test_other, size, 3U, 3U, (size_t)size * 3U, &right) == BMS_SUCCESS &&
                                  blaze_matrixnd_lu_factor(&factor, pivots, B_TEST_SIDE) == BMS_SUCCESS,
                              "%s", "LU failed");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_matrixndf_const_view_make(b_test_product, size, size, size, (size_t)size * size, &constant) == BMS_SUCCESS, "%s",
                              "factor view failed");
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_matrixnd_lu_solve(&constant, pivots, B_TEST_SIDE, &right) == BMS_SUCCESS, "%s", "LU solve failed");

  for (row = 0; row < size; row++) {
    for (column = 0; column < 3U; column++) {
      real64 sum = 0;

      for (index = 0; index < size; index++) {
        sum += (real64)b_test_first[(row * size) + index] * (real64)b_test_other[(index * 3U) + column];
      }

      b_test_left[(row * 3U) + column] = (f_real)sum;
    }
  }
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_test_difference(b_test_left, b_test_second, (size_t)size * 3U) < limit, "%s", "LU residual too large");

  /* Cholesky of B B^T + n I: L L^T gives it back, and the upper triangle is cleared. */
  b_test_fill(b_test_left, size, size, size, 1);
  for (row = 0; row < size; row++) {
    for (column = 0; column < size; column++) {
      real64 sum = row == column ? (real64)size : 0;

      for (index = 0; index < size; index++) {
        sum += (real64)b_test_left[(row * size) + index] * (real64)b_test_left[(column * size) + index];
      }

      b_test_first[(row * size) + column] = (f_real)sum;
    }
  }
  for (row = 0; row < size; row++) {
    for (column = 0; column < row; column++) {
      b_test_first[(column * size) + row] = b_test_first[(row * size) + column];
    }
  }
  nexus_memory_bytes_copy(b_test_first, b_test_product, (size_t)size * size * NEXUS_SIZEOF(f_real));
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_matrixnd_cholesky_factor(&factor, 0) == BMS_SUCCESS, "%s", "Cholesky failed");

  for (row = 0; row < size; row++) {
    for (column = 0; column < size; column++) {
      real64 sum = 0;

      for (index = 0; index < size; index++) {
        sum += (real64)b_test_product[(row * size) + index] * (real64)b_test_product[(column * size) + index];
      }

      b_test_left[(row * size) + column] = (f_real)sum;
      NEXUS_PROGRAM_ASSERT_ALWAYS(column <= row || b_test_product[(row * size) + column] == 0, "%s", "Cholesky left the upper triangle");
    }
  }
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_test_difference(b_test_first, b_test_left, (size_t)size * size) < limit, "%s", "Cholesky residual too large");
}

static void b_test_eigen(uint32 size, uint32 distinct, f_real scale, real64 limit) {
  BMatrixNdConstf       input;
  BMatrixNdf            vectors;
  BMatrixSpectralResult result;
  f_real               *workspace;
  size_t                count = 0;
  uint32                row;
  uint32                column;
  uint32                index;

  b_test_fill(b_test_first, size, size, distinct, scale);
  for (row = 0; row < size; row++) {
    for (column = 0; column < row; column++) {
      b_test_first[(column * size) + row] = b_test_first[(row * size) + column];
    }
  }

  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_matrixndf_const_view_make(b_test_first, size, size, size, (size_t)size * size, &input) == BMS_SUCCESS &&
                                  blaze_matrixndf_view_make(b_test_right, size, size, size, (size_t)size * size, &vectors) == BMS_SUCCESS &&
                                  blaze_matrixnd_eigen_symmetric_tridiagonal_workspace_count_get(size, &count) == BMS_SUCCESS,
                              "%s", "eigen setup failed");
  workspace = (f_real *)nexus_memory_allocate(count * NEXUS_SIZEOF(f_real));
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_matrixnd_eigen_symmetric_tridiagonalf(&input, 0, b_test_values, size, &vectors, workspace, count) == BMS_SUCCESS,
                              "%s", "fast eigen failed");
  nexus_memory_deallocate(workspace);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_test_orthogonality(b_test_right, size, size, size, 1U) < limit, "%s", "eigenvectors are not orthonormal");

  /* A V = V diag(values), and the values ascend. */
  for (row = 0; row < size; row++) {
    for (column = 0; column < size; column++) {
      real64 sum = 0;

      for (index = 0; index < size; index++) {
        sum += (real64)b_test_first[(row * size) + index] * (real64)b_test_right[(index * size) + column];
      }

      b_test_product[(row * size) + column] = (f_real)sum;
      b_test_other[(row * size) + column]   = b_test_right[(row * size) + column] * b_test_values[column];
    }
    NEXUS_PROGRAM_ASSERT_ALWAYS(row == 0 || b_test_values[row - 1U] <= b_test_values[row], "%s", "eigenvalues do not ascend");
  }
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_test_difference(b_test_product, b_test_other, (size_t)size * size) < limit * 4, "%s", "eigen residual too large");

  workspace = (f_real *)nexus_memory_allocate(2U * (size_t)size * size * NEXUS_SIZEOF(f_real));
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_matrixnd_eigen_symmetricf(&input, 0, 16 * F_REAL_EPSILON, 60U, b_test_reference, size, &vectors, workspace,
                                                              2U * (size_t)size * size, &result) == BMS_SUCCESS,
                              "%s", "Jacobi eigen failed");
  nexus_memory_deallocate(workspace);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_test_difference(b_test_reference, b_test_values, size) < limit, "%s", "fast and Jacobi eigenvalues differ");
}

static void b_test_svd(uint32 rows, uint32 columns, uint32 distinct, f_real scale, real64 limit) {
  uint32                thin = rows < columns ? rows : columns;
  BMatrixNdConstf       input;
  BMatrixNdf            left;
  BMatrixNdf            right;
  BMatrixNdf            inverse;
  BMatrixSpectralResult result;
  f_real               *workspace;
  size_t                count = 0;
  uint32                row;
  uint32                column;
  uint32                index;

  b_test_fill(b_test_first, rows, columns, distinct, scale);
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_matrixndf_const_view_make(b_test_first, rows, columns, columns, (size_t)rows * columns, &input) == BMS_SUCCESS &&
                                  blaze_matrixndf_view_make(b_test_left, rows, thin, thin, (size_t)rows * thin, &left) == BMS_SUCCESS &&
                                  blaze_matrixndf_view_make(b_test_right, thin, columns, columns, (size_t)thin * columns, &right) == BMS_SUCCESS &&
                                  blaze_matrixnd_svd_bidiagonal_workspace_count_get(rows, columns, &count) == BMS_SUCCESS,
                              "%s", "SVD setup failed");
  workspace = (f_real *)nexus_memory_allocate(count * NEXUS_SIZEOF(f_real));
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_matrixnd_svd_bidiagonalf(&input, &left, b_test_values, thin, &right, workspace, count) == BMS_SUCCESS, "%s",
                              "fast SVD failed");
  nexus_memory_deallocate(workspace);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_test_orthogonality(b_test_left, thin, rows, thin, 1U) < limit, "%s", "left vectors are not orthonormal");
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_test_orthogonality(b_test_right, thin, columns, 1U, columns) < limit, "%s", "right vectors are not orthonormal");

  for (row = 0; row < rows; row++) {
    for (column = 0; column < columns; column++) {
      real64 sum = 0;

      for (index = 0; index < thin; index++) {
        sum += (real64)b_test_left[(row * thin) + index] * (real64)b_test_values[index] * (real64)b_test_right[(index * columns) + column];
      }

      b_test_product[(row * columns) + column] = (f_real)sum;
    }
  }
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_test_difference(b_test_first, b_test_product, (size_t)rows * columns) < limit, "%s", "SVD residual too large");
  for (index = 0; index < thin; index++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(b_test_values[index] >= 0 && (index == 0 || b_test_values[index - 1U] >= b_test_values[index]), "%s",
                                "singular values do not descend");
  }

  workspace = (f_real *)nexus_memory_allocate((((size_t)rows * columns) + ((size_t)thin * thin) + thin) * NEXUS_SIZEOF(f_real));
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_matrixnd_svdf(&input, 16 * F_REAL_EPSILON, 60U, &left, b_test_reference, thin, &right, workspace,
                                                  ((size_t)rows * columns) + ((size_t)thin * thin) + thin, &result) == BMS_SUCCESS,
                              "%s", "Jacobi SVD failed");
  nexus_memory_deallocate(workspace);
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_test_difference(b_test_reference, b_test_values, thin) < limit, "%s", "fast and Jacobi singular values differ");

  /* A pseudoinverse satisfies A A+ A = A; the cutoff drops the repeated rows' null directions. */
  /* NOLINTNEXTLINE(readability-suspicious-call-argument): the inverse has the transposed shape. */
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_matrixndf_view_make(b_test_second, columns, rows, rows, (size_t)rows * columns, &inverse) == BMS_SUCCESS &&
                                  blaze_matrixnd_pseudoinverse_bidiagonal_workspace_count_get(rows, columns, &count) == BMS_SUCCESS,
                              "%s", "pseudoinverse setup failed");
  workspace = (f_real *)nexus_memory_allocate(count * NEXUS_SIZEOF(f_real));
  NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_matrixnd_pseudoinverse_bidiagonalf(&input, 256 * F_REAL_EPSILON, &inverse, workspace, count) == BMS_SUCCESS, "%s",
                              "fast pseudoinverse failed");
  nexus_memory_deallocate(workspace);

  for (row = 0; row < rows; row++) {
    for (column = 0; column < rows; column++) {
      real64 sum = 0;

      for (index = 0; index < columns; index++) {
        sum += (real64)b_test_first[(row * columns) + index] * (real64)b_test_second[(index * rows) + column];
      }

      b_test_other[(row * rows) + column] = (f_real)sum;
    }
  }
  for (row = 0; row < rows; row++) {
    for (column = 0; column < columns; column++) {
      real64 sum = 0;

      for (index = 0; index < rows; index++) {
        sum += (real64)b_test_other[(row * rows) + index] * (real64)b_test_first[(index * columns) + column];
      }

      b_test_product[(row * columns) + column] = (f_real)sum;
    }
  }
  NEXUS_PROGRAM_ASSERT_ALWAYS(b_test_difference(b_test_first, b_test_product, (size_t)rows * columns) < limit * 8, "%s",
                              "pseudoinverse residual too large");
}

int main(void) {
  static const uint32 shapes[B_TEST_SHAPES][3] = {{1, 1, 1},     {2, 2, 2},       {3, 2, 2},    {2, 3, 2},       {1, 9, 1},
                                                  {9, 1, 1},     {17, 17, 17},    {40, 40, 40}, {100, 100, 100}, {130, 40, 40},
                                                  {40, 130, 40}, {130, 100, 100}, {64, 64, 7},  {50, 20, 0}};
  real64              limit                    = 64 * (real64)F_REAL_EPSILON * B_TEST_SIDE;
  uint32              shape;

  b_test_multiply(1U, 1U, 1U, limit);
  b_test_multiply(5U, 33U, 7U, limit);
  b_test_multiply(100U, 64U, 130U, limit);
  b_test_factorisations(8U, limit);
  b_test_factorisations(33U, limit);
  b_test_factorisations(130U, limit);

  b_test_eigen(1U, 1U, 1, limit);
  b_test_eigen(2U, 2U, 1, limit);
  b_test_eigen(3U, 3U, 1, limit);
  b_test_eigen(40U, 40U, 1, limit);
  b_test_eigen(40U, 0U, 1, limit);
  b_test_eigen(40U, 5U, 1, limit);
  b_test_eigen(100U, 100U, (f_real)1.0e12, limit);
  b_test_eigen(100U, 100U, (f_real)1.0e-12, limit);

  for (shape = 0; shape < B_TEST_SHAPES; shape++) {
    b_test_svd(shapes[shape][0], shapes[shape][1], shapes[shape][2], 1, limit);
  }
  b_test_svd(70U, 30U, 30U, (f_real)1.0e18, limit);
  b_test_svd(30U, 70U, 30U, (f_real)1.0e-18, limit);

  return 0;
}
