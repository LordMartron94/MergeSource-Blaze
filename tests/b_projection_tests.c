#include <nexus.h>

#include "../blaze.h"

#define BLAZE_PROJECTION_CHECK(condition) NEXUS_PROGRAM_ASSERT_ALWAYS((condition), "%s", #condition)

int main(void) {
  const uint32 history[] = {111, 10, 20, 30, 999, 100, 80, 42, 0, 0, 1, 4, 3, 3, 0, UINT32_MAX_VAL, UINT32_MAX_VAL, 0, 10, 100, 15, 13, 0, 0, 0, 1};
  BProjectionSeries series[]   = {{1, 3}, {5, 2}, {7, 1}, {8, 3}, {11, 3}, {14, 2}, {16, 2}, {18, 4}, {22, 2}, {15, 1}};
  const uint32      expected[] = {40,
                                  50,
                                  60,
                                  70,
                                  60,
                                  40,
                                  20,
                                  0,
                                  42,
                                  42,
                                  42,
                                  42,
                                  2,
                                  2,
                                  3,
                                  3,
                                  3,
                                  2,
                                  2,
                                  1,
                                  UINT32_MAX_VAL,
                                  UINT32_MAX_VAL,
                                  UINT32_MAX_VAL,
                                  UINT32_MAX_VAL,
                                  0,
                                  0,
                                  0,
                                  0,
                                  14,
                                  15,
                                  16,
                                  17,
                                  0,
                                  0,
                                  0,
                                  0,
                                  UINT32_MAX_VAL,
                                  UINT32_MAX_VAL,
                                  UINT32_MAX_VAL,
                                  UINT32_MAX_VAL};
  uint32            output[42];

  static BProjectionSeries many_series[65536];
  static uint32            long_output[65538];

  NexusError *error;
  uint32      i;

  for (i = 0; i < 42; i++) {
    output[i] = 123456;
  }

  error = blaze_projection_extrapolate_u32(BPV_AVERAGE_CHANGE, history, series, 10, 4, &output[1]);

  BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
  BLAZE_PROJECTION_CHECK(output[0] == 123456 && output[41] == 123456);

  for (i = 0; i < 40; i++) {
    BLAZE_PROJECTION_CHECK(output[i + 1] == expected[i]);
  }

  BLAZE_PROJECTION_CHECK(history[1] == 10 && history[15] == UINT32_MAX_VAL);
  BLAZE_PROJECTION_CHECK(series[0].history_start_offset == 1 && series[0].history_size == 3);

  for (i = 0; i < 42; i++) {
    output[i] = 123456;
  }

  /* An empty final series must not leave earlier output rows populated. */
  series[9].history_size = 0;
  error                  = blaze_projection_extrapolate_u32(BPV_AVERAGE_CHANGE, history, series, 10, 4, &output[1]);

  BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY);

  series[9].history_size = 1;
  error                  = blaze_projection_extrapolate_u32(BPV_AVERAGE_CHANGE, history, series, 0, 4, &output[1]);

  BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_SERIES);

  error = blaze_projection_extrapolate_u32(BPV_AVERAGE_CHANGE, history, series, 10, 0, &output[1]);

  BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_PERIODS);

  error = blaze_projection_extrapolate_u32(BPV_COUNT, history, series, 10, 4, &output[1]);

  BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT);

  error = blaze_projection_extrapolate_u32((BProjectionVariant)-1, history, series, 10, 4, &output[1]);

  BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT);

  error = blaze_projection_extrapolate_u32(BPV_AVERAGE_CHANGE, history, series, UINT32_MAX_VAL, UINT32_MAX_VAL, &output[1]);

  BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE);

  for (i = 0; i < 42; i++) {
    BLAZE_PROJECTION_CHECK(output[i] == 123456);
  }

  /* Counts are uint32 in the generic batch interface. */
  series[0].history_start_offset = 24;
  series[0].history_size         = 2;
  long_output[0]                 = 123456;
  long_output[65537]             = 123456;
  error                          = blaze_projection_extrapolate_u32(BPV_AVERAGE_CHANGE, history, series, 1, 65536, &long_output[1]);

  BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
  BLAZE_PROJECTION_CHECK(long_output[0] == 123456 && long_output[65537] == 123456);

  for (i = 0; i < 65536; i++) {
    BLAZE_PROJECTION_CHECK(long_output[i + 1] == i + 2);
    many_series[i].history_start_offset = 7;
    many_series[i].history_size         = 1;
  }

  error = blaze_projection_extrapolate_u32(BPV_AVERAGE_CHANGE, history, many_series, 65536, 1, &long_output[1]);

  BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
  BLAZE_PROJECTION_CHECK(long_output[0] == 123456 && long_output[65537] == 123456);

  for (i = 0; i < 65536; i++) {
    BLAZE_PROJECTION_CHECK(long_output[i + 1] == 42);
  }

  {
    const int8              samples[] = {10, 20, 30, 100, 80};
    BProjectionSeries       ranges[]  = {{0, 3}, {3, 2}};
    int8                    projected[8];
    const int8              near_maximum[] = {INT8_MAX_VAL - 3, INT8_MAX_VAL - 2};
    const BProjectionSeries edge_range     = {0, 2};

    error = blaze_projection_extrapolate_i8(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == 40 && projected[3] == 70 && projected[4] == 60 && projected[7] == 0);

    error = blaze_projection_extrapolate_i8(BPV_AVERAGE_CHANGE, near_maximum, &edge_range, 1, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == INT8_MAX_VAL - 1 && projected[1] == INT8_MAX_VAL && projected[3] == INT8_MAX_VAL);

    ranges[1].history_size = 0;
    projected[0]           = 123;
    projected[7]           = 123;
    error                  = blaze_projection_extrapolate_i8(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY);
    BLAZE_PROJECTION_CHECK(projected[0] == 123 && projected[7] == 123);
  }

  {
    const int8              samples[] = {-4, -3, -3, INT8_MIN_VAL + 3, INT8_MIN_VAL + 2};
    const BProjectionSeries ranges[]  = {{0, 3}, {3, 2}};
    int8                    projected[8];

    error = blaze_projection_extrapolate_i8(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == -3 && projected[1] == -2 && projected[2] == -2 && projected[3] == -1);
    BLAZE_PROJECTION_CHECK(projected[4] == INT8_MIN_VAL + 1 && projected[5] == INT8_MIN_VAL && projected[7] == INT8_MIN_VAL);
  }

  {
    const uint8             samples[] = {10, 20, 30, 100, 80};
    BProjectionSeries       ranges[]  = {{0, 3}, {3, 2}};
    uint8                   projected[8];
    const uint8             near_maximum[] = {UINT8_MAX_VAL - 3, UINT8_MAX_VAL - 2};
    const BProjectionSeries edge_range     = {0, 2};

    error = blaze_projection_extrapolate_u8(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == 40 && projected[3] == 70 && projected[4] == 60 && projected[7] == 0);

    error = blaze_projection_extrapolate_u8(BPV_AVERAGE_CHANGE, near_maximum, &edge_range, 1, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == UINT8_MAX_VAL - 1 && projected[1] == UINT8_MAX_VAL && projected[3] == UINT8_MAX_VAL);

    ranges[1].history_size = 0;
    projected[0]           = 123;
    projected[7]           = 123;
    error                  = blaze_projection_extrapolate_u8(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY);
    BLAZE_PROJECTION_CHECK(projected[0] == 123 && projected[7] == 123);
  }

  {
    const int16             samples[] = {10, 20, 30, 100, 80};
    BProjectionSeries       ranges[]  = {{0, 3}, {3, 2}};
    int16                   projected[8];
    const int16             near_maximum[] = {INT16_MAX_VAL - 3, INT16_MAX_VAL - 2};
    const BProjectionSeries edge_range     = {0, 2};

    error = blaze_projection_extrapolate_i16(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == 40 && projected[3] == 70 && projected[4] == 60 && projected[7] == 0);

    error = blaze_projection_extrapolate_i16(BPV_AVERAGE_CHANGE, near_maximum, &edge_range, 1, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == INT16_MAX_VAL - 1 && projected[1] == INT16_MAX_VAL && projected[3] == INT16_MAX_VAL);

    ranges[1].history_size = 0;
    projected[0]           = 123;
    projected[7]           = 123;
    error                  = blaze_projection_extrapolate_i16(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY);
    BLAZE_PROJECTION_CHECK(projected[0] == 123 && projected[7] == 123);
  }

  {
    const int16             samples[] = {-4, -3, -3, INT16_MIN_VAL + 3, INT16_MIN_VAL + 2};
    const BProjectionSeries ranges[]  = {{0, 3}, {3, 2}};
    int16                   projected[8];

    error = blaze_projection_extrapolate_i16(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == -3 && projected[1] == -2 && projected[2] == -2 && projected[3] == -1);
    BLAZE_PROJECTION_CHECK(projected[4] == INT16_MIN_VAL + 1 && projected[5] == INT16_MIN_VAL && projected[7] == INT16_MIN_VAL);
  }

  {
    const uint16            samples[] = {10, 20, 30, 100, 80};
    BProjectionSeries       ranges[]  = {{0, 3}, {3, 2}};
    uint16                  projected[8];
    const uint16            near_maximum[] = {UINT16_MAX_VAL - 3, UINT16_MAX_VAL - 2};
    const BProjectionSeries edge_range     = {0, 2};

    error = blaze_projection_extrapolate_u16(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == 40 && projected[3] == 70 && projected[4] == 60 && projected[7] == 0);

    error = blaze_projection_extrapolate_u16(BPV_AVERAGE_CHANGE, near_maximum, &edge_range, 1, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == UINT16_MAX_VAL - 1 && projected[1] == UINT16_MAX_VAL && projected[3] == UINT16_MAX_VAL);

    ranges[1].history_size = 0;
    projected[0]           = 123;
    projected[7]           = 123;
    error                  = blaze_projection_extrapolate_u16(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY);
    BLAZE_PROJECTION_CHECK(projected[0] == 123 && projected[7] == 123);
  }

  {
    const int32             samples[] = {10, 20, 30, 100, 80};
    BProjectionSeries       ranges[]  = {{0, 3}, {3, 2}};
    int32                   projected[8];
    const int32             near_maximum[] = {INT32_MAX_VAL - 3, INT32_MAX_VAL - 2};
    const BProjectionSeries edge_range     = {0, 2};

    error = blaze_projection_extrapolate_i32(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == 40 && projected[3] == 70 && projected[4] == 60 && projected[7] == 0);

    error = blaze_projection_extrapolate_i32(BPV_AVERAGE_CHANGE, near_maximum, &edge_range, 1, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == INT32_MAX_VAL - 1 && projected[1] == INT32_MAX_VAL && projected[3] == INT32_MAX_VAL);

    ranges[1].history_size = 0;
    projected[0]           = 123;
    projected[7]           = 123;
    error                  = blaze_projection_extrapolate_i32(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY);
    BLAZE_PROJECTION_CHECK(projected[0] == 123 && projected[7] == 123);
  }

  {
    const int32             samples[] = {-4, -3, -3, INT32_MIN_VAL + 3, INT32_MIN_VAL + 2};
    const BProjectionSeries ranges[]  = {{0, 3}, {3, 2}};
    int32                   projected[8];

    error = blaze_projection_extrapolate_i32(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == -3 && projected[1] == -2 && projected[2] == -2 && projected[3] == -1);
    BLAZE_PROJECTION_CHECK(projected[4] == INT32_MIN_VAL + 1 && projected[5] == INT32_MIN_VAL && projected[7] == INT32_MIN_VAL);
  }

  {
    const uint32            samples[] = {10, 20, 30, 100, 80};
    BProjectionSeries       ranges[]  = {{0, 3}, {3, 2}};
    uint32                  projected[8];
    const uint32            near_maximum[] = {UINT32_MAX_VAL - 3, UINT32_MAX_VAL - 2};
    const BProjectionSeries edge_range     = {0, 2};

    error = blaze_projection_extrapolate_u32(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == 40 && projected[3] == 70 && projected[4] == 60 && projected[7] == 0);

    error = blaze_projection_extrapolate_u32(BPV_AVERAGE_CHANGE, near_maximum, &edge_range, 1, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == UINT32_MAX_VAL - 1 && projected[1] == UINT32_MAX_VAL && projected[3] == UINT32_MAX_VAL);

    ranges[1].history_size = 0;
    projected[0]           = 123;
    projected[7]           = 123;
    error                  = blaze_projection_extrapolate_u32(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY);
    BLAZE_PROJECTION_CHECK(projected[0] == 123 && projected[7] == 123);
  }

  {
    const int64             samples[] = {10, 20, 30, 100, 80};
    BProjectionSeries       ranges[]  = {{0, 3}, {3, 2}};
    int64                   projected[8];
    const int64             near_maximum[] = {INT64_MAX_VAL - 3, INT64_MAX_VAL - 2};
    const BProjectionSeries edge_range     = {0, 2};

    error = blaze_projection_extrapolate_i64(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == 40 && projected[3] == 70 && projected[4] == 60 && projected[7] == 0);

    error = blaze_projection_extrapolate_i64(BPV_AVERAGE_CHANGE, near_maximum, &edge_range, 1, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == INT64_MAX_VAL - 1 && projected[1] == INT64_MAX_VAL && projected[3] == INT64_MAX_VAL);

    ranges[1].history_size = 0;
    projected[0]           = 123;
    projected[7]           = 123;
    error                  = blaze_projection_extrapolate_i64(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY);
    BLAZE_PROJECTION_CHECK(projected[0] == 123 && projected[7] == 123);
  }

  {
    const int64             samples[] = {-4, -3, -3, INT64_MIN_VAL + 3, INT64_MIN_VAL + 2};
    const BProjectionSeries ranges[]  = {{0, 3}, {3, 2}};
    int64                   projected[8];

    error = blaze_projection_extrapolate_i64(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == -3 && projected[1] == -2 && projected[2] == -2 && projected[3] == -1);
    BLAZE_PROJECTION_CHECK(projected[4] == INT64_MIN_VAL + 1 && projected[5] == INT64_MIN_VAL && projected[7] == INT64_MIN_VAL);
  }

  {
    const uint64            samples[] = {10, 20, 30, 100, 80};
    BProjectionSeries       ranges[]  = {{0, 3}, {3, 2}};
    uint64                  projected[8];
    const uint64            near_maximum[] = {UINT64_MAX_VAL - 3, UINT64_MAX_VAL - 2};
    const BProjectionSeries edge_range     = {0, 2};

    error = blaze_projection_extrapolate_u64(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == 40 && projected[3] == 70 && projected[4] == 60 && projected[7] == 0);

    error = blaze_projection_extrapolate_u64(BPV_AVERAGE_CHANGE, near_maximum, &edge_range, 1, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == UINT64_MAX_VAL - 1 && projected[1] == UINT64_MAX_VAL && projected[3] == UINT64_MAX_VAL);

    ranges[1].history_size = 0;
    projected[0]           = 123;
    projected[7]           = 123;
    error                  = blaze_projection_extrapolate_u64(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY);
    BLAZE_PROJECTION_CHECK(projected[0] == 123 && projected[7] == 123);
  }

  {
    const int64             samples[] = {INT64_MIN_VAL, INT64_MAX_VAL, INT64_MIN_VAL};
    const BProjectionSeries ranges[]  = {{0, 2}, {1, 2}};
    int64                   projected[4];

    error = blaze_projection_extrapolate_i64(BPV_AVERAGE_CHANGE, samples, ranges, 2, 2, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == INT64_MAX_VAL && projected[1] == INT64_MAX_VAL);
    BLAZE_PROJECTION_CHECK(projected[2] == INT64_MIN_VAL && projected[3] == INT64_MIN_VAL);
  }

  {
    const uint128           samples[] = {{0, 1}, {0, 1}, {1, 1}, {UINT64_MAX_VAL - 1, 5}, {UINT64_MAX_VAL, 5}, {UINT64_MAX_VAL, UINT64_MAX_VAL},
                                         {0, 0}, {0, 0}, {0, 1}};
    const BProjectionSeries ranges[]  = {{0, 3}, {3, 2}, {5, 1}, {6, 3}};
    uint128                 projected[16];

    error = blaze_projection_extrapolate_u128(BPV_AVERAGE_CHANGE, samples, ranges, 4, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0].hi == 1 && projected[0].lo == 2);
    BLAZE_PROJECTION_CHECK(projected[1].hi == 1 && projected[1].lo == 2);
    BLAZE_PROJECTION_CHECK(projected[3].hi == 1 && projected[3].lo == 3);
    BLAZE_PROJECTION_CHECK(projected[4].hi == 6 && projected[4].lo == 0);
    BLAZE_PROJECTION_CHECK(projected[7].hi == 6 && projected[7].lo == 3);
    BLAZE_PROJECTION_CHECK(projected[8].hi == UINT64_MAX_VAL && projected[8].lo == UINT64_MAX_VAL);
    BLAZE_PROJECTION_CHECK(projected[11].hi == UINT64_MAX_VAL && projected[11].lo == UINT64_MAX_VAL);
    BLAZE_PROJECTION_CHECK(projected[12].hi == 1 && projected[12].lo == ((uint64)1 << 63));
    BLAZE_PROJECTION_CHECK(projected[15].hi == 3 && projected[15].lo == 0);
  }

  {
    const uint128           samples[] = {{4, 1},
                                         {4, 1},
                                         {3, 1},
                                         {1, 6},
                                         {0, 6},
                                         {UINT64_MAX_VAL - 3, UINT64_MAX_VAL},
                                         {UINT64_MAX_VAL - 2, UINT64_MAX_VAL},
                                         {0, 0},
                                         {UINT64_MAX_VAL, UINT64_MAX_VAL},
                                         {0, 0}};
    const BProjectionSeries ranges[]  = {{0, 3}, {3, 2}, {5, 2}, {7, 2}, {8, 2}};
    uint128                 projected[20];

    error = blaze_projection_extrapolate_u128(BPV_AVERAGE_CHANGE, samples, ranges, 5, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0].hi == 1 && projected[0].lo == 3);
    BLAZE_PROJECTION_CHECK(projected[1].hi == 1 && projected[1].lo == 2);
    BLAZE_PROJECTION_CHECK(projected[3].hi == 1 && projected[3].lo == 1);
    BLAZE_PROJECTION_CHECK(projected[4].hi == 5 && projected[4].lo == UINT64_MAX_VAL);
    BLAZE_PROJECTION_CHECK(projected[7].hi == 5 && projected[7].lo == UINT64_MAX_VAL - 3);
    BLAZE_PROJECTION_CHECK(projected[8].hi == UINT64_MAX_VAL && projected[8].lo == UINT64_MAX_VAL - 1);
    BLAZE_PROJECTION_CHECK(projected[11].hi == UINT64_MAX_VAL && projected[11].lo == UINT64_MAX_VAL);
    BLAZE_PROJECTION_CHECK(projected[12].hi == UINT64_MAX_VAL && projected[12].lo == UINT64_MAX_VAL);
    BLAZE_PROJECTION_CHECK(projected[19].hi == 0 && projected[19].lo == 0);
  }

  {
    real32                  samples[] = {-1.5f, -1.0f, -0.5f, 3, 2.5f};
    const BProjectionSeries ranges[]  = {{0, 3}, {3, 2}};
    real32                  projected[8];
    const real32            extremes[]    = {REAL32_MAX_VAL, -REAL32_MAX_VAL};
    const BProjectionSeries extreme_range = {0, 2};

    error = blaze_projection_extrapolate_f32(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == 0 && projected[1] == 0.5 && projected[3] == 1.5);
    BLAZE_PROJECTION_CHECK(projected[4] == 2 && projected[5] == 1.5 && projected[7] == 0.5);

    samples[4]   = blaze_numerics_sqrtf32(-1);
    projected[0] = 123;
    projected[7] = 123;
    error        = blaze_projection_extrapolate_f32(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_NONFINITE_HISTORY);
    BLAZE_PROJECTION_CHECK(projected[0] == 123 && projected[7] == 123);

    samples[4] = blaze_numerics_ldexpf32(1, 128);
    error      = blaze_projection_extrapolate_f32(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_NONFINITE_HISTORY);
    BLAZE_PROJECTION_CHECK(projected[0] == 123 && projected[7] == 123);

    error = blaze_projection_extrapolate_f32(BPV_AVERAGE_CHANGE, extremes, &extreme_range, 1, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == -REAL32_MAX_VAL && projected[3] == -REAL32_MAX_VAL);
  }

  {
    real64                  samples[] = {-1.5, -1.0, -0.5, 3, 2.5};
    const BProjectionSeries ranges[]  = {{0, 3}, {3, 2}};
    real64                  projected[8];
    const real64            extremes[]    = {REAL64_MAX_VAL, -REAL64_MAX_VAL};
    const BProjectionSeries extreme_range = {0, 2};

    error = blaze_projection_extrapolate_f64(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == 0 && projected[1] == 0.5 && projected[3] == 1.5);
    BLAZE_PROJECTION_CHECK(projected[4] == 2 && projected[5] == 1.5 && projected[7] == 0.5);

    samples[4]   = blaze_numerics_sqrtf64(-1);
    projected[0] = 123;
    projected[7] = 123;
    error        = blaze_projection_extrapolate_f64(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_NONFINITE_HISTORY);
    BLAZE_PROJECTION_CHECK(projected[0] == 123 && projected[7] == 123);

    samples[4] = blaze_numerics_ldexpf64(1, 1024);
    error      = blaze_projection_extrapolate_f64(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == GLOBAL_BLAZE_ERROR_PROJECTION_NONFINITE_HISTORY);
    BLAZE_PROJECTION_CHECK(projected[0] == 123 && projected[7] == 123);

    error = blaze_projection_extrapolate_f64(BPV_AVERAGE_CHANGE, extremes, &extreme_range, 1, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == -REAL64_MAX_VAL && projected[3] == -REAL64_MAX_VAL);
  }

  {
    const real64            samples[] = {REAL64_MAX_VAL, REAL64_MAX_VAL * 0.4, -REAL64_MAX_VAL, 0, REAL64_MAX_VAL};
    const BProjectionSeries ranges[]  = {{0, 2}, {2, 3}};
    real64                  projected[8];

    error = blaze_projection_extrapolate_f64(BPV_AVERAGE_CHANGE, samples, ranges, 2, 4, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(blaze_numerics_fabsf64((projected[1] / REAL64_MAX_VAL) + 0.8) < 0.000001);
    BLAZE_PROJECTION_CHECK(projected[2] == -REAL64_MAX_VAL);
    BLAZE_PROJECTION_CHECK(projected[4] == REAL64_MAX_VAL && projected[7] == REAL64_MAX_VAL);
  }

  {
    const f_real            samples[]          = {0.25, 0.5};
    const int_large         signed_samples[]   = {-2, -1};
    const uint_large        unsigned_samples[] = {1, 2};
    const BProjectionSeries range              = {0, 2};
    f_real                  projected[2];
    int_large               signed_projected[2];
    uint_large              unsigned_projected[2];

    error = blaze_projection_extrapolate(BPV_AVERAGE_CHANGE, samples, &range, 1, 2, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[0] == 0.75 && projected[1] == 1);

    error = blaze_projection_extrapolate_ilarge(BPV_AVERAGE_CHANGE, signed_samples, &range, 1, 2, signed_projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(signed_projected[0] == 0 && signed_projected[1] == 1);

    error = blaze_projection_extrapolate_ularge(BPV_AVERAGE_CHANGE, unsigned_samples, &range, 1, 2, unsigned_projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(unsigned_projected[0] == 3 && unsigned_projected[1] == 4);
  }

  {
    /* The old real64 calculation put an exact halfway result just below the tie. */
    const uint32            samples[] = {2221757685u, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1560365938u};
    const BProjectionSeries range     = {0, 19};
    uint32                  projected[27];

    error = blaze_projection_extrapolate_u32(BPV_AVERAGE_CHANGE, samples, &range, 1, 27, projected);

    BLAZE_PROJECTION_CHECK(error->code == NEXUS_PROGRAM_ERROR_SUCCESS()->code);
    BLAZE_PROJECTION_CHECK(projected[26] == 568278318u);
  }

  return 0;
}
