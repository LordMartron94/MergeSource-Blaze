#include <nexus.h>

#include "../blaze.h"

int main(void) {
  real64            matrix_data[12] = {4, 2, 2, -77, 2, 5, 1, -77, 2, 1, 6, -77};
  real64            original[12];
  real64            right_data[3] = {6, 11, -2};
  real64            design[10]    = {1, 0, 1, 1, 1, 2, 1, 3, 1, 4};
  real64            design_original[10];
  real64            target[5]   = {1, 3, 5, 7, 9};
  real64            solution[2] = {-99, -99};
  real64            q_data[25];
  real64            tau[3];
  real64            scratch[32];
  real64            log_determinant;
  real64            value;
  uint32            pivots[3];
  uint32            permutation[3];
  uint32            rank;
  uint32            i;
  uint32            j;
  uint32            k;
  BMatrixNdf64      matrix;
  BMatrixNdConstf64 factor;
  BMatrixNdf64      right;
  BMatrixNdf64      orthogonal;
  BMatrixNdf64      out;
  BMatrixNdConstf64 target_view;
  BMathStatus       status;
  f_real            alias_data[4] = {2, 0, 0, 3};
  BMatrixNdf        alias;

  nexus_memory_bytes_copy(matrix_data, original, NEXUS_SIZEOF(original));
  status = blaze_matrixndf64_view_make(matrix_data, 3U, 3U, 4U, 12U, &matrix);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "matrix view failed");
  status = blaze_matrixndf64_view_make(right_data, 3U, 1U, 1U, 3U, &right);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "RHS view failed");
  status = blaze_matrixnd_lu_factorf64(&matrix, pivots, 3U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "LU failed");
  blaze_matrixndf64_read_view_get(&matrix, &factor);
  status = blaze_matrixnd_lu_solvef64(&factor, pivots, 3U, &right);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabsf64(right_data[0] - 1) < 1e-12 &&
                                  blaze_numerics_fabsf64(right_data[1] - 2) < 1e-12 && blaze_numerics_fabsf64(right_data[2] + 1) < 1e-12,
                              "%s", "LU solve failed");

  for (i = 0; i < 3U; i++) {
    NEXUS_PROGRAM_ASSERT_ALWAYS(matrix_data[(i * 4U) + 3U] == -77, "%s", "LU overwrote padding");
  }

  nexus_memory_bytes_copy(original, matrix_data, NEXUS_SIZEOF(original));
  right_data[0] = 6;
  right_data[1] = 11;
  right_data[2] = -2;
  status        = blaze_matrixnd_cholesky_factorf64(&matrix, 1e-14);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "Cholesky failed");
  NEXUS_PROGRAM_ASSERT_ALWAYS(matrix_data[0] == 2 && matrix_data[4] == 1 && matrix_data[5] == 2 && matrix_data[8] == 1 && matrix_data[9] == 0 &&
                                  blaze_numerics_fabsf64(matrix_data[10] - blaze_numerics_sqrtf64(5)) < 1e-14,
                              "%s", "Cholesky analytical factor is wrong");
  status = blaze_matrixnd_cholesky_log_determinantf64(&factor, &log_determinant);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabsf64(log_determinant - blaze_numerics_logf64(80)) < 1e-12, "%s",
                              "log determinant failed");
  status = blaze_matrixnd_cholesky_solvef64(&factor, &right);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabsf64(right_data[0] - 1) < 1e-12 &&
                                  blaze_numerics_fabsf64(right_data[1] - 2) < 1e-12 && blaze_numerics_fabsf64(right_data[2] + 1) < 1e-12,
                              "%s", "Cholesky solve failed");

  nexus_memory_bytes_copy(design, design_original, NEXUS_SIZEOF(design));
  status = blaze_matrixndf64_view_make(design, 5U, 2U, 2U, 10U, &matrix);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "design view failed");
  status = blaze_matrixnd_qr_factorf64(&matrix, tau, 3U, permutation, 3U, 1e-12, &rank);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && rank == 2U, "%s", "pivoted QR failed");
  blaze_matrixndf64_read_view_get(&matrix, &factor);
  status = blaze_matrixndf64_view_make(q_data, 5U, 5U, 5U, 25U, &orthogonal);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "Q view failed");
  status = blaze_matrixndf64_identity_set(&orthogonal);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "Q identity failed");
  status = blaze_matrixnd_qr_applyf64(&factor, tau, 3U, FALSE, &orthogonal);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "Q construction failed");

  for (i = 0; i < 5U; i++) {
    for (j = 0; j < 2U; j++) {
      value = 0;

      for (k = 0; k <= j; k++) {
        value += q_data[(i * 5U) + k] * design[(k * 2U) + j];
      }

      NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(value - design_original[(i * 2U) + permutation[j]]) < 1e-12, "%s",
                                  "QR reconstruction failed");
    }

    for (j = 0; j < 5U; j++) {
      value = 0;

      for (k = 0; k < 5U; k++) {
        value += q_data[(k * 5U) + i] * q_data[(k * 5U) + j];
      }

      NEXUS_PROGRAM_ASSERT_ALWAYS(blaze_numerics_fabsf64(value - (i == j ? 1.0 : 0.0)) < 1e-12, "%s", "Q is not orthogonal");
    }
  }

  status = blaze_matrixndf64_const_view_make(target, 5U, 1U, 1U, 5U, &target_view);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "target view failed");
  status = blaze_matrixndf64_view_make(solution, 2U, 1U, 1U, 2U, &out);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "solution view failed");
  status = blaze_matrixnd_qr_solvef64(&factor, tau, 3U, permutation, 3U, 1e-12, &target_view, &out, scratch, 32U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS && blaze_numerics_fabsf64(solution[0] - 1) < 1e-12 &&
                                  blaze_numerics_fabsf64(solution[1] - 2) < 1e-12,
                              "%s", "QR least squares failed");
  solution[0]    = -99;
  permutation[1] = permutation[0];
  status         = blaze_matrixnd_qr_solvef64(&factor, tau, 3U, permutation, 3U, 1e-12, &target_view, &out, scratch, 32U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_INVALID_ARGUMENT && solution[0] == -99, "%s", "duplicate permutation changed output");
  status = blaze_matrixnd_qr_factorf64(&matrix, tau, 0U, permutation, 3U, 1e-12, &rank);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_WORKSPACE_TOO_SMALL, "%s", "insufficient QR metadata accepted");

  matrix_data[0] = 0;
  matrix_data[1] = 0;
  matrix_data[2] = 0;
  matrix_data[3] = 0;
  status         = blaze_matrixndf64_view_make(matrix_data, 2U, 2U, 2U, 4U, &matrix);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "singular view failed");
  status = blaze_matrixnd_lu_factorf64(&matrix, pivots, 3U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SINGULAR, "%s", "zero matrix LU succeeded");
  status = blaze_matrixnd_cholesky_factorf64(&matrix, 0.0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_NOT_POSITIVE_DEFINITE, "%s", "zero matrix was positive definite");
  matrix_data[0] = 1;
  matrix_data[1] = 2;
  matrix_data[2] = 2;
  matrix_data[3] = 1;
  status         = blaze_matrixnd_cholesky_factorf64(&matrix, 0.0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_NOT_POSITIVE_DEFINITE, "%s", "indefinite matrix accepted");
  matrix_data[0] = 1;
  matrix_data[1] = 0;
  matrix_data[2] = 2;
  matrix_data[3] = 1;
  status         = blaze_matrixnd_cholesky_factorf64(&matrix, 0.0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_INVALID_ARGUMENT && matrix_data[2] == 2, "%s", "asymmetry was not rejected before mutation");
  matrix_data[0] = 1e300;
  matrix_data[1] = 1e-300;
  matrix_data[2] = 0;
  matrix_data[3] = 1e-300;
  status         = blaze_matrixnd_cholesky_factorf64(&matrix, 0.0);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_INVALID_ARGUMENT && matrix_data[1] == 1e-300, "%s",
                              "zero symmetry tolerance hid a scaled asymmetric entry");
  matrix_data[0] = nexus_bits_real64_from_uint64(0x7ff8000000000000ULL);
  status         = blaze_matrixnd_lu_factorf64(&matrix, pivots, 3U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_NONFINITE, "%s", "NaN factorization accepted");

  status = blaze_matrixndf_view_make(alias_data, 2U, 2U, 2U, 4U, &alias);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "alias view failed");
  status = blaze_matrixnd_lu_factor(&alias, pivots, 3U);
  NEXUS_PROGRAM_ASSERT_ALWAYS(status == BMS_SUCCESS, "%s", "caller-precision factor dispatch failed");

  return 0;
}
