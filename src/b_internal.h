#pragma once

#include <nexus.h>

/*
The AVX2 paths of the array kernels. Each returns FALSE, having done nothing, when this processor
cannot run it; the caller then runs the portable code, which gives the same bits for unfused work.
*/

extern boolean b_kernel_platform_dotf32(const real32 *left, const real32 *right, size_t count, real32 *out);
extern boolean b_kernel_platform_dot_fusedf32(const real32 *left, const real32 *right, size_t count, real32 *out);
extern boolean b_kernel_platform_squared_distancef32(const real32 *left, const real32 *right, size_t count, real32 *out);
extern boolean b_kernel_platform_squared_distance_fusedf32(const real32 *left, const real32 *right, size_t count, real32 *out);
extern boolean b_kernel_platform_sumf32(const real32 *values, size_t count, real32 *out);
extern boolean b_kernel_platform_add_scaledf32(real32 scale, const real32 *values, real32 *accumulator, size_t count);
extern boolean b_kernel_platform_add_scaled_fusedf32(real32 scale, const real32 *values, real32 *accumulator, size_t count);

/* Summary: rows row_begin up to row_end of a matrix product; TRUE once they are written. */
extern boolean b_kernel_platform_matrix_rowsf32(const real32 *left, size_t left_stride, const real32 *right, size_t right_stride, real32 *out,
                                                size_t out_stride, uint32 row_begin, uint32 row_end, uint32 inner, uint32 columns);
extern boolean b_kernel_platform_matrix_rows_fusedf32(const real32 *left, size_t left_stride, const real32 *right, size_t right_stride, real32 *out,
                                                      size_t out_stride, uint32 row_begin, uint32 row_end, uint32 inner, uint32 columns);

extern boolean b_kernel_platform_dotf64(const real64 *left, const real64 *right, size_t count, real64 *out);
extern boolean b_kernel_platform_dot_fusedf64(const real64 *left, const real64 *right, size_t count, real64 *out);
extern boolean b_kernel_platform_squared_distancef64(const real64 *left, const real64 *right, size_t count, real64 *out);
extern boolean b_kernel_platform_squared_distance_fusedf64(const real64 *left, const real64 *right, size_t count, real64 *out);
extern boolean b_kernel_platform_sumf64(const real64 *values, size_t count, real64 *out);
extern boolean b_kernel_platform_add_scaledf64(real64 scale, const real64 *values, real64 *accumulator, size_t count);
extern boolean b_kernel_platform_add_scaled_fusedf64(real64 scale, const real64 *values, real64 *accumulator, size_t count);

/* Summary: rows row_begin up to row_end of a matrix product; TRUE once they are written. */
extern boolean b_kernel_platform_matrix_rowsf64(const real64 *left, size_t left_stride, const real64 *right, size_t right_stride, real64 *out,
                                                size_t out_stride, uint32 row_begin, uint32 row_end, uint32 inner, uint32 columns);
extern boolean b_kernel_platform_matrix_rows_fusedf64(const real64 *left, size_t left_stride, const real64 *right, size_t right_stride, real64 *out,
                                                      size_t out_stride, uint32 row_begin, uint32 row_end, uint32 inner, uint32 columns);

/*
Summary: turn two vectors through a plane rotation.
Params: squares  NULL, or two values that receive the sums of squares of the results
Returns: FALSE, having done nothing, when this processor cannot run it.
*/
extern boolean b_kernel_platform_rotatef32(real32 *first, real32 *second, size_t count, real32 cosine, real32 sine, real32 *squares);
extern boolean b_kernel_platform_rotatef64(real64 *first, real64 *second, size_t count, real64 cosine, real64 sine, real64 *squares);

/* Summary: add the square of each value to its accumulator; FALSE, having done nothing, without AVX2 and FMA. */
extern boolean b_kernel_platform_add_squaresf32(const real32 *values, real32 *accumulator, size_t count);
extern boolean b_kernel_platform_add_squaresf64(const real64 *values, real64 *accumulator, size_t count);

/*
Summary: two passes over a run of neighbouring columns, a row at a time.
Description: column_dots adds vector[row] * block[row][column] to sums[column];
  column_update adds vector[row] * scales[column] to block[row][column] and the
  square of the result to squares[column]. Both fuse.
Returns: FALSE, having done nothing, when this processor cannot run them.
*/
extern boolean b_kernel_platform_column_dotsf32(const real32 *vector, size_t vector_stride, const real32 *block, size_t block_stride, size_t rows,
                                                size_t width, real32 *sums);
extern boolean b_kernel_platform_column_updatef32(const real32 *vector, size_t vector_stride, const real32 *scales, real32 *block,
                                                  size_t block_stride, size_t rows, size_t width, real32 *squares);
