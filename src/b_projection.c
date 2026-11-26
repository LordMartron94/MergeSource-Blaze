#include <nexus.h>

#include "../blaze.h"

NexusError *blaze_projection_extrapolate_i8(BProjectionVariant variant, const int8 *history, const BProjectionSeries *series, uint32 series_count,
                                            uint32 required_projection, int8 *out_projection) {
  uint32 i;
  uint32 j;

  NEXUS_PROGRAM_PRECONDITION(history != NULL, "history must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(series != NULL, "series must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_projection != NULL, "out_projection must not be NULL");

  if (variant != BPV_AVERAGE_CHANGE) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT, "unsupported projection variant %d", (int)variant);
  }

  if (series_count == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_SERIES, "%s", "series_count must be positive");
  }

  if (required_projection == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_PERIODS, "%s", "required_projection must be positive");
  }

  if ((uint64)series_count * required_projection > (uint64)((size_t)-1) / sizeof(int8)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE, "%s", "projection output exceeds the addressable size");
  }

  /* Validate the entire batch before writing any output. */
  for (i = 0; i < series_count; i++) {
    if (series[i].history_size == 0) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY, "series %u has an empty history", (unsigned int)i);
    }
  }

  for (i = 0; i < series_count; i++) {
    const int8 *samples      = &history[series[i].history_start_offset];
    int8       *projection   = &out_projection[(size_t)i * required_projection];
    uint32      history_size = series[i].history_size;
    uint64      first_value  = ((uint64)(uint8)samples[0]) ^ ((uint64)1 << 7);
    uint64      value        = ((uint64)(uint8)samples[history_size - 1]) ^ ((uint64)1 << 7);
    uint64      maximum      = UINT8_MAX_VAL;
    uint64      denominator;
    uint64      delta;
    uint64      whole_step;
    uint64      fractional_step;
    uint64      remainder;
    boolean     ascending;

    if (history_size == 1 || first_value == value) {
      for (j = 0; j < required_projection; j++) {
        projection[j] = samples[history_size - 1];
      }

      continue;
    }

    /* Ordered unsigned coordinates retain every integer bit, including at signed limits. */
    ascending       = value > first_value;
    delta           = ascending ? value - first_value : first_value - value;
    denominator     = history_size - 1;
    whole_step      = delta / denominator;
    fractional_step = delta % denominator;
    remainder       = 0;

    for (j = 0; j < required_projection; j++) {
      uint64 step = whole_step;
      uint64 rounded;

      remainder += fractional_step;

      if (remainder >= denominator) {
        remainder -= denominator;
        step++;
      }

      if (ascending) {
        if (step > maximum - value) {
          for (; j < required_projection; j++) {
            projection[j] = INT8_MAX_VAL;
          }

          break;
        }

        value += step;
        rounded = value;

        if (rounded < maximum && ((remainder * 2 > denominator) || (remainder * 2 == denominator && value >= ((uint64)1 << 7)))) {
          rounded++;
        }
      } else {
        if (step > value) {
          for (; j < required_projection; j++) {
            projection[j] = INT8_MIN_VAL;
          }

          break;
        }

        value -= step;
        rounded = value;

        if (rounded > 0 && ((remainder * 2 > denominator) || (remainder * 2 == denominator && value <= ((uint64)1 << 7)))) {
          rounded--;
        }
      }

      if (rounded >= ((uint64)1 << 7)) {
        projection[j] = (int8)(rounded - ((uint64)1 << 7));
      } else {
        projection[j] = (int8)(INT8_MIN_VAL + (int8)rounded);
      }
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_projection_extrapolate_u8(BProjectionVariant variant, const uint8 *history, const BProjectionSeries *series, uint32 series_count,
                                            uint32 required_projection, uint8 *out_projection) {
  uint32 i;
  uint32 j;

  NEXUS_PROGRAM_PRECONDITION(history != NULL, "history must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(series != NULL, "series must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_projection != NULL, "out_projection must not be NULL");

  if (variant != BPV_AVERAGE_CHANGE) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT, "unsupported projection variant %d", (int)variant);
  }

  if (series_count == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_SERIES, "%s", "series_count must be positive");
  }

  if (required_projection == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_PERIODS, "%s", "required_projection must be positive");
  }

  if ((uint64)series_count * required_projection > (uint64)((size_t)-1) / sizeof(uint8)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE, "%s", "projection output exceeds the addressable size");
  }

  /* Validate the entire batch before writing any output. */
  for (i = 0; i < series_count; i++) {
    if (series[i].history_size == 0) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY, "series %u has an empty history", (unsigned int)i);
    }
  }

  for (i = 0; i < series_count; i++) {
    const uint8 *samples      = &history[series[i].history_start_offset];
    uint8       *projection   = &out_projection[(size_t)i * required_projection];
    uint32       history_size = series[i].history_size;
    uint64       first_value  = (uint64)(uint8)samples[0];
    uint64       value        = (uint64)(uint8)samples[history_size - 1];
    uint64       maximum      = UINT8_MAX_VAL;
    uint64       denominator;
    uint64       delta;
    uint64       whole_step;
    uint64       fractional_step;
    uint64       remainder;
    boolean      ascending;

    if (history_size == 1 || first_value == value) {
      for (j = 0; j < required_projection; j++) {
        projection[j] = samples[history_size - 1];
      }

      continue;
    }

    /* Ordered unsigned coordinates retain every integer bit, including at signed limits. */
    ascending       = value > first_value;
    delta           = ascending ? value - first_value : first_value - value;
    denominator     = history_size - 1;
    whole_step      = delta / denominator;
    fractional_step = delta % denominator;
    remainder       = 0;

    for (j = 0; j < required_projection; j++) {
      uint64 step = whole_step;
      uint64 rounded;

      remainder += fractional_step;

      if (remainder >= denominator) {
        remainder -= denominator;
        step++;
      }

      if (ascending) {
        if (step > maximum - value) {
          for (; j < required_projection; j++) {
            projection[j] = UINT8_MAX_VAL;
          }

          break;
        }

        value += step;
        rounded = value;

        if (rounded < maximum && (remainder * 2 >= denominator)) {
          rounded++;
        }
      } else {
        if (step > value) {
          for (; j < required_projection; j++) {
            projection[j] = 0;
          }

          break;
        }

        value -= step;
        rounded = value;

        if (rounded > 0 && (remainder * 2 > denominator)) {
          rounded--;
        }
      }

      projection[j] = (uint8)rounded;
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_projection_extrapolate_i16(BProjectionVariant variant, const int16 *history, const BProjectionSeries *series, uint32 series_count,
                                             uint32 required_projection, int16 *out_projection) {
  uint32 i;
  uint32 j;

  NEXUS_PROGRAM_PRECONDITION(history != NULL, "history must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(series != NULL, "series must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_projection != NULL, "out_projection must not be NULL");

  if (variant != BPV_AVERAGE_CHANGE) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT, "unsupported projection variant %d", (int)variant);
  }

  if (series_count == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_SERIES, "%s", "series_count must be positive");
  }

  if (required_projection == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_PERIODS, "%s", "required_projection must be positive");
  }

  if ((uint64)series_count * required_projection > (uint64)((size_t)-1) / sizeof(int16)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE, "%s", "projection output exceeds the addressable size");
  }

  /* Validate the entire batch before writing any output. */
  for (i = 0; i < series_count; i++) {
    if (series[i].history_size == 0) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY, "series %u has an empty history", (unsigned int)i);
    }
  }

  for (i = 0; i < series_count; i++) {
    const int16 *samples      = &history[series[i].history_start_offset];
    int16       *projection   = &out_projection[(size_t)i * required_projection];
    uint32       history_size = series[i].history_size;
    uint64       first_value  = ((uint64)(uint16)samples[0]) ^ ((uint64)1 << 15);
    uint64       value        = ((uint64)(uint16)samples[history_size - 1]) ^ ((uint64)1 << 15);
    uint64       maximum      = UINT16_MAX_VAL;
    uint64       denominator;
    uint64       delta;
    uint64       whole_step;
    uint64       fractional_step;
    uint64       remainder;
    boolean      ascending;

    if (history_size == 1 || first_value == value) {
      for (j = 0; j < required_projection; j++) {
        projection[j] = samples[history_size - 1];
      }

      continue;
    }

    /* Ordered unsigned coordinates retain every integer bit, including at signed limits. */
    ascending       = value > first_value;
    delta           = ascending ? value - first_value : first_value - value;
    denominator     = history_size - 1;
    whole_step      = delta / denominator;
    fractional_step = delta % denominator;
    remainder       = 0;

    for (j = 0; j < required_projection; j++) {
      uint64 step = whole_step;
      uint64 rounded;

      remainder += fractional_step;

      if (remainder >= denominator) {
        remainder -= denominator;
        step++;
      }

      if (ascending) {
        if (step > maximum - value) {
          for (; j < required_projection; j++) {
            projection[j] = INT16_MAX_VAL;
          }

          break;
        }

        value += step;
        rounded = value;

        if (rounded < maximum && ((remainder * 2 > denominator) || (remainder * 2 == denominator && value >= ((uint64)1 << 15)))) {
          rounded++;
        }
      } else {
        if (step > value) {
          for (; j < required_projection; j++) {
            projection[j] = INT16_MIN_VAL;
          }

          break;
        }

        value -= step;
        rounded = value;

        if (rounded > 0 && ((remainder * 2 > denominator) || (remainder * 2 == denominator && value <= ((uint64)1 << 15)))) {
          rounded--;
        }
      }

      if (rounded >= ((uint64)1 << 15)) {
        projection[j] = (int16)(rounded - ((uint64)1 << 15));
      } else {
        projection[j] = (int16)(INT16_MIN_VAL + (int16)rounded);
      }
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_projection_extrapolate_u16(BProjectionVariant variant, const uint16 *history, const BProjectionSeries *series, uint32 series_count,
                                             uint32 required_projection, uint16 *out_projection) {
  uint32 i;
  uint32 j;

  NEXUS_PROGRAM_PRECONDITION(history != NULL, "history must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(series != NULL, "series must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_projection != NULL, "out_projection must not be NULL");

  if (variant != BPV_AVERAGE_CHANGE) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT, "unsupported projection variant %d", (int)variant);
  }

  if (series_count == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_SERIES, "%s", "series_count must be positive");
  }

  if (required_projection == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_PERIODS, "%s", "required_projection must be positive");
  }

  if ((uint64)series_count * required_projection > (uint64)((size_t)-1) / sizeof(uint16)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE, "%s", "projection output exceeds the addressable size");
  }

  /* Validate the entire batch before writing any output. */
  for (i = 0; i < series_count; i++) {
    if (series[i].history_size == 0) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY, "series %u has an empty history", (unsigned int)i);
    }
  }

  for (i = 0; i < series_count; i++) {
    const uint16 *samples      = &history[series[i].history_start_offset];
    uint16       *projection   = &out_projection[(size_t)i * required_projection];
    uint32        history_size = series[i].history_size;
    uint64        first_value  = (uint64)(uint16)samples[0];
    uint64        value        = (uint64)(uint16)samples[history_size - 1];
    uint64        maximum      = UINT16_MAX_VAL;
    uint64        denominator;
    uint64        delta;
    uint64        whole_step;
    uint64        fractional_step;
    uint64        remainder;
    boolean       ascending;

    if (history_size == 1 || first_value == value) {
      for (j = 0; j < required_projection; j++) {
        projection[j] = samples[history_size - 1];
      }

      continue;
    }

    /* Ordered unsigned coordinates retain every integer bit, including at signed limits. */
    ascending       = value > first_value;
    delta           = ascending ? value - first_value : first_value - value;
    denominator     = history_size - 1;
    whole_step      = delta / denominator;
    fractional_step = delta % denominator;
    remainder       = 0;

    for (j = 0; j < required_projection; j++) {
      uint64 step = whole_step;
      uint64 rounded;

      remainder += fractional_step;

      if (remainder >= denominator) {
        remainder -= denominator;
        step++;
      }

      if (ascending) {
        if (step > maximum - value) {
          for (; j < required_projection; j++) {
            projection[j] = UINT16_MAX_VAL;
          }

          break;
        }

        value += step;
        rounded = value;

        if (rounded < maximum && (remainder * 2 >= denominator)) {
          rounded++;
        }
      } else {
        if (step > value) {
          for (; j < required_projection; j++) {
            projection[j] = 0;
          }

          break;
        }

        value -= step;
        rounded = value;

        if (rounded > 0 && (remainder * 2 > denominator)) {
          rounded--;
        }
      }

      projection[j] = (uint16)rounded;
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_projection_extrapolate_i32(BProjectionVariant variant, const int32 *history, const BProjectionSeries *series, uint32 series_count,
                                             uint32 required_projection, int32 *out_projection) {
  uint32 i;
  uint32 j;

  NEXUS_PROGRAM_PRECONDITION(history != NULL, "history must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(series != NULL, "series must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_projection != NULL, "out_projection must not be NULL");

  if (variant != BPV_AVERAGE_CHANGE) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT, "unsupported projection variant %d", (int)variant);
  }

  if (series_count == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_SERIES, "%s", "series_count must be positive");
  }

  if (required_projection == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_PERIODS, "%s", "required_projection must be positive");
  }

  if ((uint64)series_count * required_projection > (uint64)((size_t)-1) / sizeof(int32)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE, "%s", "projection output exceeds the addressable size");
  }

  /* Validate the entire batch before writing any output. */
  for (i = 0; i < series_count; i++) {
    if (series[i].history_size == 0) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY, "series %u has an empty history", (unsigned int)i);
    }
  }

  for (i = 0; i < series_count; i++) {
    const int32 *samples      = &history[series[i].history_start_offset];
    int32       *projection   = &out_projection[(size_t)i * required_projection];
    uint32       history_size = series[i].history_size;
    uint64       first_value  = ((uint64)(uint32)samples[0]) ^ ((uint64)1 << 31);
    uint64       value        = ((uint64)(uint32)samples[history_size - 1]) ^ ((uint64)1 << 31);
    uint64       maximum      = UINT32_MAX_VAL;
    uint64       denominator;
    uint64       delta;
    uint64       whole_step;
    uint64       fractional_step;
    uint64       remainder;
    boolean      ascending;

    if (history_size == 1 || first_value == value) {
      for (j = 0; j < required_projection; j++) {
        projection[j] = samples[history_size - 1];
      }

      continue;
    }

    /* Ordered unsigned coordinates retain every integer bit, including at signed limits. */
    ascending       = value > first_value;
    delta           = ascending ? value - first_value : first_value - value;
    denominator     = history_size - 1;
    whole_step      = delta / denominator;
    fractional_step = delta % denominator;
    remainder       = 0;

    for (j = 0; j < required_projection; j++) {
      uint64 step = whole_step;
      uint64 rounded;

      remainder += fractional_step;

      if (remainder >= denominator) {
        remainder -= denominator;
        step++;
      }

      if (ascending) {
        if (step > maximum - value) {
          for (; j < required_projection; j++) {
            projection[j] = INT32_MAX_VAL;
          }

          break;
        }

        value += step;
        rounded = value;

        if (rounded < maximum && ((remainder * 2 > denominator) || (remainder * 2 == denominator && value >= ((uint64)1 << 31)))) {
          rounded++;
        }
      } else {
        if (step > value) {
          for (; j < required_projection; j++) {
            projection[j] = INT32_MIN_VAL;
          }

          break;
        }

        value -= step;
        rounded = value;

        if (rounded > 0 && ((remainder * 2 > denominator) || (remainder * 2 == denominator && value <= ((uint64)1 << 31)))) {
          rounded--;
        }
      }

      if (rounded >= ((uint64)1 << 31)) {
        projection[j] = (int32)(rounded - ((uint64)1 << 31));
      } else {
        projection[j] = (int32)(INT32_MIN_VAL + (int32)rounded);
      }
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_projection_extrapolate_u32(BProjectionVariant variant, const uint32 *history, const BProjectionSeries *series, uint32 series_count,
                                             uint32 required_projection, uint32 *out_projection) {
  uint32 i;
  uint32 j;

  NEXUS_PROGRAM_PRECONDITION(history != NULL, "history must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(series != NULL, "series must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_projection != NULL, "out_projection must not be NULL");

  if (variant != BPV_AVERAGE_CHANGE) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT, "unsupported projection variant %d", (int)variant);
  }

  if (series_count == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_SERIES, "%s", "series_count must be positive");
  }

  if (required_projection == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_PERIODS, "%s", "required_projection must be positive");
  }

  if ((uint64)series_count * required_projection > (uint64)((size_t)-1) / sizeof(uint32)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE, "%s", "projection output exceeds the addressable size");
  }

  /* Validate the entire batch before writing any output. */
  for (i = 0; i < series_count; i++) {
    if (series[i].history_size == 0) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY, "series %u has an empty history", (unsigned int)i);
    }
  }

  for (i = 0; i < series_count; i++) {
    const uint32 *samples      = &history[series[i].history_start_offset];
    uint32       *projection   = &out_projection[(size_t)i * required_projection];
    uint32        history_size = series[i].history_size;
    uint64        first_value  = (uint64)(uint32)samples[0];
    uint64        value        = (uint64)(uint32)samples[history_size - 1];
    uint64        maximum      = UINT32_MAX_VAL;
    uint64        denominator;
    uint64        delta;
    uint64        whole_step;
    uint64        fractional_step;
    uint64        remainder;
    boolean       ascending;

    if (history_size == 1 || first_value == value) {
      for (j = 0; j < required_projection; j++) {
        projection[j] = samples[history_size - 1];
      }

      continue;
    }

    /* Ordered unsigned coordinates retain every integer bit, including at signed limits. */
    ascending       = value > first_value;
    delta           = ascending ? value - first_value : first_value - value;
    denominator     = history_size - 1;
    whole_step      = delta / denominator;
    fractional_step = delta % denominator;
    remainder       = 0;

    for (j = 0; j < required_projection; j++) {
      uint64 step = whole_step;
      uint64 rounded;

      remainder += fractional_step;

      if (remainder >= denominator) {
        remainder -= denominator;
        step++;
      }

      if (ascending) {
        if (step > maximum - value) {
          for (; j < required_projection; j++) {
            projection[j] = UINT32_MAX_VAL;
          }

          break;
        }

        value += step;
        rounded = value;

        if (rounded < maximum && (remainder * 2 >= denominator)) {
          rounded++;
        }
      } else {
        if (step > value) {
          for (; j < required_projection; j++) {
            projection[j] = 0;
          }

          break;
        }

        value -= step;
        rounded = value;

        if (rounded > 0 && (remainder * 2 > denominator)) {
          rounded--;
        }
      }

      projection[j] = (uint32)rounded;
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_projection_extrapolate_i64(BProjectionVariant variant, const int64 *history, const BProjectionSeries *series, uint32 series_count,
                                             uint32 required_projection, int64 *out_projection) {
  uint32 i;
  uint32 j;

  NEXUS_PROGRAM_PRECONDITION(history != NULL, "history must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(series != NULL, "series must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_projection != NULL, "out_projection must not be NULL");

  if (variant != BPV_AVERAGE_CHANGE) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT, "unsupported projection variant %d", (int)variant);
  }

  if (series_count == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_SERIES, "%s", "series_count must be positive");
  }

  if (required_projection == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_PERIODS, "%s", "required_projection must be positive");
  }

  if ((uint64)series_count * required_projection > (uint64)((size_t)-1) / sizeof(int64)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE, "%s", "projection output exceeds the addressable size");
  }

  /* Validate the entire batch before writing any output. */
  for (i = 0; i < series_count; i++) {
    if (series[i].history_size == 0) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY, "series %u has an empty history", (unsigned int)i);
    }
  }

  for (i = 0; i < series_count; i++) {
    const int64 *samples      = &history[series[i].history_start_offset];
    int64       *projection   = &out_projection[(size_t)i * required_projection];
    uint32       history_size = series[i].history_size;
    uint64       first_value  = ((uint64)samples[0]) ^ ((uint64)1 << 63);
    uint64       value        = ((uint64)samples[history_size - 1]) ^ ((uint64)1 << 63);
    uint64       maximum      = UINT64_MAX_VAL;
    uint64       denominator;
    uint64       delta;
    uint64       whole_step;
    uint64       fractional_step;
    uint64       remainder;
    boolean      ascending;

    if (history_size == 1 || first_value == value) {
      for (j = 0; j < required_projection; j++) {
        projection[j] = samples[history_size - 1];
      }

      continue;
    }

    /* Ordered unsigned coordinates retain every integer bit, including at signed limits. */
    ascending       = value > first_value;
    delta           = ascending ? value - first_value : first_value - value;
    denominator     = history_size - 1;
    whole_step      = delta / denominator;
    fractional_step = delta % denominator;
    remainder       = 0;

    for (j = 0; j < required_projection; j++) {
      uint64 step = whole_step;
      uint64 rounded;

      remainder += fractional_step;

      if (remainder >= denominator) {
        remainder -= denominator;
        step++;
      }

      if (ascending) {
        if (step > maximum - value) {
          for (; j < required_projection; j++) {
            projection[j] = INT64_MAX_VAL;
          }

          break;
        }

        value += step;
        rounded = value;

        if (rounded < maximum && ((remainder * 2 > denominator) || (remainder * 2 == denominator && value >= ((uint64)1 << 63)))) {
          rounded++;
        }
      } else {
        if (step > value) {
          for (; j < required_projection; j++) {
            projection[j] = INT64_MIN_VAL;
          }

          break;
        }

        value -= step;
        rounded = value;

        if (rounded > 0 && ((remainder * 2 > denominator) || (remainder * 2 == denominator && value <= ((uint64)1 << 63)))) {
          rounded--;
        }
      }

      if (rounded >= ((uint64)1 << 63)) {
        projection[j] = (int64)(rounded - ((uint64)1 << 63));
      } else {
        projection[j] = INT64_MIN_VAL + (int64)rounded;
      }
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_projection_extrapolate_u64(BProjectionVariant variant, const uint64 *history, const BProjectionSeries *series, uint32 series_count,
                                             uint32 required_projection, uint64 *out_projection) {
  uint32 i;
  uint32 j;

  NEXUS_PROGRAM_PRECONDITION(history != NULL, "history must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(series != NULL, "series must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_projection != NULL, "out_projection must not be NULL");

  if (variant != BPV_AVERAGE_CHANGE) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT, "unsupported projection variant %d", (int)variant);
  }

  if (series_count == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_SERIES, "%s", "series_count must be positive");
  }

  if (required_projection == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_PERIODS, "%s", "required_projection must be positive");
  }

  if ((uint64)series_count * required_projection > (uint64)((size_t)-1) / sizeof(uint64)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE, "%s", "projection output exceeds the addressable size");
  }

  /* Validate the entire batch before writing any output. */
  for (i = 0; i < series_count; i++) {
    if (series[i].history_size == 0) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY, "series %u has an empty history", (unsigned int)i);
    }
  }

  for (i = 0; i < series_count; i++) {
    const uint64 *samples      = &history[series[i].history_start_offset];
    uint64       *projection   = &out_projection[(size_t)i * required_projection];
    uint32        history_size = series[i].history_size;
    uint64        first_value  = samples[0];
    uint64        value        = samples[history_size - 1];
    uint64        maximum      = UINT64_MAX_VAL;
    uint64        denominator;
    uint64        delta;
    uint64        whole_step;
    uint64        fractional_step;
    uint64        remainder;
    boolean       ascending;

    if (history_size == 1 || first_value == value) {
      for (j = 0; j < required_projection; j++) {
        projection[j] = samples[history_size - 1];
      }

      continue;
    }

    /* Ordered unsigned coordinates retain every integer bit, including at signed limits. */
    ascending       = value > first_value;
    delta           = ascending ? value - first_value : first_value - value;
    denominator     = history_size - 1;
    whole_step      = delta / denominator;
    fractional_step = delta % denominator;
    remainder       = 0;

    for (j = 0; j < required_projection; j++) {
      uint64 step = whole_step;
      uint64 rounded;

      remainder += fractional_step;

      if (remainder >= denominator) {
        remainder -= denominator;
        step++;
      }

      if (ascending) {
        if (step > maximum - value) {
          for (; j < required_projection; j++) {
            projection[j] = UINT64_MAX_VAL;
          }

          break;
        }

        value += step;
        rounded = value;

        if (rounded < maximum && (remainder * 2 >= denominator)) {
          rounded++;
        }
      } else {
        if (step > value) {
          for (; j < required_projection; j++) {
            projection[j] = 0;
          }

          break;
        }

        value -= step;
        rounded = value;

        if (rounded > 0 && (remainder * 2 > denominator)) {
          rounded--;
        }
      }

      projection[j] = rounded;
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_projection_extrapolate_u128(BProjectionVariant variant, const uint128 *history, const BProjectionSeries *series,
                                              uint32 series_count, uint32 required_projection, uint128 *out_projection) {
  uint32 i;
  uint32 j;

  NEXUS_PROGRAM_PRECONDITION(history != NULL, "history must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(series != NULL, "series must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_projection != NULL, "out_projection must not be NULL");

  if (variant != BPV_AVERAGE_CHANGE) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT, "unsupported projection variant %d", (int)variant);
  }

  if (series_count == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_SERIES, "%s", "series_count must be positive");
  }

  if (required_projection == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_PERIODS, "%s", "required_projection must be positive");
  }

  if ((uint64)series_count * required_projection > (uint64)((size_t)-1) / sizeof(uint128)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE, "%s", "projection output exceeds the addressable size");
  }

  /* Validate the entire batch before writing any output. */
  for (i = 0; i < series_count; i++) {
    if (series[i].history_size == 0) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY, "series %u has an empty history", (unsigned int)i);
    }
  }

  for (i = 0; i < series_count; i++) {
    const uint128 *samples      = &history[series[i].history_start_offset];
    uint128       *projection   = &out_projection[(size_t)i * required_projection];
    uint32         history_size = series[i].history_size;
    uint128        first_value  = samples[0];
    uint128        value        = samples[history_size - 1];
    uint128        delta;
    uint128        whole_step;
    uint64         denominator;
    uint64         remainder;
    uint64         fractional_step;
    uint32         words[4];
    uint32         quotient[4];
    uint32         word_index;
    boolean        ascending;

    if (history_size == 1 || (first_value.hi == value.hi && first_value.lo == value.lo)) {
      for (j = 0; j < required_projection; j++) {
        projection[j] = value;
      }

      continue;
    }

    ascending = value.hi > first_value.hi || (value.hi == first_value.hi && value.lo > first_value.lo);

    if (ascending) {
      delta.lo = value.lo - first_value.lo;
      delta.hi = value.hi - first_value.hi - (value.lo < first_value.lo);
    } else {
      delta.lo = first_value.lo - value.lo;
      delta.hi = first_value.hi - value.hi - (first_value.lo < value.lo);
    }

    denominator = history_size - 1;
    words[0]    = (uint32)delta.lo;
    words[1]    = (uint32)(delta.lo >> 32);
    words[2]    = (uint32)delta.hi;
    words[3]    = (uint32)(delta.hi >> 32);
    remainder   = 0;

    /* Four-word division by a uint32 denominator needs only uint64 intermediates. */
    for (word_index = 4; word_index > 0; word_index--) {
      uint64 partial = (remainder << 32) | words[word_index - 1];

      quotient[word_index - 1] = (uint32)(partial / denominator);
      remainder                = partial % denominator;
    }

    whole_step.lo   = (uint64)quotient[0] | ((uint64)quotient[1] << 32);
    whole_step.hi   = (uint64)quotient[2] | ((uint64)quotient[3] << 32);
    fractional_step = remainder;
    remainder       = 0;

    for (j = 0; j < required_projection; j++) {
      uint128 step = whole_step;
      uint128 rounded;
      uint128 distance;
      uint64  previous_low;

      remainder += fractional_step;

      if (remainder >= denominator) {
        remainder -= denominator;
        step.lo++;

        if (step.lo == 0) {
          step.hi++;
        }
      }

      if (ascending) {
        distance.lo = ~value.lo;
        distance.hi = ~value.hi;
      } else {
        distance = value;
      }

      if (step.hi > distance.hi || (step.hi == distance.hi && step.lo > distance.lo)) {
        uint128 limit;

        limit.lo = ascending ? UINT64_MAX_VAL : 0;
        limit.hi = ascending ? UINT64_MAX_VAL : 0;

        for (; j < required_projection; j++) {
          projection[j] = limit;
        }

        break;
      }

      previous_low = value.lo;

      if (ascending) {
        value.lo += step.lo;
        value.hi += step.hi + (value.lo < previous_low);
        rounded = value;

        if (remainder * 2 >= denominator && (rounded.hi != UINT64_MAX_VAL || rounded.lo != UINT64_MAX_VAL)) {
          rounded.lo++;

          if (rounded.lo == 0) {
            rounded.hi++;
          }
        }
      } else {
        value.lo -= step.lo;
        value.hi -= step.hi + (previous_low < step.lo);
        rounded = value;

        if (remainder * 2 > denominator && (rounded.hi != 0 || rounded.lo != 0)) {
          rounded.lo--;

          if (rounded.lo == UINT64_MAX_VAL) {
            rounded.hi--;
          }
        }
      }

      projection[j] = rounded;
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_projection_extrapolate_f32(BProjectionVariant variant, const real32 *history, const BProjectionSeries *series, uint32 series_count,
                                             uint32 required_projection, real32 *out_projection) {
  uint32 i;
  uint32 j;

  NEXUS_PROGRAM_PRECONDITION(history != NULL, "history must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(series != NULL, "series must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_projection != NULL, "out_projection must not be NULL");

  if (variant != BPV_AVERAGE_CHANGE) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT, "unsupported projection variant %d", (int)variant);
  }

  if (series_count == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_SERIES, "%s", "series_count must be positive");
  }

  if (required_projection == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_PERIODS, "%s", "required_projection must be positive");
  }

  if ((uint64)series_count * required_projection > (uint64)((size_t)-1) / sizeof(real32)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE, "%s", "projection output exceeds the addressable size");
  }

  /* Validate the entire batch before writing any output. */
  for (i = 0; i < series_count; i++) {
    if (series[i].history_size == 0) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY, "series %u has an empty history", (unsigned int)i);
    }

    {
      const real32 *samples     = &history[series[i].history_start_offset];
      real32        first_value = samples[0];
      real32        last_value  = samples[series[i].history_size - 1];

      if (!(first_value >= -REAL32_MAX_VAL && first_value <= REAL32_MAX_VAL && last_value >= -REAL32_MAX_VAL && last_value <= REAL32_MAX_VAL)) {
        return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_NONFINITE_HISTORY, "series %u has a non-finite endpoint", (unsigned int)i);
      }
    }
  }

  for (i = 0; i < series_count; i++) {
    const real32 *samples      = &history[series[i].history_start_offset];
    real32       *projection   = &out_projection[(size_t)i * required_projection];
    uint32        history_size = series[i].history_size;
    real64        first_value  = samples[0];
    real64        last_value   = samples[history_size - 1];
    real64        average_change;
    real64        denominator;

    if (history_size == 1 || first_value == last_value) {
      for (j = 0; j < required_projection; j++) {
        projection[j] = samples[history_size - 1];
      }

      continue;
    }

    denominator = history_size - 1;

    /* Divide opposite-signed endpoints first to avoid an overflowing difference. */
    if ((first_value < 0) != (last_value < 0)) {
      average_change = (last_value / denominator) - (first_value / denominator);
    } else {
      average_change = (last_value - first_value) / denominator;
    }

    for (j = 0; j < required_projection; j++) {
      real64 projected_value;

      /* FMA retains cancellation when the separate product would overflow. */
      projected_value = blaze_numerics_fmaf64(average_change, (real64)j + 1.0, last_value);
      projected_value = blaze_numerics_clampf64(projected_value, -(real64)REAL32_MAX_VAL, (real64)REAL32_MAX_VAL);
      projection[j]   = (real32)projected_value;
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}

NexusError *blaze_projection_extrapolate_f64(BProjectionVariant variant, const real64 *history, const BProjectionSeries *series, uint32 series_count,
                                             uint32 required_projection, real64 *out_projection) {
  uint32 i;
  uint32 j;

  NEXUS_PROGRAM_PRECONDITION(history != NULL, "history must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(series != NULL, "series must not be NULL");
  NEXUS_PROGRAM_PRECONDITION(out_projection != NULL, "out_projection must not be NULL");

  if (variant != BPV_AVERAGE_CHANGE) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_UNSUPPORTED_VARIANT, "unsupported projection variant %d", (int)variant);
  }

  if (series_count == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_SERIES, "%s", "series_count must be positive");
  }

  if (required_projection == 0) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_ZERO_PERIODS, "%s", "required_projection must be positive");
  }

  if ((uint64)series_count * required_projection > (uint64)((size_t)-1) / sizeof(real64)) {
    return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_OUTPUT_TOO_LARGE, "%s", "projection output exceeds the addressable size");
  }

  /* Validate the entire batch before writing any output. */
  for (i = 0; i < series_count; i++) {
    if (series[i].history_size == 0) {
      return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_EMPTY_HISTORY, "series %u has an empty history", (unsigned int)i);
    }

    {
      const real64 *samples     = &history[series[i].history_start_offset];
      real64        first_value = samples[0];
      real64        last_value  = samples[series[i].history_size - 1];

      if (!(first_value >= -REAL64_MAX_VAL && first_value <= REAL64_MAX_VAL && last_value >= -REAL64_MAX_VAL && last_value <= REAL64_MAX_VAL)) {
        return NEXUS_PROGRAM_ERROR_FAILURE(GLOBAL_BLAZE_ERROR_PROJECTION_NONFINITE_HISTORY, "series %u has a non-finite endpoint", (unsigned int)i);
      }
    }
  }

  for (i = 0; i < series_count; i++) {
    const real64 *samples      = &history[series[i].history_start_offset];
    real64       *projection   = &out_projection[(size_t)i * required_projection];
    uint32        history_size = series[i].history_size;
    real64        first_value  = samples[0];
    real64        last_value   = samples[history_size - 1];
    real64        average_change;
    real64        denominator;

    if (history_size == 1 || first_value == last_value) {
      for (j = 0; j < required_projection; j++) {
        projection[j] = samples[history_size - 1];
      }

      continue;
    }

    denominator = history_size - 1;

    /* Divide opposite-signed endpoints first to avoid an overflowing difference. */
    if ((first_value < 0) != (last_value < 0)) {
      average_change = (last_value / denominator) - (first_value / denominator);
    } else {
      average_change = (last_value - first_value) / denominator;
    }

    for (j = 0; j < required_projection; j++) {
      real64 projected_value;

      /* FMA retains cancellation when the separate product would overflow. */
      projected_value = blaze_numerics_fmaf64(average_change, (real64)j + 1.0, last_value);
      projected_value = blaze_numerics_clampf64(projected_value, -(real64)REAL64_MAX_VAL, (real64)REAL64_MAX_VAL);
      projection[j]   = projected_value;
    }
  }

  return NEXUS_PROGRAM_ERROR_SUCCESS();
}
