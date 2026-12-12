#include <nexus.h>

#include <blaze.h>

#include "../blaze_exact.h"
#include "./b_internal.h"

/* The words any operation needs per limb of its numbers, and on top of that. */
#define B_EXACT_WORDS_PER_LIMB 48U
#define B_EXACT_WORDS_FIXED    512U

BMathStatus blaze_exact_workspace_count_get(size_t limbs, size_t *out_count) {
  NEXUS_PROGRAM_PRECONDITION(out_count != NULL, "%s", "count output must not be NULL");

  if (limbs > (~(size_t)0 - B_EXACT_WORDS_FIXED) / B_EXACT_WORDS_PER_LIMB) {
    return BMS_LIMIT;
  }

  *out_count = (limbs * B_EXACT_WORDS_PER_LIMB) + B_EXACT_WORDS_FIXED;

  return BMS_SUCCESS;
}

boolean blaze_exact_workspace_validate(size_t limbs, size_t workspace_count) {
  size_t needed;

  return (boolean)(blaze_exact_workspace_count_get(limbs, &needed) == BMS_SUCCESS && workspace_count >= needed);
}
