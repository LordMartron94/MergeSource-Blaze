#include <nexus.h>

#include <blaze.h>

#include "../blaze_processes.h"

#define B_KALMAN_DIMENSION_LIMIT ((uint32)1U << 14U)

/* A square matrix view of the given size over checked storage. */
static boolean b_kalman_matrix_has(const BMatrixNdConstf64 *matrix, uint32 rows, uint32 columns) {
  size_t span;

  return (
      boolean)(matrix->rows == rows && matrix->columns == columns &&
               blaze_matrixnd_layout_validate(matrix->elements, rows, columns, matrix->row_stride, matrix->capacity, NEXUS_SIZEOF(real64), &span));
}

static BMathStatus b_kalman_covariance_validate(const BMatrixNdf64 *covariance) {
  size_t span;

  if (covariance->rows != covariance->columns) {
    return BMS_SHAPE_MISMATCH;
  }

  return blaze_matrixnd_layout_validate(covariance->elements, covariance->rows, covariance->columns, covariance->row_stride, covariance->capacity,
                                        NEXUS_SIZEOF(real64), &span)
             ? BMS_SUCCESS
             : BMS_INVALID_ARGUMENT;
}

BMathStatus blaze_kalman_workspace_count_get(uint32 states, uint32 observations, size_t *out_count) {
  size_t wide    = states;
  size_t sensors = observations;

  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (states == 0 || observations == 0 || states > B_KALMAN_DIMENSION_LIMIT || observations > B_KALMAN_DIMENSION_LIMIT) {
    return BMS_INVALID_ARGUMENT;
  }

  *out_count = (3U * sensors * wide) + (sensors * sensors) + (3U * sensors) + (2U * wide * wide) + (2U * wide);

  return BMS_SUCCESS;
}

BMathStatus blaze_kalman_predict(const BMatrixNdConstf64 *transition, const BMatrixNdConstf64 *process_noise, real64 *state, BMatrixNdf64 *covariance,
                                 real64 *workspace, size_t workspace_count) {
  uint32      states;
  uint32      row;
  uint32      column;
  real64     *product;
  real64     *moved;
  BMathStatus status;

  NEXUS_PROGRAM_PRECONDITION(transition != NULL && process_noise != NULL && state != NULL && covariance != NULL && workspace != NULL, "%s",
                             "prediction arguments must not be NULL");

  status = b_kalman_covariance_validate(covariance);

  if (status != BMS_SUCCESS) {
    return status;
  }

  states = covariance->rows;

  if (!b_kalman_matrix_has(transition, states, states) || !b_kalman_matrix_has(process_noise, states, states)) {
    return BMS_SHAPE_MISMATCH;
  }

  if (states > B_KALMAN_DIMENSION_LIMIT) {
    return BMS_INVALID_ARGUMENT;
  }

  if (workspace_count < ((size_t)states * states) + states) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  product = workspace;
  moved   = product + ((size_t)states * states);

  blaze_kernel_matrix_vectorf64(transition->elements, transition->row_stride, state, moved, states, states);
  nexus_memory_bytes_copy(moved, state, states * NEXUS_SIZEOF(real64));

  blaze_kernel_matrix_multiplyf64(transition->elements, transition->row_stride, covariance->elements, covariance->row_stride, product, states, states,
                                  states, states, NULL);

  /* (F P F')[i][j] is row i of F P against row j of F; only one triangle needs computing. */
  for (row = 0; row < states; row++) {
    for (column = row; column < states; column++) {
      real64 value = blaze_kernel_dotf64(product + ((size_t)row * states), transition->elements + ((size_t)column * transition->row_stride), states) +
                     (0.5 * (process_noise->elements[((size_t)row * process_noise->row_stride) + column] +
                             process_noise->elements[((size_t)column * process_noise->row_stride) + row]));

      covariance->elements[((size_t)row * covariance->row_stride) + column] = value;
      covariance->elements[((size_t)column * covariance->row_stride) + row] = value;
    }
  }

  return BMS_SUCCESS;
}