extern boolean b_kernel_platform_column_dotsf64(const real64 *vector, size_t vector_stride, const real64 *block, size_t block_stride, size_t rows,
                                                size_t width, real64 *sums);
extern boolean b_kernel_platform_column_updatef64(const real64 *vector, size_t vector_stride, const real64 *scales, real64 *block,
                                                  size_t block_stride, size_t rows, size_t width, real64 *squares);

/*
Summary: out -= left * right over rows by columns, each element gaining its terms in the order of the
  inner index, every step a fused multiply-add.
Returns: FALSE, having done nothing, when this processor cannot run it.
*/
extern boolean b_kernel_platform_matrix_subtract_fusedf32(const real32 *left, size_t left_stride, const real32 *right, size_t right_stride,
                                                          real32 *out, size_t out_stride, size_t rows, size_t inner, size_t columns);
extern boolean b_kernel_platform_matrix_subtract_fusedf64(const real64 *left, size_t left_stride, const real64 *right, size_t right_stride,
                                                          real64 *out, size_t out_stride, size_t rows, size_t inner, size_t columns);

/* The backend that BLAZE_BACKEND selects; native unless the build says otherwise. */
#ifndef BLAZE_BACKEND_OPENBLAS
#  define BLAZE_BACKEND_OPENBLAS 0
#endif

#if BLAZE_BACKEND_OPENBLAS
#  include "../blaze.h"

/*
Each does one operation through OpenBLAS and returns FALSE, having done nothing, when it cannot; the caller
then runs Blaze's own code. The callers have validated every argument, and none of these allocates.
*/
extern boolean b_backend_openblas_multiplyf32(const real32 *left, size_t left_stride, const real32 *right, size_t right_stride, real32 *out,
                                              size_t out_stride, uint32 rows, uint32 inner, uint32 columns);
extern boolean b_backend_openblas_multiplyf64(const real64 *left, size_t left_stride, const real64 *right, size_t right_stride, real64 *out,
                                              size_t out_stride, uint32 rows, uint32 inner, uint32 columns);
extern boolean b_backend_openblas_triangular_solvef32(const real32 *factor, size_t factor_stride, uint32 dimension, boolean lower, boolean transpose,
                                                      boolean unit_diagonal, real32 *right, size_t right_stride, uint32 columns);
extern boolean b_backend_openblas_triangular_solvef64(const real64 *factor, size_t factor_stride, uint32 dimension, boolean lower, boolean transpose,
                                                      boolean unit_diagonal, real64 *right, size_t right_stride, uint32 columns);
/* The lower triangle becomes the factor; the strict upper one is left as it was. */
extern boolean b_backend_openblas_cholesky_factorf32(real32 *matrix, size_t stride, uint32 dimension, BMathStatus *out_status);
extern boolean b_backend_openblas_cholesky_factorf64(real64 *matrix, size_t stride, uint32 dimension, BMathStatus *out_status);
/* Square matrices; factors and pivots as blaze_matrixnd_lu_factor leaves them. */
extern boolean b_backend_openblas_lu_factorf32(real32 *matrix, size_t stride, uint32 dimension, uint32 *pivots, BMathStatus *out_status);
extern boolean b_backend_openblas_lu_factorf64(real64 *matrix, size_t stride, uint32 dimension, uint32 *pivots, BMathStatus *out_status);
/*
matrix is symmetric, packed and N by N; it comes back holding the eigenvectors as its rows, values ascending.
workspace holds what the count query gave.
*/
extern boolean b_backend_openblas_eigen_workspace_count_get(uint32 dimension, size_t *out_count);
extern boolean b_backend_openblas_eigen_symmetricf32(real32 *matrix, uint32 dimension, real32 *values, real32 *workspace, BMathStatus *out_status);
extern boolean b_backend_openblas_eigen_symmetricf64(real64 *matrix, uint32 dimension, real64 *values, real64 *workspace, BMathStatus *out_status);
/*
matrix is packed, rows by columns, and is destroyed. left is rows by K and right K by columns, packed, K the
smaller dimension; values descend. workspace holds workspace_count elements, the count query's or more.
*/
extern boolean b_backend_openblas_svd_workspace_count_get(uint32 rows, uint32 columns, size_t *out_count);
extern boolean b_backend_openblas_svdf32(real32 *matrix, uint32 rows, uint32 columns, real32 *values, real32 *left, real32 *right, real32 *workspace,
                                         size_t workspace_count, BMathStatus *out_status);
extern boolean b_backend_openblas_svdf64(real64 *matrix, uint32 rows, uint32 columns, real64 *values, real64 *left, real64 *right, real64 *workspace,
                                         size_t workspace_count, BMathStatus *out_status);
#endif
