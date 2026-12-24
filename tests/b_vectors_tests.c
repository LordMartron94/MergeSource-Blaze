#include <nexus.h>

#include <setjmp.h>
#include <stdio.h>

#include "../blaze.h"

#define BLAZE_TEST_REQUIRE(condition)                                                                                                                \
  do {                                                                                                                                               \
    if (!(condition)) {                                                                                                                              \
      (void)fprintf(stderr, "Blaze vector test failed at line %d: %s\n", __LINE__, #condition);                                                      \
      return 1;                                                                                                                                      \
    }                                                                                                                                                \
  } while (0)

/* The same public contract must hold independently for every component type. */
#define BLAZE_TEST_VECTOR2(type, prefix)                                                                                                             \
  do {                                                                                                                                               \
    type left;                                                                                                                                       \
    type right;                                                                                                                                      \
    type result;                                                                                                                                     \
    left  = prefix##_make(6, 12);                                                                                                                    \
    right = prefix##_make(3, 4);                                                                                                                     \
    BLAZE_TEST_REQUIRE(left.x == 6 && left.y == 12);                                                                                                 \
    result = prefix##_add(left, right);                                                                                                              \
    BLAZE_TEST_REQUIRE(result.x == 9 && result.y == 16);                                                                                             \
    result = prefix##_subtract(left, right);                                                                                                         \
    BLAZE_TEST_REQUIRE(result.x == 3 && result.y == 8);                                                                                              \
    result = prefix##_multiply(left, right);                                                                                                         \
    BLAZE_TEST_REQUIRE(result.x == 18 && result.y == 48);                                                                                            \
    result = prefix##_divide(left, right);                                                                                                           \
    BLAZE_TEST_REQUIRE(result.x == 2 && result.y == 3);                                                                                              \
    result = prefix##_add_scalar(left, 2);                                                                                                           \
    BLAZE_TEST_REQUIRE(result.x == 8 && result.y == 14);                                                                                             \
    result = prefix##_subtract_scalar(left, 2);                                                                                                      \
    BLAZE_TEST_REQUIRE(result.x == 4 && result.y == 10);                                                                                             \
    result = prefix##_multiply_scalar(left, 2);                                                                                                      \
    BLAZE_TEST_REQUIRE(result.x == 12 && result.y == 24);                                                                                            \
    result = prefix##_divide_scalar(left, 2);                                                                                                        \
    BLAZE_TEST_REQUIRE(result.x == 3 && result.y == 6);                                                                                              \
    BLAZE_TEST_REQUIRE(prefix##_dot(left, right) == 66);                                                                                             \
    BLAZE_TEST_REQUIRE(prefix##_dot(right, right) == 25);                                                                                            \
    BLAZE_TEST_REQUIRE(prefix##_dot(left, right) == prefix##_dot(right, left));                                                                      \
    BLAZE_TEST_REQUIRE(prefix##_dot(prefix##_make(1, 0), prefix##_make(0, 1)) == 0);                                                                 \
    BLAZE_TEST_REQUIRE(prefix##_dot(left, prefix##_make(0, 0)) == 0);                                                                                \
    BLAZE_TEST_REQUIRE(prefix##_magnitude(right) == 5);                                                                                              \
    BLAZE_TEST_REQUIRE(prefix##_magnitude(prefix##_make(0, 0)) == 0);                                                                                \
    BLAZE_TEST_REQUIRE(left.x == 6 && left.y == 12);                                                                                                 \
  } while (0)

#define BLAZE_TEST_VECTOR3(type, prefix)                                                                                                             \
  do {                                                                                                                                               \
    type left;                                                                                                                                       \
    type right;                                                                                                                                      \
    type result;                                                                                                                                     \
    left  = prefix##_make(6, 12, 16);                                                                                                                \
    right = prefix##_make(3, 4, 2);                                                                                                                  \
    BLAZE_TEST_REQUIRE(left.x == 6 && left.y == 12 && left.z == 16);                                                                                 \
    result = prefix##_add(left, right);                                                                                                              \
    BLAZE_TEST_REQUIRE(result.x == 9 && result.y == 16 && result.z == 18);                                                                           \
    result = prefix##_subtract(left, right);                                                                                                         \
    BLAZE_TEST_REQUIRE(result.x == 3 && result.y == 8 && result.z == 14);                                                                            \
    result = prefix##_multiply(left, right);                                                                                                         \
    BLAZE_TEST_REQUIRE(result.x == 18 && result.y == 48 && result.z == 32);                                                                          \
    result = prefix##_divide(left, right);                                                                                                           \
    BLAZE_TEST_REQUIRE(result.x == 2 && result.y == 3 && result.z == 8);                                                                             \
    result = prefix##_add_scalar(left, 2);                                                                                                           \
    BLAZE_TEST_REQUIRE(result.x == 8 && result.y == 14 && result.z == 18);                                                                           \
    result = prefix##_subtract_scalar(left, 2);                                                                                                      \
    BLAZE_TEST_REQUIRE(result.x == 4 && result.y == 10 && result.z == 14);                                                                           \
    result = prefix##_multiply_scalar(left, 2);                                                                                                      \
    BLAZE_TEST_REQUIRE(result.x == 12 && result.y == 24 && result.z == 32);                                                                          \
    result = prefix##_divide_scalar(left, 2);                                                                                                        \
    BLAZE_TEST_REQUIRE(result.x == 3 && result.y == 6 && result.z == 8);                                                                             \
    BLAZE_TEST_REQUIRE(prefix##_dot(left, right) == 98);                                                                                             \
    BLAZE_TEST_REQUIRE(prefix##_dot(right, right) == 29);                                                                                            \
    BLAZE_TEST_REQUIRE(prefix##_dot(left, right) == prefix##_dot(right, left));                                                                      \
    BLAZE_TEST_REQUIRE(prefix##_dot(prefix##_make(1, 2, 0), prefix##_make(0, 0, 3)) == 0);                                                           \
    BLAZE_TEST_REQUIRE(prefix##_dot(left, prefix##_make(0, 0, 0)) == 0);                                                                             \
    BLAZE_TEST_REQUIRE(prefix##_magnitude(prefix##_make(2, 3, 6)) == 7);                                                                             \
    BLAZE_TEST_REQUIRE(prefix##_magnitude(prefix##_make(0, 0, 0)) == 0);                                                                             \
    BLAZE_TEST_REQUIRE(left.x == 6 && left.y == 12 && left.z == 16);                                                                                 \
  } while (0)

#if NEXUS_DEVELOPER_MODE
#  define BLAZE_TEST_PRECONDITION(expression)                                                                                                        \
    do {                                                                                                                                             \
      jmp_buf recovery_point;                                                                                                                        \
      if (setjmp(recovery_point) == 0) {                                                                                                             \
        nexus_program_recovery_arm(&recovery_point);                                                                                                 \
        (void)(expression);                                                                                                                          \
        nexus_program_recovery_disarm();                                                                                                             \
        BLAZE_TEST_REQUIRE(FALSE);                                                                                                                   \
      } else {                                                                                                                                       \
        BLAZE_TEST_REQUIRE(nexus_program_recovery_last_error_get()->code == GLOBAL_NEXUS_PRECONDITION_VIOLATION);                                    \
      }                                                                                                                                              \
    } while (0)
#endif

/* The 64-bit limits from casts: the constant macros use long long literals, which C89 lacks. */
#define B_TEST_UINT64_MAX (~(uint64)0U)
#define B_TEST_INT64_MAX  ((int64)(B_TEST_UINT64_MAX >> 1U))
#define B_TEST_INT64_MIN  (-B_TEST_INT64_MAX - 1)

/* Every pair of the 8-bit types against arithmetic wide enough to hold any of their sums. */
static int blaze_test_add_checked_8(void) {
  int32 left;
  int32 right;

  for (left = INT8_MIN_VAL; left <= INT8_MAX_VAL; left++) {
    for (right = INT8_MIN_VAL; right <= INT8_MAX_VAL; right++) {
      const int32   wide = left + right;
      const boolean fits = wide >= INT8_MIN_VAL && wide <= INT8_MAX_VAL ? TRUE : FALSE;
      int8          sum  = 0;

      BLAZE_TEST_REQUIRE(blaze_numerics_add_checkedi8((int8)left, (int8)right, &sum) == fits);
      BLAZE_TEST_REQUIRE(sum == (fits ? wide : 0));
    }
  }

  for (left = 0; left <= UINT8_MAX_VAL; left++) {
    for (right = 0; right <= UINT8_MAX_VAL; right++) {
      const int32   wide = left + right;
      const boolean fits = wide <= UINT8_MAX_VAL ? TRUE : FALSE;
      uint8         sum  = 0U;

      BLAZE_TEST_REQUIRE(blaze_numerics_add_checkedu8((uint8)left, (uint8)right, &sum) == fits);
      BLAZE_TEST_REQUIRE(sum == (fits ? wide : 0));
    }
  }

  return 0;
}

/* Every 8-bit value and signed step against arithmetic wide enough to hold any of their sums. */
static int blaze_test_add_signed_checked_8(void) {
  int32 value;
  int32 offset;

  for (value = 0; value <= UINT8_MAX_VAL; value++) {
    for (offset = INT8_MIN_VAL; offset <= INT8_MAX_VAL; offset++) {
      const int32   wide = value + offset;
      const boolean fits = wide >= 0 && wide <= UINT8_MAX_VAL ? TRUE : FALSE;
      uint8         sum  = 0U;

      BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu8((uint8)value, (int8)offset, &sum) == fits);
      BLAZE_TEST_REQUIRE(sum == (fits ? wide : 0));
    }
  }

  return 0;
}

static int blaze_test_add_checked_2(void) {
  {
    BVector2i8 sum = blaze_vector2i8_make(7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector2i8_add_checked(blaze_vector2i8_make(INT8_MAX_VAL - 1, INT8_MAX_VAL - 1), blaze_vector2i8_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT8_MAX_VAL && sum.y == INT8_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector2i8_add_checked(blaze_vector2i8_make(INT8_MAX_VAL, 1), blaze_vector2i8_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2i8_add_checked(blaze_vector2i8_make(1, INT8_MAX_VAL), blaze_vector2i8_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2i8_add_checked(blaze_vector2i8_make(INT8_MIN_VAL, 1), blaze_vector2i8_make(-1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2i8_add_checked(blaze_vector2i8_make(1, INT8_MIN_VAL), blaze_vector2i8_make(-1, -1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT8_MAX_VAL && sum.y == INT8_MAX_VAL);
  }

  {
    BVector2i16 sum = blaze_vector2i16_make(7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector2i16_add_checked(blaze_vector2i16_make(INT16_MAX_VAL - 1, INT16_MAX_VAL - 1), blaze_vector2i16_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT16_MAX_VAL && sum.y == INT16_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector2i16_add_checked(blaze_vector2i16_make(INT16_MAX_VAL, 1), blaze_vector2i16_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2i16_add_checked(blaze_vector2i16_make(1, INT16_MAX_VAL), blaze_vector2i16_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2i16_add_checked(blaze_vector2i16_make(INT16_MIN_VAL, 1), blaze_vector2i16_make(-1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2i16_add_checked(blaze_vector2i16_make(1, INT16_MIN_VAL), blaze_vector2i16_make(-1, -1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT16_MAX_VAL && sum.y == INT16_MAX_VAL);
  }

  {
    BVector2i32 sum = blaze_vector2i32_make(7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector2i32_add_checked(blaze_vector2i32_make(INT32_MAX_VAL - 1, INT32_MAX_VAL - 1), blaze_vector2i32_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT32_MAX_VAL && sum.y == INT32_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector2i32_add_checked(blaze_vector2i32_make(INT32_MAX_VAL, 1), blaze_vector2i32_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2i32_add_checked(blaze_vector2i32_make(1, INT32_MAX_VAL), blaze_vector2i32_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2i32_add_checked(blaze_vector2i32_make(INT32_MIN_VAL, 1), blaze_vector2i32_make(-1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2i32_add_checked(blaze_vector2i32_make(1, INT32_MIN_VAL), blaze_vector2i32_make(-1, -1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT32_MAX_VAL && sum.y == INT32_MAX_VAL);
  }

  {
    BVector2i64 sum = blaze_vector2i64_make(7, 7);

    BLAZE_TEST_REQUIRE(
        blaze_vector2i64_add_checked(blaze_vector2i64_make(B_TEST_INT64_MAX - 1, B_TEST_INT64_MAX - 1), blaze_vector2i64_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == B_TEST_INT64_MAX && sum.y == B_TEST_INT64_MAX);
    BLAZE_TEST_REQUIRE(!blaze_vector2i64_add_checked(blaze_vector2i64_make(B_TEST_INT64_MAX, 1), blaze_vector2i64_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2i64_add_checked(blaze_vector2i64_make(1, B_TEST_INT64_MAX), blaze_vector2i64_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2i64_add_checked(blaze_vector2i64_make(B_TEST_INT64_MIN, 1), blaze_vector2i64_make(-1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2i64_add_checked(blaze_vector2i64_make(1, B_TEST_INT64_MIN), blaze_vector2i64_make(-1, -1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == B_TEST_INT64_MAX && sum.y == B_TEST_INT64_MAX);
  }

  {
    BVector2u8 sum = blaze_vector2u8_make(7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector2u8_add_checked(blaze_vector2u8_make(UINT8_MAX_VAL - 1, UINT8_MAX_VAL - 1), blaze_vector2u8_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT8_MAX_VAL && sum.y == UINT8_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector2u8_add_checked(blaze_vector2u8_make(UINT8_MAX_VAL, 1), blaze_vector2u8_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u8_add_checked(blaze_vector2u8_make(1, UINT8_MAX_VAL), blaze_vector2u8_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT8_MAX_VAL && sum.y == UINT8_MAX_VAL);
  }

  {
    BVector2u16 sum = blaze_vector2u16_make(7, 7);

    BLAZE_TEST_REQUIRE(
        blaze_vector2u16_add_checked(blaze_vector2u16_make(UINT16_MAX_VAL - 1, UINT16_MAX_VAL - 1), blaze_vector2u16_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT16_MAX_VAL && sum.y == UINT16_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector2u16_add_checked(blaze_vector2u16_make(UINT16_MAX_VAL, 1), blaze_vector2u16_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u16_add_checked(blaze_vector2u16_make(1, UINT16_MAX_VAL), blaze_vector2u16_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT16_MAX_VAL && sum.y == UINT16_MAX_VAL);
  }

  {
    BVector2u32 sum = blaze_vector2u32_make(7, 7);

    BLAZE_TEST_REQUIRE(
        blaze_vector2u32_add_checked(blaze_vector2u32_make(UINT32_MAX_VAL - 1, UINT32_MAX_VAL - 1), blaze_vector2u32_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT32_MAX_VAL && sum.y == UINT32_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector2u32_add_checked(blaze_vector2u32_make(UINT32_MAX_VAL, 1), blaze_vector2u32_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u32_add_checked(blaze_vector2u32_make(1, UINT32_MAX_VAL), blaze_vector2u32_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT32_MAX_VAL && sum.y == UINT32_MAX_VAL);
  }

  {
    BVector2u64 sum = blaze_vector2u64_make(7, 7);

    BLAZE_TEST_REQUIRE(
        blaze_vector2u64_add_checked(blaze_vector2u64_make(B_TEST_UINT64_MAX - 1, B_TEST_UINT64_MAX - 1), blaze_vector2u64_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == B_TEST_UINT64_MAX && sum.y == B_TEST_UINT64_MAX);
    BLAZE_TEST_REQUIRE(!blaze_vector2u64_add_checked(blaze_vector2u64_make(B_TEST_UINT64_MAX, 1), blaze_vector2u64_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u64_add_checked(blaze_vector2u64_make(1, B_TEST_UINT64_MAX), blaze_vector2u64_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == B_TEST_UINT64_MAX && sum.y == B_TEST_UINT64_MAX);
  }

  return 0;
}

static int blaze_test_add_checked_3(void) {
  {
    BVector3i8 sum = blaze_vector3i8_make(7, 7, 7);

    BLAZE_TEST_REQUIRE(
        blaze_vector3i8_add_checked(blaze_vector3i8_make(INT8_MAX_VAL - 1, INT8_MAX_VAL - 1, INT8_MAX_VAL - 1), blaze_vector3i8_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT8_MAX_VAL && sum.y == INT8_MAX_VAL && sum.z == INT8_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector3i8_add_checked(blaze_vector3i8_make(INT8_MAX_VAL, 1, 1), blaze_vector3i8_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i8_add_checked(blaze_vector3i8_make(1, INT8_MAX_VAL, 1), blaze_vector3i8_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i8_add_checked(blaze_vector3i8_make(1, 1, INT8_MAX_VAL), blaze_vector3i8_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i8_add_checked(blaze_vector3i8_make(INT8_MIN_VAL, 1, 1), blaze_vector3i8_make(-1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i8_add_checked(blaze_vector3i8_make(1, INT8_MIN_VAL, 1), blaze_vector3i8_make(-1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i8_add_checked(blaze_vector3i8_make(1, 1, INT8_MIN_VAL), blaze_vector3i8_make(-1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT8_MAX_VAL && sum.y == INT8_MAX_VAL && sum.z == INT8_MAX_VAL);
  }

  {
    BVector3i16 sum = blaze_vector3i16_make(7, 7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector3i16_add_checked(blaze_vector3i16_make(INT16_MAX_VAL - 1, INT16_MAX_VAL - 1, INT16_MAX_VAL - 1),
                                                    blaze_vector3i16_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT16_MAX_VAL && sum.y == INT16_MAX_VAL && sum.z == INT16_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector3i16_add_checked(blaze_vector3i16_make(INT16_MAX_VAL, 1, 1), blaze_vector3i16_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i16_add_checked(blaze_vector3i16_make(1, INT16_MAX_VAL, 1), blaze_vector3i16_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i16_add_checked(blaze_vector3i16_make(1, 1, INT16_MAX_VAL), blaze_vector3i16_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i16_add_checked(blaze_vector3i16_make(INT16_MIN_VAL, 1, 1), blaze_vector3i16_make(-1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i16_add_checked(blaze_vector3i16_make(1, INT16_MIN_VAL, 1), blaze_vector3i16_make(-1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i16_add_checked(blaze_vector3i16_make(1, 1, INT16_MIN_VAL), blaze_vector3i16_make(-1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT16_MAX_VAL && sum.y == INT16_MAX_VAL && sum.z == INT16_MAX_VAL);
  }

  {
    BVector3i32 sum = blaze_vector3i32_make(7, 7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector3i32_add_checked(blaze_vector3i32_make(INT32_MAX_VAL - 1, INT32_MAX_VAL - 1, INT32_MAX_VAL - 1),
                                                    blaze_vector3i32_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT32_MAX_VAL && sum.y == INT32_MAX_VAL && sum.z == INT32_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector3i32_add_checked(blaze_vector3i32_make(INT32_MAX_VAL, 1, 1), blaze_vector3i32_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i32_add_checked(blaze_vector3i32_make(1, INT32_MAX_VAL, 1), blaze_vector3i32_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i32_add_checked(blaze_vector3i32_make(1, 1, INT32_MAX_VAL), blaze_vector3i32_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i32_add_checked(blaze_vector3i32_make(INT32_MIN_VAL, 1, 1), blaze_vector3i32_make(-1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i32_add_checked(blaze_vector3i32_make(1, INT32_MIN_VAL, 1), blaze_vector3i32_make(-1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i32_add_checked(blaze_vector3i32_make(1, 1, INT32_MIN_VAL), blaze_vector3i32_make(-1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT32_MAX_VAL && sum.y == INT32_MAX_VAL && sum.z == INT32_MAX_VAL);
  }

  {
    BVector3i64 sum = blaze_vector3i64_make(7, 7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector3i64_add_checked(blaze_vector3i64_make(B_TEST_INT64_MAX - 1, B_TEST_INT64_MAX - 1, B_TEST_INT64_MAX - 1),
                                                    blaze_vector3i64_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == B_TEST_INT64_MAX && sum.y == B_TEST_INT64_MAX && sum.z == B_TEST_INT64_MAX);
    BLAZE_TEST_REQUIRE(!blaze_vector3i64_add_checked(blaze_vector3i64_make(B_TEST_INT64_MAX, 1, 1), blaze_vector3i64_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i64_add_checked(blaze_vector3i64_make(1, B_TEST_INT64_MAX, 1), blaze_vector3i64_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i64_add_checked(blaze_vector3i64_make(1, 1, B_TEST_INT64_MAX), blaze_vector3i64_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i64_add_checked(blaze_vector3i64_make(B_TEST_INT64_MIN, 1, 1), blaze_vector3i64_make(-1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i64_add_checked(blaze_vector3i64_make(1, B_TEST_INT64_MIN, 1), blaze_vector3i64_make(-1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3i64_add_checked(blaze_vector3i64_make(1, 1, B_TEST_INT64_MIN), blaze_vector3i64_make(-1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == B_TEST_INT64_MAX && sum.y == B_TEST_INT64_MAX && sum.z == B_TEST_INT64_MAX);
  }

  {
    BVector3u8 sum = blaze_vector3u8_make(7, 7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector3u8_add_checked(blaze_vector3u8_make(UINT8_MAX_VAL - 1, UINT8_MAX_VAL - 1, UINT8_MAX_VAL - 1),
                                                   blaze_vector3u8_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT8_MAX_VAL && sum.y == UINT8_MAX_VAL && sum.z == UINT8_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector3u8_add_checked(blaze_vector3u8_make(UINT8_MAX_VAL, 1, 1), blaze_vector3u8_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u8_add_checked(blaze_vector3u8_make(1, UINT8_MAX_VAL, 1), blaze_vector3u8_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u8_add_checked(blaze_vector3u8_make(1, 1, UINT8_MAX_VAL), blaze_vector3u8_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT8_MAX_VAL && sum.y == UINT8_MAX_VAL && sum.z == UINT8_MAX_VAL);
  }

  {
    BVector3u16 sum = blaze_vector3u16_make(7, 7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector3u16_add_checked(blaze_vector3u16_make(UINT16_MAX_VAL - 1, UINT16_MAX_VAL - 1, UINT16_MAX_VAL - 1),
                                                    blaze_vector3u16_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT16_MAX_VAL && sum.y == UINT16_MAX_VAL && sum.z == UINT16_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector3u16_add_checked(blaze_vector3u16_make(UINT16_MAX_VAL, 1, 1), blaze_vector3u16_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u16_add_checked(blaze_vector3u16_make(1, UINT16_MAX_VAL, 1), blaze_vector3u16_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u16_add_checked(blaze_vector3u16_make(1, 1, UINT16_MAX_VAL), blaze_vector3u16_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT16_MAX_VAL && sum.y == UINT16_MAX_VAL && sum.z == UINT16_MAX_VAL);
  }

  {
    BVector3u32 sum = blaze_vector3u32_make(7, 7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector3u32_add_checked(blaze_vector3u32_make(UINT32_MAX_VAL - 1, UINT32_MAX_VAL - 1, UINT32_MAX_VAL - 1),
                                                    blaze_vector3u32_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT32_MAX_VAL && sum.y == UINT32_MAX_VAL && sum.z == UINT32_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector3u32_add_checked(blaze_vector3u32_make(UINT32_MAX_VAL, 1, 1), blaze_vector3u32_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u32_add_checked(blaze_vector3u32_make(1, UINT32_MAX_VAL, 1), blaze_vector3u32_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u32_add_checked(blaze_vector3u32_make(1, 1, UINT32_MAX_VAL), blaze_vector3u32_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT32_MAX_VAL && sum.y == UINT32_MAX_VAL && sum.z == UINT32_MAX_VAL);
  }

  {
    BVector3u64 sum = blaze_vector3u64_make(7, 7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector3u64_add_checked(blaze_vector3u64_make(B_TEST_UINT64_MAX - 1, B_TEST_UINT64_MAX - 1, B_TEST_UINT64_MAX - 1),
                                                    blaze_vector3u64_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == B_TEST_UINT64_MAX && sum.y == B_TEST_UINT64_MAX && sum.z == B_TEST_UINT64_MAX);
    BLAZE_TEST_REQUIRE(!blaze_vector3u64_add_checked(blaze_vector3u64_make(B_TEST_UINT64_MAX, 1, 1), blaze_vector3u64_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u64_add_checked(blaze_vector3u64_make(1, B_TEST_UINT64_MAX, 1), blaze_vector3u64_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u64_add_checked(blaze_vector3u64_make(1, 1, B_TEST_UINT64_MAX), blaze_vector3u64_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == B_TEST_UINT64_MAX && sum.y == B_TEST_UINT64_MAX && sum.z == B_TEST_UINT64_MAX);
  }

  return 0;
}

static int blaze_test_add_checked_4(void) {
  {
    BVector4i8 sum = blaze_vector4i8_make(7, 7, 7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector4i8_add_checked(blaze_vector4i8_make(INT8_MAX_VAL - 1, INT8_MAX_VAL - 1, INT8_MAX_VAL - 1, INT8_MAX_VAL - 1),
                                                   blaze_vector4i8_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT8_MAX_VAL && sum.y == INT8_MAX_VAL && sum.z == INT8_MAX_VAL && sum.w == INT8_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector4i8_add_checked(blaze_vector4i8_make(INT8_MAX_VAL, 1, 1, 1), blaze_vector4i8_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i8_add_checked(blaze_vector4i8_make(1, INT8_MAX_VAL, 1, 1), blaze_vector4i8_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i8_add_checked(blaze_vector4i8_make(1, 1, INT8_MAX_VAL, 1), blaze_vector4i8_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i8_add_checked(blaze_vector4i8_make(1, 1, 1, INT8_MAX_VAL), blaze_vector4i8_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i8_add_checked(blaze_vector4i8_make(INT8_MIN_VAL, 1, 1, 1), blaze_vector4i8_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i8_add_checked(blaze_vector4i8_make(1, INT8_MIN_VAL, 1, 1), blaze_vector4i8_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i8_add_checked(blaze_vector4i8_make(1, 1, INT8_MIN_VAL, 1), blaze_vector4i8_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i8_add_checked(blaze_vector4i8_make(1, 1, 1, INT8_MIN_VAL), blaze_vector4i8_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT8_MAX_VAL && sum.y == INT8_MAX_VAL && sum.z == INT8_MAX_VAL && sum.w == INT8_MAX_VAL);
  }

  {
    BVector4i16 sum = blaze_vector4i16_make(7, 7, 7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector4i16_add_checked(blaze_vector4i16_make(INT16_MAX_VAL - 1, INT16_MAX_VAL - 1, INT16_MAX_VAL - 1, INT16_MAX_VAL - 1),
                                                    blaze_vector4i16_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT16_MAX_VAL && sum.y == INT16_MAX_VAL && sum.z == INT16_MAX_VAL && sum.w == INT16_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector4i16_add_checked(blaze_vector4i16_make(INT16_MAX_VAL, 1, 1, 1), blaze_vector4i16_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i16_add_checked(blaze_vector4i16_make(1, INT16_MAX_VAL, 1, 1), blaze_vector4i16_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i16_add_checked(blaze_vector4i16_make(1, 1, INT16_MAX_VAL, 1), blaze_vector4i16_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i16_add_checked(blaze_vector4i16_make(1, 1, 1, INT16_MAX_VAL), blaze_vector4i16_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i16_add_checked(blaze_vector4i16_make(INT16_MIN_VAL, 1, 1, 1), blaze_vector4i16_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i16_add_checked(blaze_vector4i16_make(1, INT16_MIN_VAL, 1, 1), blaze_vector4i16_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i16_add_checked(blaze_vector4i16_make(1, 1, INT16_MIN_VAL, 1), blaze_vector4i16_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i16_add_checked(blaze_vector4i16_make(1, 1, 1, INT16_MIN_VAL), blaze_vector4i16_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT16_MAX_VAL && sum.y == INT16_MAX_VAL && sum.z == INT16_MAX_VAL && sum.w == INT16_MAX_VAL);
  }

  {
    BVector4i32 sum = blaze_vector4i32_make(7, 7, 7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector4i32_add_checked(blaze_vector4i32_make(INT32_MAX_VAL - 1, INT32_MAX_VAL - 1, INT32_MAX_VAL - 1, INT32_MAX_VAL - 1),
                                                    blaze_vector4i32_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT32_MAX_VAL && sum.y == INT32_MAX_VAL && sum.z == INT32_MAX_VAL && sum.w == INT32_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector4i32_add_checked(blaze_vector4i32_make(INT32_MAX_VAL, 1, 1, 1), blaze_vector4i32_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i32_add_checked(blaze_vector4i32_make(1, INT32_MAX_VAL, 1, 1), blaze_vector4i32_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i32_add_checked(blaze_vector4i32_make(1, 1, INT32_MAX_VAL, 1), blaze_vector4i32_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i32_add_checked(blaze_vector4i32_make(1, 1, 1, INT32_MAX_VAL), blaze_vector4i32_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i32_add_checked(blaze_vector4i32_make(INT32_MIN_VAL, 1, 1, 1), blaze_vector4i32_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i32_add_checked(blaze_vector4i32_make(1, INT32_MIN_VAL, 1, 1), blaze_vector4i32_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i32_add_checked(blaze_vector4i32_make(1, 1, INT32_MIN_VAL, 1), blaze_vector4i32_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i32_add_checked(blaze_vector4i32_make(1, 1, 1, INT32_MIN_VAL), blaze_vector4i32_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == INT32_MAX_VAL && sum.y == INT32_MAX_VAL && sum.z == INT32_MAX_VAL && sum.w == INT32_MAX_VAL);
  }

  {
    BVector4i64 sum = blaze_vector4i64_make(7, 7, 7, 7);

    BLAZE_TEST_REQUIRE(
        blaze_vector4i64_add_checked(blaze_vector4i64_make(B_TEST_INT64_MAX - 1, B_TEST_INT64_MAX - 1, B_TEST_INT64_MAX - 1, B_TEST_INT64_MAX - 1),
                                     blaze_vector4i64_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == B_TEST_INT64_MAX && sum.y == B_TEST_INT64_MAX && sum.z == B_TEST_INT64_MAX && sum.w == B_TEST_INT64_MAX);
    BLAZE_TEST_REQUIRE(!blaze_vector4i64_add_checked(blaze_vector4i64_make(B_TEST_INT64_MAX, 1, 1, 1), blaze_vector4i64_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i64_add_checked(blaze_vector4i64_make(1, B_TEST_INT64_MAX, 1, 1), blaze_vector4i64_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i64_add_checked(blaze_vector4i64_make(1, 1, B_TEST_INT64_MAX, 1), blaze_vector4i64_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i64_add_checked(blaze_vector4i64_make(1, 1, 1, B_TEST_INT64_MAX), blaze_vector4i64_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i64_add_checked(blaze_vector4i64_make(B_TEST_INT64_MIN, 1, 1, 1), blaze_vector4i64_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i64_add_checked(blaze_vector4i64_make(1, B_TEST_INT64_MIN, 1, 1), blaze_vector4i64_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i64_add_checked(blaze_vector4i64_make(1, 1, B_TEST_INT64_MIN, 1), blaze_vector4i64_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4i64_add_checked(blaze_vector4i64_make(1, 1, 1, B_TEST_INT64_MIN), blaze_vector4i64_make(-1, -1, -1, -1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == B_TEST_INT64_MAX && sum.y == B_TEST_INT64_MAX && sum.z == B_TEST_INT64_MAX && sum.w == B_TEST_INT64_MAX);
  }

  {
    BVector4u8 sum = blaze_vector4u8_make(7, 7, 7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector4u8_add_checked(blaze_vector4u8_make(UINT8_MAX_VAL - 1, UINT8_MAX_VAL - 1, UINT8_MAX_VAL - 1, UINT8_MAX_VAL - 1),
                                                   blaze_vector4u8_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT8_MAX_VAL && sum.y == UINT8_MAX_VAL && sum.z == UINT8_MAX_VAL && sum.w == UINT8_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector4u8_add_checked(blaze_vector4u8_make(UINT8_MAX_VAL, 1, 1, 1), blaze_vector4u8_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u8_add_checked(blaze_vector4u8_make(1, UINT8_MAX_VAL, 1, 1), blaze_vector4u8_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u8_add_checked(blaze_vector4u8_make(1, 1, UINT8_MAX_VAL, 1), blaze_vector4u8_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u8_add_checked(blaze_vector4u8_make(1, 1, 1, UINT8_MAX_VAL), blaze_vector4u8_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT8_MAX_VAL && sum.y == UINT8_MAX_VAL && sum.z == UINT8_MAX_VAL && sum.w == UINT8_MAX_VAL);
  }

  {
    BVector4u16 sum = blaze_vector4u16_make(7, 7, 7, 7);

    BLAZE_TEST_REQUIRE(
        blaze_vector4u16_add_checked(blaze_vector4u16_make(UINT16_MAX_VAL - 1, UINT16_MAX_VAL - 1, UINT16_MAX_VAL - 1, UINT16_MAX_VAL - 1),
                                     blaze_vector4u16_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT16_MAX_VAL && sum.y == UINT16_MAX_VAL && sum.z == UINT16_MAX_VAL && sum.w == UINT16_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector4u16_add_checked(blaze_vector4u16_make(UINT16_MAX_VAL, 1, 1, 1), blaze_vector4u16_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u16_add_checked(blaze_vector4u16_make(1, UINT16_MAX_VAL, 1, 1), blaze_vector4u16_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u16_add_checked(blaze_vector4u16_make(1, 1, UINT16_MAX_VAL, 1), blaze_vector4u16_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u16_add_checked(blaze_vector4u16_make(1, 1, 1, UINT16_MAX_VAL), blaze_vector4u16_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT16_MAX_VAL && sum.y == UINT16_MAX_VAL && sum.z == UINT16_MAX_VAL && sum.w == UINT16_MAX_VAL);
  }

  {
    BVector4u32 sum = blaze_vector4u32_make(7, 7, 7, 7);

    BLAZE_TEST_REQUIRE(
        blaze_vector4u32_add_checked(blaze_vector4u32_make(UINT32_MAX_VAL - 1, UINT32_MAX_VAL - 1, UINT32_MAX_VAL - 1, UINT32_MAX_VAL - 1),
                                     blaze_vector4u32_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT32_MAX_VAL && sum.y == UINT32_MAX_VAL && sum.z == UINT32_MAX_VAL && sum.w == UINT32_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector4u32_add_checked(blaze_vector4u32_make(UINT32_MAX_VAL, 1, 1, 1), blaze_vector4u32_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u32_add_checked(blaze_vector4u32_make(1, UINT32_MAX_VAL, 1, 1), blaze_vector4u32_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u32_add_checked(blaze_vector4u32_make(1, 1, UINT32_MAX_VAL, 1), blaze_vector4u32_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u32_add_checked(blaze_vector4u32_make(1, 1, 1, UINT32_MAX_VAL), blaze_vector4u32_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == UINT32_MAX_VAL && sum.y == UINT32_MAX_VAL && sum.z == UINT32_MAX_VAL && sum.w == UINT32_MAX_VAL);
  }

  {
    BVector4u64 sum = blaze_vector4u64_make(7, 7, 7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector4u64_add_checked(
        blaze_vector4u64_make(B_TEST_UINT64_MAX - 1, B_TEST_UINT64_MAX - 1, B_TEST_UINT64_MAX - 1, B_TEST_UINT64_MAX - 1),
        blaze_vector4u64_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == B_TEST_UINT64_MAX && sum.y == B_TEST_UINT64_MAX && sum.z == B_TEST_UINT64_MAX && sum.w == B_TEST_UINT64_MAX);
    BLAZE_TEST_REQUIRE(!blaze_vector4u64_add_checked(blaze_vector4u64_make(B_TEST_UINT64_MAX, 1, 1, 1), blaze_vector4u64_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u64_add_checked(blaze_vector4u64_make(1, B_TEST_UINT64_MAX, 1, 1), blaze_vector4u64_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u64_add_checked(blaze_vector4u64_make(1, 1, B_TEST_UINT64_MAX, 1), blaze_vector4u64_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u64_add_checked(blaze_vector4u64_make(1, 1, 1, B_TEST_UINT64_MAX), blaze_vector4u64_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == B_TEST_UINT64_MAX && sum.y == B_TEST_UINT64_MAX && sum.z == B_TEST_UINT64_MAX && sum.w == B_TEST_UINT64_MAX);
  }

  return 0;
}

static int blaze_test_add_signed_checked_wide(void) {
  {
    uint16 sum = 7U;

    BLAZE_TEST_REQUIRE(!blaze_numerics_add_signed_checkedu16(0U, -1, &sum));
    BLAZE_TEST_REQUIRE(!blaze_numerics_add_signed_checkedu16(UINT16_MAX_VAL, 1, &sum));
    BLAZE_TEST_REQUIRE(!blaze_numerics_add_signed_checkedu16((uint16)INT16_MAX_VAL, INT16_MIN_VAL, &sum));
    BLAZE_TEST_REQUIRE(!blaze_numerics_add_signed_checkedu16((uint16)((uint16)INT16_MAX_VAL + 1U + 1U), INT16_MAX_VAL, &sum));
    BLAZE_TEST_REQUIRE(sum == 7U);

    BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu16(1U, -1, &sum) && sum == 0U);
    BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu16((uint16)(UINT16_MAX_VAL - 1U), 1, &sum) && sum == UINT16_MAX_VAL);
    BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu16((uint16)((uint16)INT16_MAX_VAL + 1U), INT16_MIN_VAL, &sum) && sum == 0U);
    BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu16((uint16)((uint16)INT16_MAX_VAL + 1U), INT16_MAX_VAL, &sum) && sum == UINT16_MAX_VAL);
    BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu16(UINT16_MAX_VAL, 0, &sum) && sum == UINT16_MAX_VAL);
  }

  {
    uint32 sum = 7U;

    BLAZE_TEST_REQUIRE(!blaze_numerics_add_signed_checkedu32(0U, -1, &sum));
    BLAZE_TEST_REQUIRE(!blaze_numerics_add_signed_checkedu32(UINT32_MAX_VAL, 1, &sum));
    BLAZE_TEST_REQUIRE(!blaze_numerics_add_signed_checkedu32((uint32)INT32_MAX_VAL, INT32_MIN_VAL, &sum));
    BLAZE_TEST_REQUIRE(!blaze_numerics_add_signed_checkedu32((uint32)((uint32)INT32_MAX_VAL + 1U + 1U), INT32_MAX_VAL, &sum));
    BLAZE_TEST_REQUIRE(sum == 7U);

    BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu32(1U, -1, &sum) && sum == 0U);
    BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu32((uint32)(UINT32_MAX_VAL - 1U), 1, &sum) && sum == UINT32_MAX_VAL);
    BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu32((uint32)((uint32)INT32_MAX_VAL + 1U), INT32_MIN_VAL, &sum) && sum == 0U);
    BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu32((uint32)((uint32)INT32_MAX_VAL + 1U), INT32_MAX_VAL, &sum) && sum == UINT32_MAX_VAL);
    BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu32(UINT32_MAX_VAL, 0, &sum) && sum == UINT32_MAX_VAL);
  }

  {
    uint64 sum = 7U;

    BLAZE_TEST_REQUIRE(!blaze_numerics_add_signed_checkedu64(0U, -1, &sum));
    BLAZE_TEST_REQUIRE(!blaze_numerics_add_signed_checkedu64(B_TEST_UINT64_MAX, 1, &sum));
    BLAZE_TEST_REQUIRE(!blaze_numerics_add_signed_checkedu64((uint64)B_TEST_INT64_MAX, B_TEST_INT64_MIN, &sum));
    BLAZE_TEST_REQUIRE(!blaze_numerics_add_signed_checkedu64((uint64)((uint64)B_TEST_INT64_MAX + 1U + 1U), B_TEST_INT64_MAX, &sum));
    BLAZE_TEST_REQUIRE(sum == 7U);

    BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu64(1U, -1, &sum) && sum == 0U);
    BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu64((uint64)(B_TEST_UINT64_MAX - 1U), 1, &sum) && sum == B_TEST_UINT64_MAX);
    BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu64((uint64)((uint64)B_TEST_INT64_MAX + 1U), B_TEST_INT64_MIN, &sum) && sum == 0U);
    BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu64((uint64)((uint64)B_TEST_INT64_MAX + 1U), B_TEST_INT64_MAX, &sum) &&
                       sum == B_TEST_UINT64_MAX);
    BLAZE_TEST_REQUIRE(blaze_numerics_add_signed_checkedu64(B_TEST_UINT64_MAX, 0, &sum) && sum == B_TEST_UINT64_MAX);
  }

  return 0;
}

static int blaze_test_add_signed_checked_2(void) {
  {
    BVector2u8 sum = blaze_vector2u8_make(7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector2u8_add_signed_checked(blaze_vector2u8_make(1, UINT8_MAX_VAL - 1), blaze_vector2i8_make(-1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT8_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector2u8_add_signed_checked(blaze_vector2u8_make(0, 1), blaze_vector2i8_make(-1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u8_add_signed_checked(blaze_vector2u8_make(UINT8_MAX_VAL, 1), blaze_vector2i8_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u8_add_signed_checked(blaze_vector2u8_make(1, 0), blaze_vector2i8_make(1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u8_add_signed_checked(blaze_vector2u8_make(1, UINT8_MAX_VAL), blaze_vector2i8_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT8_MAX_VAL);
  }

  {
    BVector2u16 sum = blaze_vector2u16_make(7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector2u16_add_signed_checked(blaze_vector2u16_make(1, UINT16_MAX_VAL - 1), blaze_vector2i16_make(-1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT16_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector2u16_add_signed_checked(blaze_vector2u16_make(0, 1), blaze_vector2i16_make(-1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u16_add_signed_checked(blaze_vector2u16_make(UINT16_MAX_VAL, 1), blaze_vector2i16_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u16_add_signed_checked(blaze_vector2u16_make(1, 0), blaze_vector2i16_make(1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u16_add_signed_checked(blaze_vector2u16_make(1, UINT16_MAX_VAL), blaze_vector2i16_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT16_MAX_VAL);
  }

  {
    BVector2u32 sum = blaze_vector2u32_make(7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector2u32_add_signed_checked(blaze_vector2u32_make(1, UINT32_MAX_VAL - 1), blaze_vector2i32_make(-1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT32_MAX_VAL);
    BLAZE_TEST_REQUIRE(!blaze_vector2u32_add_signed_checked(blaze_vector2u32_make(0, 1), blaze_vector2i32_make(-1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u32_add_signed_checked(blaze_vector2u32_make(UINT32_MAX_VAL, 1), blaze_vector2i32_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u32_add_signed_checked(blaze_vector2u32_make(1, 0), blaze_vector2i32_make(1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u32_add_signed_checked(blaze_vector2u32_make(1, UINT32_MAX_VAL), blaze_vector2i32_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT32_MAX_VAL);
  }

  {
    BVector2u64 sum = blaze_vector2u64_make(7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector2u64_add_signed_checked(blaze_vector2u64_make(1, B_TEST_UINT64_MAX - 1), blaze_vector2i64_make(-1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == B_TEST_UINT64_MAX);
    BLAZE_TEST_REQUIRE(!blaze_vector2u64_add_signed_checked(blaze_vector2u64_make(0, 1), blaze_vector2i64_make(-1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u64_add_signed_checked(blaze_vector2u64_make(B_TEST_UINT64_MAX, 1), blaze_vector2i64_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u64_add_signed_checked(blaze_vector2u64_make(1, 0), blaze_vector2i64_make(1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector2u64_add_signed_checked(blaze_vector2u64_make(1, B_TEST_UINT64_MAX), blaze_vector2i64_make(1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == B_TEST_UINT64_MAX);
  }

  return 0;
}

static int blaze_test_add_signed_checked_3(void) {
  {
    BVector3u8 sum = blaze_vector3u8_make(7, 7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector3u8_add_signed_checked(blaze_vector3u8_make(1, UINT8_MAX_VAL - 1, 5), blaze_vector3i8_make(-1, 1, -5), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT8_MAX_VAL && sum.z == 0);
    BLAZE_TEST_REQUIRE(!blaze_vector3u8_add_signed_checked(blaze_vector3u8_make(0, 1, 1), blaze_vector3i8_make(-1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u8_add_signed_checked(blaze_vector3u8_make(UINT8_MAX_VAL, 1, 1), blaze_vector3i8_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u8_add_signed_checked(blaze_vector3u8_make(1, 0, 1), blaze_vector3i8_make(1, -1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u8_add_signed_checked(blaze_vector3u8_make(1, UINT8_MAX_VAL, 1), blaze_vector3i8_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u8_add_signed_checked(blaze_vector3u8_make(1, 1, 0), blaze_vector3i8_make(1, 1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u8_add_signed_checked(blaze_vector3u8_make(1, 1, UINT8_MAX_VAL), blaze_vector3i8_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT8_MAX_VAL && sum.z == 0);
  }

  {
    BVector3u16 sum = blaze_vector3u16_make(7, 7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector3u16_add_signed_checked(blaze_vector3u16_make(1, UINT16_MAX_VAL - 1, 5), blaze_vector3i16_make(-1, 1, -5), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT16_MAX_VAL && sum.z == 0);
    BLAZE_TEST_REQUIRE(!blaze_vector3u16_add_signed_checked(blaze_vector3u16_make(0, 1, 1), blaze_vector3i16_make(-1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u16_add_signed_checked(blaze_vector3u16_make(UINT16_MAX_VAL, 1, 1), blaze_vector3i16_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u16_add_signed_checked(blaze_vector3u16_make(1, 0, 1), blaze_vector3i16_make(1, -1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u16_add_signed_checked(blaze_vector3u16_make(1, UINT16_MAX_VAL, 1), blaze_vector3i16_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u16_add_signed_checked(blaze_vector3u16_make(1, 1, 0), blaze_vector3i16_make(1, 1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u16_add_signed_checked(blaze_vector3u16_make(1, 1, UINT16_MAX_VAL), blaze_vector3i16_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT16_MAX_VAL && sum.z == 0);
  }

  {
    BVector3u32 sum = blaze_vector3u32_make(7, 7, 7);

    BLAZE_TEST_REQUIRE(blaze_vector3u32_add_signed_checked(blaze_vector3u32_make(1, UINT32_MAX_VAL - 1, 5), blaze_vector3i32_make(-1, 1, -5), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT32_MAX_VAL && sum.z == 0);
    BLAZE_TEST_REQUIRE(!blaze_vector3u32_add_signed_checked(blaze_vector3u32_make(0, 1, 1), blaze_vector3i32_make(-1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u32_add_signed_checked(blaze_vector3u32_make(UINT32_MAX_VAL, 1, 1), blaze_vector3i32_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u32_add_signed_checked(blaze_vector3u32_make(1, 0, 1), blaze_vector3i32_make(1, -1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u32_add_signed_checked(blaze_vector3u32_make(1, UINT32_MAX_VAL, 1), blaze_vector3i32_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u32_add_signed_checked(blaze_vector3u32_make(1, 1, 0), blaze_vector3i32_make(1, 1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u32_add_signed_checked(blaze_vector3u32_make(1, 1, UINT32_MAX_VAL), blaze_vector3i32_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT32_MAX_VAL && sum.z == 0);
  }

  {
    BVector3u64 sum = blaze_vector3u64_make(7, 7, 7);

    BLAZE_TEST_REQUIRE(
        blaze_vector3u64_add_signed_checked(blaze_vector3u64_make(1, B_TEST_UINT64_MAX - 1, 5), blaze_vector3i64_make(-1, 1, -5), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == B_TEST_UINT64_MAX && sum.z == 0);
    BLAZE_TEST_REQUIRE(!blaze_vector3u64_add_signed_checked(blaze_vector3u64_make(0, 1, 1), blaze_vector3i64_make(-1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u64_add_signed_checked(blaze_vector3u64_make(B_TEST_UINT64_MAX, 1, 1), blaze_vector3i64_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u64_add_signed_checked(blaze_vector3u64_make(1, 0, 1), blaze_vector3i64_make(1, -1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u64_add_signed_checked(blaze_vector3u64_make(1, B_TEST_UINT64_MAX, 1), blaze_vector3i64_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u64_add_signed_checked(blaze_vector3u64_make(1, 1, 0), blaze_vector3i64_make(1, 1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector3u64_add_signed_checked(blaze_vector3u64_make(1, 1, B_TEST_UINT64_MAX), blaze_vector3i64_make(1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == B_TEST_UINT64_MAX && sum.z == 0);
  }

  return 0;
}

static int blaze_test_add_signed_checked_4(void) {
  {
    BVector4u8 sum = blaze_vector4u8_make(7, 7, 7, 7);

    BLAZE_TEST_REQUIRE(
        blaze_vector4u8_add_signed_checked(blaze_vector4u8_make(1, UINT8_MAX_VAL - 1, 5, 9), blaze_vector4i8_make(-1, 1, -5, 0), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT8_MAX_VAL && sum.z == 0 && sum.w == 9);
    BLAZE_TEST_REQUIRE(!blaze_vector4u8_add_signed_checked(blaze_vector4u8_make(0, 1, 1, 1), blaze_vector4i8_make(-1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u8_add_signed_checked(blaze_vector4u8_make(UINT8_MAX_VAL, 1, 1, 1), blaze_vector4i8_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u8_add_signed_checked(blaze_vector4u8_make(1, 0, 1, 1), blaze_vector4i8_make(1, -1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u8_add_signed_checked(blaze_vector4u8_make(1, UINT8_MAX_VAL, 1, 1), blaze_vector4i8_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u8_add_signed_checked(blaze_vector4u8_make(1, 1, 0, 1), blaze_vector4i8_make(1, 1, -1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u8_add_signed_checked(blaze_vector4u8_make(1, 1, UINT8_MAX_VAL, 1), blaze_vector4i8_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u8_add_signed_checked(blaze_vector4u8_make(1, 1, 1, 0), blaze_vector4i8_make(1, 1, 1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u8_add_signed_checked(blaze_vector4u8_make(1, 1, 1, UINT8_MAX_VAL), blaze_vector4i8_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT8_MAX_VAL && sum.z == 0 && sum.w == 9);
  }

  {
    BVector4u16 sum = blaze_vector4u16_make(7, 7, 7, 7);

    BLAZE_TEST_REQUIRE(
        blaze_vector4u16_add_signed_checked(blaze_vector4u16_make(1, UINT16_MAX_VAL - 1, 5, 9), blaze_vector4i16_make(-1, 1, -5, 0), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT16_MAX_VAL && sum.z == 0 && sum.w == 9);
    BLAZE_TEST_REQUIRE(!blaze_vector4u16_add_signed_checked(blaze_vector4u16_make(0, 1, 1, 1), blaze_vector4i16_make(-1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u16_add_signed_checked(blaze_vector4u16_make(UINT16_MAX_VAL, 1, 1, 1), blaze_vector4i16_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u16_add_signed_checked(blaze_vector4u16_make(1, 0, 1, 1), blaze_vector4i16_make(1, -1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u16_add_signed_checked(blaze_vector4u16_make(1, UINT16_MAX_VAL, 1, 1), blaze_vector4i16_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u16_add_signed_checked(blaze_vector4u16_make(1, 1, 0, 1), blaze_vector4i16_make(1, 1, -1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u16_add_signed_checked(blaze_vector4u16_make(1, 1, UINT16_MAX_VAL, 1), blaze_vector4i16_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u16_add_signed_checked(blaze_vector4u16_make(1, 1, 1, 0), blaze_vector4i16_make(1, 1, 1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u16_add_signed_checked(blaze_vector4u16_make(1, 1, 1, UINT16_MAX_VAL), blaze_vector4i16_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT16_MAX_VAL && sum.z == 0 && sum.w == 9);
  }

  {
    BVector4u32 sum = blaze_vector4u32_make(7, 7, 7, 7);

    BLAZE_TEST_REQUIRE(
        blaze_vector4u32_add_signed_checked(blaze_vector4u32_make(1, UINT32_MAX_VAL - 1, 5, 9), blaze_vector4i32_make(-1, 1, -5, 0), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT32_MAX_VAL && sum.z == 0 && sum.w == 9);
    BLAZE_TEST_REQUIRE(!blaze_vector4u32_add_signed_checked(blaze_vector4u32_make(0, 1, 1, 1), blaze_vector4i32_make(-1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u32_add_signed_checked(blaze_vector4u32_make(UINT32_MAX_VAL, 1, 1, 1), blaze_vector4i32_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u32_add_signed_checked(blaze_vector4u32_make(1, 0, 1, 1), blaze_vector4i32_make(1, -1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u32_add_signed_checked(blaze_vector4u32_make(1, UINT32_MAX_VAL, 1, 1), blaze_vector4i32_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u32_add_signed_checked(blaze_vector4u32_make(1, 1, 0, 1), blaze_vector4i32_make(1, 1, -1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u32_add_signed_checked(blaze_vector4u32_make(1, 1, UINT32_MAX_VAL, 1), blaze_vector4i32_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u32_add_signed_checked(blaze_vector4u32_make(1, 1, 1, 0), blaze_vector4i32_make(1, 1, 1, -1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u32_add_signed_checked(blaze_vector4u32_make(1, 1, 1, UINT32_MAX_VAL), blaze_vector4i32_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == UINT32_MAX_VAL && sum.z == 0 && sum.w == 9);
  }

  {
    BVector4u64 sum = blaze_vector4u64_make(7, 7, 7, 7);

    BLAZE_TEST_REQUIRE(
        blaze_vector4u64_add_signed_checked(blaze_vector4u64_make(1, B_TEST_UINT64_MAX - 1, 5, 9), blaze_vector4i64_make(-1, 1, -5, 0), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == B_TEST_UINT64_MAX && sum.z == 0 && sum.w == 9);
    BLAZE_TEST_REQUIRE(!blaze_vector4u64_add_signed_checked(blaze_vector4u64_make(0, 1, 1, 1), blaze_vector4i64_make(-1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(
        !blaze_vector4u64_add_signed_checked(blaze_vector4u64_make(B_TEST_UINT64_MAX, 1, 1, 1), blaze_vector4i64_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u64_add_signed_checked(blaze_vector4u64_make(1, 0, 1, 1), blaze_vector4i64_make(1, -1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(
        !blaze_vector4u64_add_signed_checked(blaze_vector4u64_make(1, B_TEST_UINT64_MAX, 1, 1), blaze_vector4i64_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u64_add_signed_checked(blaze_vector4u64_make(1, 1, 0, 1), blaze_vector4i64_make(1, 1, -1, 1), &sum));
    BLAZE_TEST_REQUIRE(
        !blaze_vector4u64_add_signed_checked(blaze_vector4u64_make(1, 1, B_TEST_UINT64_MAX, 1), blaze_vector4i64_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(!blaze_vector4u64_add_signed_checked(blaze_vector4u64_make(1, 1, 1, 0), blaze_vector4i64_make(1, 1, 1, -1), &sum));
    BLAZE_TEST_REQUIRE(
        !blaze_vector4u64_add_signed_checked(blaze_vector4u64_make(1, 1, 1, B_TEST_UINT64_MAX), blaze_vector4i64_make(1, 1, 1, 1), &sum));
    BLAZE_TEST_REQUIRE(sum.x == 0 && sum.y == B_TEST_UINT64_MAX && sum.z == 0 && sum.w == 9);
  }

  return 0;
}

int main(void) {
  BVector2i8  signed2_8;
  BVector2i16 signed2_16;
  BVector2u8  unsigned2_8;
  BVector2u16 unsigned2_16;
  BVector3i8  signed3_8;
  BVector3i16 signed3_16;
  BVector3u8  unsigned3_8;
  BVector3u16 unsigned3_16;
  BVector2i32 signed32;
  BVector3i64 signed64;
  BVector2u32 unsigned32;
  BVector3u64 unsigned64;
  BVector2f32 float32;
  BVector3f64 float64;
  real64      magnitude;

  BLAZE_TEST_VECTOR2(BVector2f, blaze_vector2f);
  BLAZE_TEST_VECTOR2(BVector2f32, blaze_vector2f32);
  BLAZE_TEST_VECTOR2(BVector2f64, blaze_vector2f64);
  BLAZE_TEST_VECTOR2(BVector2i8, blaze_vector2i8);
  BLAZE_TEST_VECTOR2(BVector2i16, blaze_vector2i16);
  BLAZE_TEST_VECTOR2(BVector2i32, blaze_vector2i32);
  BLAZE_TEST_VECTOR2(BVector2i64, blaze_vector2i64);
  BLAZE_TEST_VECTOR2(BVector2u8, blaze_vector2u8);
  BLAZE_TEST_VECTOR2(BVector2u16, blaze_vector2u16);
  BLAZE_TEST_VECTOR2(BVector2u32, blaze_vector2u32);
  BLAZE_TEST_VECTOR2(BVector2u64, blaze_vector2u64);
  BLAZE_TEST_VECTOR3(BVector3f, blaze_vector3f);
  BLAZE_TEST_VECTOR3(BVector3f32, blaze_vector3f32);
  BLAZE_TEST_VECTOR3(BVector3f64, blaze_vector3f64);
  BLAZE_TEST_VECTOR3(BVector3i8, blaze_vector3i8);
  BLAZE_TEST_VECTOR3(BVector3i16, blaze_vector3i16);
  BLAZE_TEST_VECTOR3(BVector3i32, blaze_vector3i32);
  BLAZE_TEST_VECTOR3(BVector3i64, blaze_vector3i64);
  BLAZE_TEST_VECTOR3(BVector3u8, blaze_vector3u8);
  BLAZE_TEST_VECTOR3(BVector3u16, blaze_vector3u16);
  BLAZE_TEST_VECTOR3(BVector3u32, blaze_vector3u32);
  BLAZE_TEST_VECTOR3(BVector3u64, blaze_vector3u64);

  /* Narrow signed arithmetic keeps results in the component range. */
  signed2_8 = blaze_vector2i8_divide_scalar(blaze_vector2i8_make(INT8_MIN_VAL, INT8_MAX_VAL), 1);
  BLAZE_TEST_REQUIRE(signed2_8.x == INT8_MIN_VAL && signed2_8.y == INT8_MAX_VAL);
  signed2_8 = blaze_vector2i8_divide(blaze_vector2i8_make(-7, 7), blaze_vector2i8_make(2, -2));
  BLAZE_TEST_REQUIRE(signed2_8.x == -3 && signed2_8.y == -3);
  BLAZE_TEST_REQUIRE(blaze_vector2i8_dot(blaze_vector2i8_make(-3, 4), blaze_vector2i8_make(2, -5)) == -26);
  BLAZE_TEST_REQUIRE(blaze_vector2i8_magnitude(blaze_vector2i8_make(INT8_MIN_VAL, 0)) == 128.0);
  signed2_16 = blaze_vector2i16_divide_scalar(blaze_vector2i16_make(INT16_MIN_VAL, INT16_MAX_VAL), 1);
  BLAZE_TEST_REQUIRE(signed2_16.x == INT16_MIN_VAL && signed2_16.y == INT16_MAX_VAL);
  signed2_16 = blaze_vector2i16_divide(blaze_vector2i16_make(-7, 7), blaze_vector2i16_make(2, -2));
  BLAZE_TEST_REQUIRE(signed2_16.x == -3 && signed2_16.y == -3);
  BLAZE_TEST_REQUIRE(blaze_vector2i16_dot(blaze_vector2i16_make(-3, 4), blaze_vector2i16_make(2, -5)) == -26);
  BLAZE_TEST_REQUIRE(blaze_vector2i16_magnitude(blaze_vector2i16_make(INT16_MIN_VAL, 0)) == 32768.0);
  signed3_8 = blaze_vector3i8_divide_scalar(blaze_vector3i8_make(INT8_MIN_VAL, 0, INT8_MAX_VAL), 1);
  BLAZE_TEST_REQUIRE(signed3_8.x == INT8_MIN_VAL && signed3_8.y == 0 && signed3_8.z == INT8_MAX_VAL);
  signed3_8 = blaze_vector3i8_divide(blaze_vector3i8_make(-7, 7, -11), blaze_vector3i8_make(2, -2, -3));
  BLAZE_TEST_REQUIRE(signed3_8.x == -3 && signed3_8.y == -3 && signed3_8.z == 3);
  BLAZE_TEST_REQUIRE(blaze_vector3i8_dot(blaze_vector3i8_make(-3, 4, 0), blaze_vector3i8_make(2, -5, 1)) == -26);
  BLAZE_TEST_REQUIRE(blaze_vector3i8_magnitude(blaze_vector3i8_make(INT8_MIN_VAL, 0, 0)) == 128.0);
  signed3_16 = blaze_vector3i16_divide_scalar(blaze_vector3i16_make(INT16_MIN_VAL, 0, INT16_MAX_VAL), 1);
  BLAZE_TEST_REQUIRE(signed3_16.x == INT16_MIN_VAL && signed3_16.y == 0 && signed3_16.z == INT16_MAX_VAL);
  signed3_16 = blaze_vector3i16_divide(blaze_vector3i16_make(-7, 7, -11), blaze_vector3i16_make(2, -2, -3));
  BLAZE_TEST_REQUIRE(signed3_16.x == -3 && signed3_16.y == -3 && signed3_16.z == 3);
  BLAZE_TEST_REQUIRE(blaze_vector3i16_dot(blaze_vector3i16_make(-3, 4, 0), blaze_vector3i16_make(2, -5, 1)) == -26);
  BLAZE_TEST_REQUIRE(blaze_vector3i16_magnitude(blaze_vector3i16_make(INT16_MIN_VAL, 0, 0)) == 32768.0);

  /* Wide intermediates preserve unsigned wrapping after integer promotions. */
  unsigned2_8 = blaze_vector2u8_add_scalar(blaze_vector2u8_make(UINT8_MAX_VAL, UINT8_MAX_VAL), 1);
  BLAZE_TEST_REQUIRE(unsigned2_8.x == 0 && unsigned2_8.y == 0);
  unsigned2_8 = blaze_vector2u8_subtract_scalar(blaze_vector2u8_make(0, 0), 1);
  BLAZE_TEST_REQUIRE(unsigned2_8.x == UINT8_MAX_VAL && unsigned2_8.y == UINT8_MAX_VAL);
  unsigned2_8 = blaze_vector2u8_multiply(blaze_vector2u8_make(UINT8_MAX_VAL, UINT8_MAX_VAL), blaze_vector2u8_make(UINT8_MAX_VAL, UINT8_MAX_VAL));
  BLAZE_TEST_REQUIRE(unsigned2_8.x == 1 && unsigned2_8.y == 1);
  unsigned2_8 = blaze_vector2u8_multiply_scalar(blaze_vector2u8_make(UINT8_MAX_VAL, UINT8_MAX_VAL), UINT8_MAX_VAL);
  BLAZE_TEST_REQUIRE(unsigned2_8.x == 1 && unsigned2_8.y == 1);
  BLAZE_TEST_REQUIRE(blaze_vector2u8_dot(blaze_vector2u8_make(UINT8_MAX_VAL, UINT8_MAX_VAL), blaze_vector2u8_make(UINT8_MAX_VAL, UINT8_MAX_VAL)) ==
                     2);
  unsigned2_16 = blaze_vector2u16_add_scalar(blaze_vector2u16_make(UINT16_MAX_VAL, UINT16_MAX_VAL), 1);
  BLAZE_TEST_REQUIRE(unsigned2_16.x == 0 && unsigned2_16.y == 0);
  unsigned2_16 = blaze_vector2u16_subtract_scalar(blaze_vector2u16_make(0, 0), 1);
  BLAZE_TEST_REQUIRE(unsigned2_16.x == UINT16_MAX_VAL && unsigned2_16.y == UINT16_MAX_VAL);
  unsigned2_16 =
      blaze_vector2u16_multiply(blaze_vector2u16_make(UINT16_MAX_VAL, UINT16_MAX_VAL), blaze_vector2u16_make(UINT16_MAX_VAL, UINT16_MAX_VAL));
  BLAZE_TEST_REQUIRE(unsigned2_16.x == 1 && unsigned2_16.y == 1);
  unsigned2_16 = blaze_vector2u16_multiply_scalar(blaze_vector2u16_make(UINT16_MAX_VAL, UINT16_MAX_VAL), UINT16_MAX_VAL);
  BLAZE_TEST_REQUIRE(unsigned2_16.x == 1 && unsigned2_16.y == 1);
  BLAZE_TEST_REQUIRE(
      blaze_vector2u16_dot(blaze_vector2u16_make(UINT16_MAX_VAL, UINT16_MAX_VAL), blaze_vector2u16_make(UINT16_MAX_VAL, UINT16_MAX_VAL)) == 2);
  unsigned3_8 = blaze_vector3u8_add_scalar(blaze_vector3u8_make(UINT8_MAX_VAL, UINT8_MAX_VAL, UINT8_MAX_VAL), 1);
  BLAZE_TEST_REQUIRE(unsigned3_8.x == 0 && unsigned3_8.y == 0 && unsigned3_8.z == 0);
  unsigned3_8 = blaze_vector3u8_subtract_scalar(blaze_vector3u8_make(0, 0, 0), 1);
  BLAZE_TEST_REQUIRE(unsigned3_8.x == UINT8_MAX_VAL && unsigned3_8.y == UINT8_MAX_VAL && unsigned3_8.z == UINT8_MAX_VAL);
  unsigned3_8 = blaze_vector3u8_multiply(blaze_vector3u8_make(UINT8_MAX_VAL, UINT8_MAX_VAL, UINT8_MAX_VAL),
                                         blaze_vector3u8_make(UINT8_MAX_VAL, UINT8_MAX_VAL, UINT8_MAX_VAL));
  BLAZE_TEST_REQUIRE(unsigned3_8.x == 1 && unsigned3_8.y == 1 && unsigned3_8.z == 1);
  unsigned3_8 = blaze_vector3u8_multiply_scalar(blaze_vector3u8_make(UINT8_MAX_VAL, UINT8_MAX_VAL, UINT8_MAX_VAL), UINT8_MAX_VAL);
  BLAZE_TEST_REQUIRE(unsigned3_8.x == 1 && unsigned3_8.y == 1 && unsigned3_8.z == 1);
  BLAZE_TEST_REQUIRE(blaze_vector3u8_dot(blaze_vector3u8_make(UINT8_MAX_VAL, UINT8_MAX_VAL, UINT8_MAX_VAL),
                                         blaze_vector3u8_make(UINT8_MAX_VAL, UINT8_MAX_VAL, UINT8_MAX_VAL)) == 3);
  unsigned3_16 = blaze_vector3u16_add_scalar(blaze_vector3u16_make(UINT16_MAX_VAL, UINT16_MAX_VAL, UINT16_MAX_VAL), 1);
  BLAZE_TEST_REQUIRE(unsigned3_16.x == 0 && unsigned3_16.y == 0 && unsigned3_16.z == 0);
  unsigned3_16 = blaze_vector3u16_subtract_scalar(blaze_vector3u16_make(0, 0, 0), 1);
  BLAZE_TEST_REQUIRE(unsigned3_16.x == UINT16_MAX_VAL && unsigned3_16.y == UINT16_MAX_VAL && unsigned3_16.z == UINT16_MAX_VAL);
  unsigned3_16 = blaze_vector3u16_multiply(blaze_vector3u16_make(UINT16_MAX_VAL, UINT16_MAX_VAL, UINT16_MAX_VAL),
                                           blaze_vector3u16_make(UINT16_MAX_VAL, UINT16_MAX_VAL, UINT16_MAX_VAL));
  BLAZE_TEST_REQUIRE(unsigned3_16.x == 1 && unsigned3_16.y == 1 && unsigned3_16.z == 1);
  unsigned3_16 = blaze_vector3u16_multiply_scalar(blaze_vector3u16_make(UINT16_MAX_VAL, UINT16_MAX_VAL, UINT16_MAX_VAL), UINT16_MAX_VAL);
  BLAZE_TEST_REQUIRE(unsigned3_16.x == 1 && unsigned3_16.y == 1 && unsigned3_16.z == 1);
  BLAZE_TEST_REQUIRE(blaze_vector3u16_dot(blaze_vector3u16_make(UINT16_MAX_VAL, UINT16_MAX_VAL, UINT16_MAX_VAL),
                                          blaze_vector3u16_make(UINT16_MAX_VAL, UINT16_MAX_VAL, UINT16_MAX_VAL)) == 3);

  /* Negative, fractional, and boundary dot products retain component arithmetic. */
  BLAZE_TEST_REQUIRE(blaze_vector2f_dot(blaze_vector2f_make(1.5, -2), blaze_vector2f_make(2, 0.5)) == 2);
  BLAZE_TEST_REQUIRE(blaze_vector3f_dot(blaze_vector3f_make(1.5, -2, 0.25), blaze_vector3f_make(2, 0.5, 4)) == 3);
  BLAZE_TEST_REQUIRE(blaze_vector2f32_dot(blaze_vector2f32_make(1.5f, -2), blaze_vector2f32_make(2, 0.5f)) == 2);
  BLAZE_TEST_REQUIRE(blaze_vector3f64_dot(blaze_vector3f64_make(1.5, -2, 0.25), blaze_vector3f64_make(2, 0.5, 4)) == 3);
  BLAZE_TEST_REQUIRE(blaze_vector2i32_dot(blaze_vector2i32_make(-3, 4), blaze_vector2i32_make(2, -5)) == -26);
  BLAZE_TEST_REQUIRE(blaze_vector3i64_dot(blaze_vector3i64_make(1, 2, 3), blaze_vector3i64_make(4, -5, 6)) == 12);
  BLAZE_TEST_REQUIRE(blaze_vector2i32_dot(blaze_vector2i32_make(INT32_MIN_VAL, 0), blaze_vector2i32_make(1, 1)) == INT32_MIN_VAL);
  BLAZE_TEST_REQUIRE(blaze_vector3i64_dot(blaze_vector3i64_make(0, INT64_MAX_VAL, 0), blaze_vector3i64_make(1, 1, 1)) == INT64_MAX_VAL);
  BLAZE_TEST_REQUIRE(blaze_vector2u32_dot(blaze_vector2u32_make(UINT32_MAX_VAL, 1), blaze_vector2u32_make(1, 1)) == 0);
  BLAZE_TEST_REQUIRE(blaze_vector3u64_dot(blaze_vector3u64_make(UINT64_MAX_VAL, 1, 1), blaze_vector3u64_make(2, 1, 1)) == 0);

  /* Integer division truncates toward zero, including negative components. */
  signed32 = blaze_vector2i32_divide_scalar(blaze_vector2i32_make(-7, 7), 2);
  BLAZE_TEST_REQUIRE(signed32.x == -3 && signed32.y == 3);
  signed64 = blaze_vector3i64_divide(blaze_vector3i64_make(-7, 7, -11), blaze_vector3i64_make(2, -2, -3));
  BLAZE_TEST_REQUIRE(signed64.x == -3 && signed64.y == -3 && signed64.z == 3);
  signed32 = blaze_vector2i32_divide_scalar(blaze_vector2i32_make(INT32_MIN_VAL, 4), 1);
  BLAZE_TEST_REQUIRE(signed32.x == INT32_MIN_VAL && signed32.y == 4);
  signed64 = blaze_vector3i64_divide_scalar(blaze_vector3i64_make(INT64_MIN_VAL, 4, 6), 1);
  BLAZE_TEST_REQUIRE(signed64.x == INT64_MIN_VAL && signed64.y == 4 && signed64.z == 6);

  /* Unsigned operations retain the underlying type's modular arithmetic. */
  unsigned32 = blaze_vector2u32_add_scalar(blaze_vector2u32_make(UINT32_MAX_VAL, 0), 1);
  BLAZE_TEST_REQUIRE(unsigned32.x == 0 && unsigned32.y == 1);
  unsigned32 = blaze_vector2u32_subtract_scalar(blaze_vector2u32_make(0, 1), 1);
  BLAZE_TEST_REQUIRE(unsigned32.x == UINT32_MAX_VAL && unsigned32.y == 0);
  unsigned64 = blaze_vector3u64_add_scalar(blaze_vector3u64_make(UINT64_MAX_VAL, 0, 1), 1);
  BLAZE_TEST_REQUIRE(unsigned64.x == 0 && unsigned64.y == 1 && unsigned64.z == 2);
  unsigned64 = blaze_vector3u64_subtract_scalar(blaze_vector3u64_make(0, 1, 2), 1);
  BLAZE_TEST_REQUIRE(unsigned64.x == UINT64_MAX_VAL && unsigned64.y == 0 && unsigned64.z == 1);

  /* The old sqrt(x + y + z) bug also fails for negative components. */
  BLAZE_TEST_REQUIRE(blaze_vector2f_magnitude(blaze_vector2f_make(-3, 4)) == 5);
  BLAZE_TEST_REQUIRE(blaze_vector3f_magnitude(blaze_vector3f_make(-2, -3, -6)) == 7);
  BLAZE_TEST_REQUIRE(blaze_vector2f32_magnitude(blaze_vector2f32_make(-3, 4)) == 5);
  BLAZE_TEST_REQUIRE(blaze_vector3f64_magnitude(blaze_vector3f64_make(-2, -3, -6)) == 7);
  BLAZE_TEST_REQUIRE(blaze_vector2i32_magnitude(blaze_vector2i32_make(INT32_MIN_VAL, 0)) == 2147483648.0);
  BLAZE_TEST_REQUIRE(blaze_vector3i64_magnitude(blaze_vector3i64_make(INT64_MIN_VAL, 0, 0)) == 9223372036854775808.0);
  BLAZE_TEST_REQUIRE(blaze_vector2u32_magnitude(blaze_vector2u32_make(UINT32_MAX_VAL, 0)) == 4294967295.0);
  BLAZE_TEST_REQUIRE(blaze_vector3u64_magnitude(blaze_vector3u64_make(UINT64_MAX_VAL, 0, 0)) == 18446744073709551616.0);
  magnitude = blaze_vector2i64_magnitude(blaze_vector2i64_make(1, 1));
  BLAZE_TEST_REQUIRE(blaze_numerics_fabsf64(magnitude - BLAZE_NUMERICS_SQRT_2_F64) < 1e-15);

  /* Fractional scalar arithmetic must not take the integer path. */
  float32 = blaze_vector2f32_divide_scalar(blaze_vector2f32_make(-3, 5), 2);
  BLAZE_TEST_REQUIRE(float32.x == -1.5f && float32.y == 2.5f);
  float64 = blaze_vector3f64_multiply_scalar(blaze_vector3f64_make(-3, 5, 7), 0.5);
  BLAZE_TEST_REQUIRE(float64.x == -1.5 && float64.y == 2.5 && float64.z == 3.5);

  /* Squaring these components directly would overflow or underflow. */
  magnitude = blaze_vector2f32_magnitude(blaze_vector2f32_make(3e30f, 4e30f));
  BLAZE_TEST_REQUIRE(blaze_numerics_fabsf64((magnitude / 5e30) - 1) < 1e-6);
  magnitude = blaze_vector2f32_magnitude(blaze_vector2f32_make(3e-30f, 4e-30f));
  BLAZE_TEST_REQUIRE(blaze_numerics_fabsf64((magnitude / 5e-30) - 1) < 1e-6);
  magnitude = blaze_vector3f64_magnitude(blaze_vector3f64_make(2e300, 3e300, 6e300));
  BLAZE_TEST_REQUIRE(blaze_numerics_fabsf64((magnitude / 7e300) - 1) < 1e-15);
  magnitude = blaze_vector3f64_magnitude(blaze_vector3f64_make(2e-300, 3e-300, 6e-300));
  BLAZE_TEST_REQUIRE(blaze_numerics_fabsf64((magnitude / 7e-300) - 1) < 1e-15);

#if NEXUS_DEVELOPER_MODE
  BLAZE_TEST_PRECONDITION(blaze_vector2i8_divide_scalar(blaze_vector2i8_make(1, 1), 0));
  BLAZE_TEST_PRECONDITION(blaze_vector2i8_divide(blaze_vector2i8_make(1, 1), blaze_vector2i8_make(0, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector2i8_divide(blaze_vector2i8_make(1, 1), blaze_vector2i8_make(1, 0)));
  BLAZE_TEST_PRECONDITION(blaze_vector2i8_divide(blaze_vector2i8_make(INT8_MIN_VAL, 1), blaze_vector2i8_make(-1, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector2i8_divide_scalar(blaze_vector2i8_make(INT8_MIN_VAL, 1), -1));
  BLAZE_TEST_PRECONDITION(blaze_vector2i8_divide(blaze_vector2i8_make(1, INT8_MIN_VAL), blaze_vector2i8_make(1, -1)));
  BLAZE_TEST_PRECONDITION(blaze_vector2i8_divide_scalar(blaze_vector2i8_make(1, INT8_MIN_VAL), -1));
  BLAZE_TEST_PRECONDITION(blaze_vector2i16_divide_scalar(blaze_vector2i16_make(1, 1), 0));
  BLAZE_TEST_PRECONDITION(blaze_vector2i16_divide(blaze_vector2i16_make(1, 1), blaze_vector2i16_make(0, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector2i16_divide(blaze_vector2i16_make(1, 1), blaze_vector2i16_make(1, 0)));
  BLAZE_TEST_PRECONDITION(blaze_vector2i16_divide(blaze_vector2i16_make(INT16_MIN_VAL, 1), blaze_vector2i16_make(-1, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector2i16_divide_scalar(blaze_vector2i16_make(INT16_MIN_VAL, 1), -1));
  BLAZE_TEST_PRECONDITION(blaze_vector2i16_divide(blaze_vector2i16_make(1, INT16_MIN_VAL), blaze_vector2i16_make(1, -1)));
  BLAZE_TEST_PRECONDITION(blaze_vector2i16_divide_scalar(blaze_vector2i16_make(1, INT16_MIN_VAL), -1));
  BLAZE_TEST_PRECONDITION(blaze_vector2u8_divide_scalar(blaze_vector2u8_make(1, 1), 0));
  BLAZE_TEST_PRECONDITION(blaze_vector2u8_divide(blaze_vector2u8_make(1, 1), blaze_vector2u8_make(0, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector2u8_divide(blaze_vector2u8_make(1, 1), blaze_vector2u8_make(1, 0)));
  BLAZE_TEST_PRECONDITION(blaze_vector2u16_divide_scalar(blaze_vector2u16_make(1, 1), 0));
  BLAZE_TEST_PRECONDITION(blaze_vector2u16_divide(blaze_vector2u16_make(1, 1), blaze_vector2u16_make(0, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector2u16_divide(blaze_vector2u16_make(1, 1), blaze_vector2u16_make(1, 0)));
  BLAZE_TEST_PRECONDITION(blaze_vector3i8_divide_scalar(blaze_vector3i8_make(1, 1, 1), 0));
  BLAZE_TEST_PRECONDITION(blaze_vector3i8_divide(blaze_vector3i8_make(1, 1, 1), blaze_vector3i8_make(0, 1, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector3i8_divide(blaze_vector3i8_make(1, 1, 1), blaze_vector3i8_make(1, 0, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector3i8_divide(blaze_vector3i8_make(1, 1, 1), blaze_vector3i8_make(1, 1, 0)));
  BLAZE_TEST_PRECONDITION(blaze_vector3i8_divide(blaze_vector3i8_make(INT8_MIN_VAL, 1, 1), blaze_vector3i8_make(-1, 1, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector3i8_divide_scalar(blaze_vector3i8_make(INT8_MIN_VAL, 1, 1), -1));
  BLAZE_TEST_PRECONDITION(blaze_vector3i8_divide(blaze_vector3i8_make(1, INT8_MIN_VAL, 1), blaze_vector3i8_make(1, -1, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector3i8_divide_scalar(blaze_vector3i8_make(1, INT8_MIN_VAL, 1), -1));
  BLAZE_TEST_PRECONDITION(blaze_vector3i8_divide(blaze_vector3i8_make(1, 1, INT8_MIN_VAL), blaze_vector3i8_make(1, 1, -1)));
  BLAZE_TEST_PRECONDITION(blaze_vector3i8_divide_scalar(blaze_vector3i8_make(1, 1, INT8_MIN_VAL), -1));
  BLAZE_TEST_PRECONDITION(blaze_vector3i16_divide_scalar(blaze_vector3i16_make(1, 1, 1), 0));
  BLAZE_TEST_PRECONDITION(blaze_vector3i16_divide(blaze_vector3i16_make(1, 1, 1), blaze_vector3i16_make(0, 1, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector3i16_divide(blaze_vector3i16_make(1, 1, 1), blaze_vector3i16_make(1, 0, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector3i16_divide(blaze_vector3i16_make(1, 1, 1), blaze_vector3i16_make(1, 1, 0)));
  BLAZE_TEST_PRECONDITION(blaze_vector3i16_divide(blaze_vector3i16_make(INT16_MIN_VAL, 1, 1), blaze_vector3i16_make(-1, 1, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector3i16_divide_scalar(blaze_vector3i16_make(INT16_MIN_VAL, 1, 1), -1));
  BLAZE_TEST_PRECONDITION(blaze_vector3i16_divide(blaze_vector3i16_make(1, INT16_MIN_VAL, 1), blaze_vector3i16_make(1, -1, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector3i16_divide_scalar(blaze_vector3i16_make(1, INT16_MIN_VAL, 1), -1));
  BLAZE_TEST_PRECONDITION(blaze_vector3i16_divide(blaze_vector3i16_make(1, 1, INT16_MIN_VAL), blaze_vector3i16_make(1, 1, -1)));
  BLAZE_TEST_PRECONDITION(blaze_vector3i16_divide_scalar(blaze_vector3i16_make(1, 1, INT16_MIN_VAL), -1));
  BLAZE_TEST_PRECONDITION(blaze_vector3u8_divide_scalar(blaze_vector3u8_make(1, 1, 1), 0));
  BLAZE_TEST_PRECONDITION(blaze_vector3u8_divide(blaze_vector3u8_make(1, 1, 1), blaze_vector3u8_make(0, 1, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector3u8_divide(blaze_vector3u8_make(1, 1, 1), blaze_vector3u8_make(1, 0, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector3u8_divide(blaze_vector3u8_make(1, 1, 1), blaze_vector3u8_make(1, 1, 0)));
  BLAZE_TEST_PRECONDITION(blaze_vector3u16_divide_scalar(blaze_vector3u16_make(1, 1, 1), 0));
  BLAZE_TEST_PRECONDITION(blaze_vector3u16_divide(blaze_vector3u16_make(1, 1, 1), blaze_vector3u16_make(0, 1, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector3u16_divide(blaze_vector3u16_make(1, 1, 1), blaze_vector3u16_make(1, 0, 1)));
  BLAZE_TEST_PRECONDITION(blaze_vector3u16_divide(blaze_vector3u16_make(1, 1, 1), blaze_vector3u16_make(1, 1, 0)));
  BLAZE_TEST_PRECONDITION(blaze_vector2f_divide_scalar(blaze_vector2f_make(1, 2), 0));
  BLAZE_TEST_PRECONDITION(blaze_vector3f64_divide(blaze_vector3f64_make(1, 2, 3), blaze_vector3f64_make(1, 1, 0)));
  BLAZE_TEST_PRECONDITION(blaze_vector2i32_divide(blaze_vector2i32_make(1, INT32_MIN_VAL), blaze_vector2i32_make(1, -1)));
  BLAZE_TEST_PRECONDITION(blaze_vector3i64_divide_scalar(blaze_vector3i64_make(1, 2, INT64_MIN_VAL), -1));
  BLAZE_TEST_PRECONDITION(blaze_vector2u32_divide_scalar(blaze_vector2u32_make(1, 2), 0));
  BLAZE_TEST_PRECONDITION(blaze_vector3u64_divide(blaze_vector3u64_make(1, 2, 3), blaze_vector3u64_make(1, 0, 1)));
#endif

  BLAZE_TEST_REQUIRE(blaze_test_add_checked_8() == 0);
  BLAZE_TEST_REQUIRE(blaze_test_add_signed_checked_8() == 0);
  BLAZE_TEST_REQUIRE(blaze_test_add_checked_2() == 0);
  BLAZE_TEST_REQUIRE(blaze_test_add_checked_3() == 0);
  BLAZE_TEST_REQUIRE(blaze_test_add_checked_4() == 0);
  BLAZE_TEST_REQUIRE(blaze_test_add_signed_checked_4() == 0);
  BLAZE_TEST_REQUIRE(blaze_test_add_signed_checked_3() == 0);
  BLAZE_TEST_REQUIRE(blaze_test_add_signed_checked_2() == 0);
  BLAZE_TEST_REQUIRE(blaze_test_add_signed_checked_wide() == 0);

  (void)puts("Blaze vector tests passed.");
  return 0;
}