BMathStatus blaze_kalman_update(const BMatrixNdConstf64 *observation, const BMatrixNdConstf64 *measurement_noise, const real64 *measurement,
                                real64 *state, BMatrixNdf64 *covariance, real64 *workspace, size_t workspace_count, real64 *out_log_likelihood) {
  uint32            states;
  uint32            sensors;
  uint32            row;
  uint32            column;
  size_t            required;
  real64           *cross;  /* H P, sensors by states */
  real64           *gain;   /* S^-1 H P, the gain transposed */
  real64           *noised; /* R times the transposed gain */
  real64           *innovation_covariance;
  real64           *innovation;
  real64           *whitened;
  real64           *predicted;
  real64           *reduction; /* I - K H */
  real64           *product;
  BMatrixNdf64      factor;
  BMatrixNdf64      right;
  BMatrixNdConstf64 factored;
  BMathStatus       status;

  NEXUS_PROGRAM_PRECONDITION(observation != NULL && measurement_noise != NULL && measurement != NULL && state != NULL && covariance != NULL &&
                                 workspace != NULL,
                             "%s", "update arguments must not be NULL");

  status = b_kalman_covariance_validate(covariance);

  if (status != BMS_SUCCESS) {
    return status;
  }

  states  = covariance->rows;
  sensors = observation->rows;

  if (!b_kalman_matrix_has(observation, sensors, states) || !b_kalman_matrix_has(measurement_noise, sensors, sensors)) {
    return BMS_SHAPE_MISMATCH;
  }

  status = blaze_kalman_workspace_count_get(states, sensors, &required);

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (workspace_count < required) {
    return BMS_WORKSPACE_TOO_SMALL;
  }

  cross                 = workspace;
  gain                  = cross + ((size_t)sensors * states);
  noised                = gain + ((size_t)sensors * states);
  innovation_covariance = noised + ((size_t)sensors * states);
  innovation            = innovation_covariance + ((size_t)sensors * sensors);
  whitened              = innovation + sensors;
  predicted             = whitened + sensors;
  reduction             = predicted + sensors;
  product               = reduction + ((size_t)states * states);

  /* P is symmetric, so H P is rows of H against rows of P. */
  for (row = 0; row < sensors; row++) {
    const real64 *line = observation->elements + ((size_t)row * observation->row_stride);

    for (column = 0; column < states; column++) {
      cross[((size_t)row * states) + column] = blaze_kernel_dotf64(line, covariance->elements + ((size_t)column * covariance->row_stride), states);
    }
  }

  for (row = 0; row < sensors; row++) {
    for (column = 0; column < sensors; column++) {
      innovation_covariance[((size_t)row * sensors) + column] =
          blaze_kernel_dotf64(cross + ((size_t)row * states), observation->elements + ((size_t)column * observation->row_stride), states) +
          (0.5 * (measurement_noise->elements[((size_t)row * measurement_noise->row_stride) + column] +
                  measurement_noise->elements[((size_t)column * measurement_noise->row_stride) + row]));
    }
  }

  blaze_kernel_matrix_vectorf64(observation->elements, observation->row_stride, state, predicted, sensors, states);

  for (row = 0; row < sensors; row++) {
    innovation[row] = measurement[row] - predicted[row];
    whitened[row]   = innovation[row];
  }

  status = blaze_matrixndf64_view_make(innovation_covariance, sensors, sensors, sensors, (size_t)sensors * sensors, &factor);

  if (status == BMS_SUCCESS) {
    status = blaze_matrixnd_cholesky_factorf64(&factor, 1.0e-9);
  }

  if (status != BMS_SUCCESS) {
    return status;
  }

  blaze_matrixndf64_read_view_get(&factor, &factored);
  nexus_memory_bytes_copy(cross, gain, (size_t)sensors * states * NEXUS_SIZEOF(real64));
  status = blaze_matrixndf64_view_make(gain, sensors, states, states, (size_t)sensors * states, &right);

  if (status == BMS_SUCCESS) {
    status = blaze_matrixnd_cholesky_solvef64(&factored, &right);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_matrixndf64_view_make(whitened, sensors, 1U, 1U, sensors, &right);
  }

  if (status == BMS_SUCCESS) {
    status = blaze_matrixnd_cholesky_solvef64(&factored, &right);
  }

  if (status != BMS_SUCCESS) {
    return status;
  }

  if (out_log_likelihood != NULL) {
    real64 log_determinant = 0;

    for (row = 0; row < sensors; row++) {
      log_determinant += blaze_numerics_logf64(innovation_covariance[((size_t)row * sensors) + row]);
    }

    *out_log_likelihood =
        (-0.5 * (((real64)sensors * blaze_numerics_logf64(BLAZE_NUMERICS_TAU_F64)) + blaze_kernel_dotf64(innovation, whitened, sensors))) -
        log_determinant;
  }

  /* x += K y, one column of K' per measurement. */
  for (row = 0; row < sensors; row++) {
    blaze_kernel_add_scaledf64(innovation[row], gain + ((size_t)row * states), state, states);
  }

  /* Joseph form: P = (I - K H) P (I - K H)' + K R K'. */
  nexus_memory_bytes_clear(reduction, (size_t)states * states * NEXUS_SIZEOF(real64));

  for (row = 0; row < states; row++) {
    reduction[((size_t)row * states) + row] = 1;

    for (column = 0; column < sensors; column++) {
      blaze_kernel_add_scaledf64(-gain[((size_t)column * states) + row], observation->elements + ((size_t)column * observation->row_stride),
                                 reduction + ((size_t)row * states), states);
    }
  }

  blaze_kernel_matrix_multiplyf64(reduction, states, covariance->elements, covariance->row_stride, product, states, states, states, states, NULL);
  blaze_kernel_matrix_multiplyf64(measurement_noise->elements, measurement_noise->row_stride, gain, states, noised, states, sensors, sensors, states,
                                  NULL);

  for (row = 0; row < states; row++) {
    for (column = row; column < states; column++) {
      real64 value = blaze_kernel_dotf64(product + ((size_t)row * states), reduction + ((size_t)column * states), states);
      uint32 reading;

      for (reading = 0; reading < sensors; reading++) {
        value += gain[((size_t)reading * states) + row] * noised[((size_t)reading * states) + column];
      }

      covariance->elements[((size_t)row * covariance->row_stride) + column] = value;
      covariance->elements[((size_t)column * covariance->row_stride) + row] = value;
    }
  }

  return BMS_SUCCESS;
}
