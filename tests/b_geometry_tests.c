#include <nexus.h>
#include "../blaze.h"

#define B_GEOMETRY_REQUIRE(condition)                                                                                                                \
  do {                                                                                                                                               \
    if (!(condition)) {                                                                                                                              \
      (void)nexus_stdio_stderr_write_formatted("Blaze geometry test failed at line %d: %s\n", __LINE__, #condition);                                 \
      return 1;                                                                                                                                      \
    }                                                                                                                                                \
  } while (0)

#if NEXUS_FLOAT_DOUBLE_PRECISION
#  define B_GEOMETRY_F_REAL_TOLERANCE 0.0000000001
#else
#  define B_GEOMETRY_F_REAL_TOLERANCE 0.0001F
#endif

#define B_GEOMETRY_ABS(value)              ((value) < 0 ? -(value) : (value))
#define B_GEOMETRY_CLOSE(left, right, tol) (B_GEOMETRY_ABS((left) - (right)) <= (tol))

/* Name builders: BG_FN(quaternion, f32, make) is blaze_quaternionf32_make; BG_TY(Quaternion, f32) is BQuaternionf32. */
#define BG_FN(kind, suffix, name) blaze_##kind##suffix##_##name
#define BG_TY(kind, suffix)       B##kind##suffix

#define B_GEOMETRY_VECTOR_CLOSE(suffix, vector, x_value, y_value, z_value, tol)                                                                      \
  (B_GEOMETRY_CLOSE((vector).x, (x_value), (tol)) && B_GEOMETRY_CLOSE((vector).y, (y_value), (tol)) && B_GEOMETRY_CLOSE((vector).z, (z_value), (tol)))

/* Two unit quaternions describe the same rotation when |dot| is one. */
#define B_GEOMETRY_ROTATION_CLOSE(suffix, left, right, tol)                                                                                          \
  (B_GEOMETRY_CLOSE(B_GEOMETRY_ABS(BG_FN(quaternion, suffix, dot)((left), (right))), 1, (tol)))

#define B_GEOMETRY_QUATERNION_SUITE(suffix, scalar, tol, pi)                                                                                         \
  static int b_geometry_quaternion_##suffix(void) {                                                                                                  \
    BG_TY(Quaternion, suffix) identity;                                                                                                              \
    BG_TY(Quaternion, suffix) quarter;                                                                                                               \
    BG_TY(Quaternion, suffix) eighth;                                                                                                                \
    BG_TY(Quaternion, suffix) negated;                                                                                                               \
    BG_TY(Quaternion, suffix) result;                                                                                                                \
    BG_TY(Quaternion, suffix) recovered;                                                                                                             \
    BG_TY(Matrix3, suffix) matrix;                                                                                                                   \
    BG_TY(Vector3, suffix) vector;                                                                                                                   \
    BG_TY(Vector3, suffix) rotated;                                                                                                                  \
    BG_TY(Vector3, suffix) angles;                                                                                                                   \
                                                                                                                                                     \
    identity = BG_FN(quaternion, suffix, identity_make)();                                                                                           \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, axis_angle_make)(BG_FN(vector3, suffix, make)(0, 0, 1), (pi) * (scalar)0.5, &quarter));             \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, axis_angle_make)(BG_FN(vector3, suffix, make)(0, 0, 1), (pi) * (scalar)0.25, &eighth));             \
                                                                                                                                                     \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, slerp)(identity, quarter, 0, &result));                                                             \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_ROTATION_CLOSE(suffix, result, identity, tol));                                                                    \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, slerp)(identity, quarter, 1, &result));                                                             \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_ROTATION_CLOSE(suffix, result, quarter, tol));                                                                     \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, slerp)(identity, quarter, (scalar)0.5, &result));                                                   \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_ROTATION_CLOSE(suffix, result, eighth, tol));                                                                      \
                                                                                                                                                     \
    /* The negated quaternion is the same rotation; interpolation must still take the short way round. */                                            \
    negated = BG_FN(quaternion, suffix, make)(-quarter.x, -quarter.y, -quarter.z, -quarter.w);                                                       \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, slerp)(identity, negated, (scalar)0.5, &result));                                                   \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_ROTATION_CLOSE(suffix, result, eighth, tol) && result.w > 0);                                                      \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, nlerp)(identity, negated, (scalar)0.5, &result));                                                   \
    B_GEOMETRY_REQUIRE(result.w > 0 && result.z > 0);                                                                                                \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, slerp)(identity, identity, (scalar)0.5, &result));                                                  \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_ROTATION_CLOSE(suffix, result, identity, tol));                                                                    \
                                                                                                                                                     \
    /* Matrix round trip and agreement with the quaternion's own vector rotation. */                                                                 \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, axis_angle_make)(BG_FN(vector3, suffix, make)(1, 2, 3), (scalar)1.1, &result));                     \
    BG_FN(quaternion, suffix, matrix3_make)(result, &matrix);                                                                                        \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, from_matrix3)(&matrix, &recovered));                                                                \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_ROTATION_CLOSE(suffix, recovered, result, tol));                                                                   \
    vector  = BG_FN(vector3, suffix, make)((scalar)0.3, (scalar) - 1.2, (scalar)2.5);                                                                \
    rotated = BG_FN(quaternion, suffix, vector_apply)(result, vector);                                                                               \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(                                                                                                             \
        (matrix.elements[0][0] * vector.x) + (matrix.elements[0][1] * vector.y) + (matrix.elements[0][2] * vector.z), rotated.x, (tol) * 4));        \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(                                                                                                             \
        (matrix.elements[1][0] * vector.x) + (matrix.elements[1][1] * vector.y) + (matrix.elements[1][2] * vector.z), rotated.y, (tol) * 4));        \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(                                                                                                             \
        (matrix.elements[2][0] * vector.x) + (matrix.elements[2][1] * vector.y) + (matrix.elements[2][2] * vector.z), rotated.z, (tol) * 4));        \
                                                                                                                                                     \
    /* Every rotation branch of from_matrix3: trace positive and each dominant diagonal entry. */                                                    \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, axis_angle_make)(BG_FN(vector3, suffix, make)(1, 0, 0), (pi) * (scalar)0.9, &result));              \
    BG_FN(quaternion, suffix, matrix3_make)(result, &matrix);                                                                                        \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, from_matrix3)(&matrix, &recovered));                                                                \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_ROTATION_CLOSE(suffix, recovered, result, tol));                                                                   \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, axis_angle_make)(BG_FN(vector3, suffix, make)(0, 1, 0), (pi) * (scalar)0.9, &result));              \
    BG_FN(quaternion, suffix, matrix3_make)(result, &matrix);                                                                                        \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, from_matrix3)(&matrix, &recovered));                                                                \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_ROTATION_CLOSE(suffix, recovered, result, tol));                                                                   \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, axis_angle_make)(BG_FN(vector3, suffix, make)(0, 0, 1), (pi) * (scalar)0.9, &result));              \
    BG_FN(quaternion, suffix, matrix3_make)(result, &matrix);                                                                                        \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, from_matrix3)(&matrix, &recovered));                                                                \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_ROTATION_CLOSE(suffix, recovered, result, tol));                                                                   \
                                                                                                                                                     \
    /* Euler angles: x applies first, the round trip is exact away from the poles. */                                                                \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, euler_make)((scalar)0.3, (scalar) - 0.4, (scalar)0.5, &result));                                    \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, euler_get)(result, &angles));                                                                       \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, angles, (scalar)0.3, (scalar) - 0.4, (scalar)0.5, (tol) * 4));                                \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, euler_make)((pi) * (scalar)0.5, 0, 0, &result));                                                    \
    rotated = BG_FN(quaternion, suffix, vector_apply)(result, BG_FN(vector3, suffix, make)(0, 1, 0));                                                \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, rotated, 0, 0, 1, tol));                                                                      \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, euler_make)(0, 0, (pi) * (scalar)0.5, &result));                                                    \
    rotated = BG_FN(quaternion, suffix, vector_apply)(result, BG_FN(vector3, suffix, make)(1, 0, 0));                                                \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, rotated, 0, 1, 0, tol));                                                                      \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, euler_make)((scalar)0.2, (pi) * (scalar)0.5, (scalar) - 0.3, &result));                             \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, euler_get)(result, &angles));                                                                       \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(angles.y, (pi) * (scalar)0.5, (tol) * 100));                                                                 \
                                                                                                                                                     \
    /* Shortest-arc rotation between two directions, including the opposite and zero-length cases. */                                                \
    B_GEOMETRY_REQUIRE(                                                                                                                              \
        BG_FN(quaternion, suffix, rotation_between)(BG_FN(vector3, suffix, make)(1, 0, 0), BG_FN(vector3, suffix, make)(0, 3, 0), &result));         \
    rotated = BG_FN(quaternion, suffix, vector_apply)(result, BG_FN(vector3, suffix, make)(1, 0, 0));                                                \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, rotated, 0, 1, 0, tol));                                                                      \
    B_GEOMETRY_REQUIRE(                                                                                                                              \
        BG_FN(quaternion, suffix, rotation_between)(BG_FN(vector3, suffix, make)(1, 0, 0), BG_FN(vector3, suffix, make)(-1, 0, 0), &result));        \
    rotated = BG_FN(quaternion, suffix, vector_apply)(result, BG_FN(vector3, suffix, make)(1, 0, 0));                                                \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, rotated, -1, 0, 0, tol));                                                                     \
    B_GEOMETRY_REQUIRE(                                                                                                                              \
        BG_FN(quaternion, suffix, rotation_between)(BG_FN(vector3, suffix, make)(0, 2, 0), BG_FN(vector3, suffix, make)(0, 5, 0), &result));         \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_ROTATION_CLOSE(suffix, result, identity, tol));                                                                    \
    B_GEOMETRY_REQUIRE(                                                                                                                              \
        !BG_FN(quaternion, suffix, rotation_between)(BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(0, 1, 0), &result));        \
                                                                                                                                                     \
    return 0;                                                                                                                                        \
  }

#define B_GEOMETRY_MATRIX_SUITE(suffix, scalar, tol, pi)                                                                                             \
  static int b_geometry_matrix_##suffix(void) {                                                                                                      \
    BG_TY(Matrix4, suffix) matrix;                                                                                                                   \
    BG_TY(Quaternion, suffix) rotation;                                                                                                              \
    BG_TY(Quaternion, suffix) recovered;                                                                                                             \
    BG_TY(Vector3, suffix) translation;                                                                                                              \
    BG_TY(Vector3, suffix) scale;                                                                                                                    \
    BG_TY(Vector3, suffix) point;                                                                                                                    \
    BG_TY(Vector3, suffix) expected;                                                                                                                 \
    BG_TY(Vector3, suffix) result;                                                                                                                   \
                                                                                                                                                     \
    BG_FN(matrix4, suffix, translation_make)(BG_FN(vector3, suffix, make)(1, 2, 3), &matrix);                                                        \
    result = BG_FN(matrix4, suffix, point_apply)(&matrix, BG_FN(vector3, suffix, make)(1, 1, 1));                                                    \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, result, 2, 3, 4, tol));                                                                       \
    result = BG_FN(matrix4, suffix, direction_apply)(&matrix, BG_FN(vector3, suffix, make)(1, 1, 1));                                                \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, result, 1, 1, 1, tol));                                                                       \
    BG_FN(matrix4, suffix, scale_make)(BG_FN(vector3, suffix, make)(2, 3, 4), &matrix);                                                              \
    result = BG_FN(matrix4, suffix, point_apply)(&matrix, BG_FN(vector3, suffix, make)(1, 1, 1));                                                    \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, result, 2, 3, 4, tol));                                                                       \
                                                                                                                                                     \
    /* compose = translate after rotate after scale, and decompose returns the parts. */                                                             \
    translation = BG_FN(vector3, suffix, make)(1, -2, 3);                                                                                            \
    scale       = BG_FN(vector3, suffix, make)(2, 3, 4);                                                                                             \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, axis_angle_make)(BG_FN(vector3, suffix, make)(0, 1, 0), (scalar)0.7, &rotation));                   \
    BG_FN(matrix4, suffix, compose)(translation, rotation, scale, &matrix);                                                                          \
    point    = BG_FN(vector3, suffix, make)((scalar)0.5, (scalar) - 1.5, (scalar)2);                                                                 \
    expected = BG_FN(vector3, suffix, add)(                                                                                                          \
        translation,                                                                                                                                 \
        BG_FN(quaternion, suffix, vector_apply)(rotation, BG_FN(vector3, suffix, make)(point.x * scale.x, point.y * scale.y, point.z * scale.z)));   \
    result = BG_FN(matrix4, suffix, point_apply)(&matrix, point);                                                                                    \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, result, expected.x, expected.y, expected.z, (tol) * 8));                                      \
    B_GEOMETRY_REQUIRE(BG_FN(matrix4, suffix, decompose)(&matrix, &result, &recovered, &expected));                                                  \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, result, 1, -2, 3, (tol) * 4));                                                                \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, expected, 2, 3, 4, (tol) * 4));                                                               \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_ROTATION_CLOSE(suffix, recovered, rotation, tol));                                                                 \
                                                                                                                                                     \
    /* A mirrored matrix decomposes to a negative x scale and the same rotation. */                                                                  \
    BG_FN(matrix4, suffix, compose)(translation, rotation, BG_FN(vector3, suffix, make)(-2, 3, 4), &matrix);                                         \
    B_GEOMETRY_REQUIRE(BG_FN(matrix4, suffix, decompose)(&matrix, &result, &recovered, &expected));                                                  \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, expected, -2, 3, 4, (tol) * 4));                                                              \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_ROTATION_CLOSE(suffix, recovered, rotation, tol));                                                                 \
    BG_FN(matrix4, suffix, compose)(translation, rotation, BG_FN(vector3, suffix, make)(0, 3, 4), &matrix);                                          \
    B_GEOMETRY_REQUIRE(!BG_FN(matrix4, suffix, decompose)(&matrix, &result, &recovered, &expected));                                                 \
                                                                                                                                                     \
    BG_FN(matrix4, suffix, rotation_make)(rotation, &matrix);                                                                                        \
    result   = BG_FN(matrix4, suffix, point_apply)(&matrix, point);                                                                                  \
    expected = BG_FN(quaternion, suffix, vector_apply)(rotation, point);                                                                             \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, result, expected.x, expected.y, expected.z, (tol) * 4));                                      \
                                                                                                                                                     \
    /* look_at puts the eye at the origin and the target straight ahead on -z. */                                                                    \
    B_GEOMETRY_REQUIRE(BG_FN(matrix4, suffix, look_at)(BG_FN(vector3, suffix, make)(0, 0, 5), BG_FN(vector3, suffix, make)(0, 0, 0),                 \
                                                       BG_FN(vector3, suffix, make)(0, 1, 0), &matrix));                                             \
    result = BG_FN(matrix4, suffix, point_apply)(&matrix, BG_FN(vector3, suffix, make)(0, 0, 5));                                                    \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, result, 0, 0, 0, tol));                                                                       \
    result = BG_FN(matrix4, suffix, point_apply)(&matrix, BG_FN(vector3, suffix, make)(0, 0, 0));                                                    \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, result, 0, 0, -5, tol));                                                                      \
    result = BG_FN(matrix4, suffix, point_apply)(&matrix, BG_FN(vector3, suffix, make)(1, 2, 0));                                                    \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, result, 1, 2, -5, tol));                                                                      \
    B_GEOMETRY_REQUIRE(!BG_FN(matrix4, suffix, look_at)(BG_FN(vector3, suffix, make)(1, 1, 1), BG_FN(vector3, suffix, make)(1, 1, 1),                \
                                                        BG_FN(vector3, suffix, make)(0, 1, 0), &matrix));                                            \
    B_GEOMETRY_REQUIRE(!BG_FN(matrix4, suffix, look_at)(BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(0, 3, 0),                \
                                                        BG_FN(vector3, suffix, make)(0, 1, 0), &matrix));                                            \
                                                                                                                                                     \
    /* Perspective: near plane to depth 0, far plane to depth 1, field-of-view edge to |x| = 1. */                                                   \
    B_GEOMETRY_REQUIRE(BG_FN(matrix4, suffix, perspective)((pi) * (scalar)0.5, 1, 1, 10, &matrix));                                                  \
    B_GEOMETRY_REQUIRE(BG_FN(matrix4, suffix, point_project)(&matrix, BG_FN(vector3, suffix, make)(0, 0, -1), &result));                             \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, result, 0, 0, 0, tol));                                                                       \
    B_GEOMETRY_REQUIRE(BG_FN(matrix4, suffix, point_project)(&matrix, BG_FN(vector3, suffix, make)(0, 0, -10), &result));                            \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, result, 0, 0, 1, (tol) * 8));                                                                 \
    B_GEOMETRY_REQUIRE(BG_FN(matrix4, suffix, point_project)(&matrix, BG_FN(vector3, suffix, make)(2, -2, -2), &result));                            \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(result.x, 1, (tol) * 4) && B_GEOMETRY_CLOSE(result.y, -1, (tol) * 4));                                       \
    B_GEOMETRY_REQUIRE(!BG_FN(matrix4, suffix, point_project)(&matrix, BG_FN(vector3, suffix, make)(0, 0, 0), &result));                             \
    B_GEOMETRY_REQUIRE(BG_FN(matrix4, suffix, perspective)((pi) * (scalar)0.5, 2, 1, 10, &matrix));                                                  \
    B_GEOMETRY_REQUIRE(BG_FN(matrix4, suffix, point_project)(&matrix, BG_FN(vector3, suffix, make)(2, 1, -1), &result));                             \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(result.x, 1, (tol) * 4) && B_GEOMETRY_CLOSE(result.y, 1, (tol) * 4));                                        \
    B_GEOMETRY_REQUIRE(!BG_FN(matrix4, suffix, perspective)(0, 1, 1, 10, &matrix));                                                                  \
    B_GEOMETRY_REQUIRE(!BG_FN(matrix4, suffix, perspective)(pi, 1, 1, 10, &matrix));                                                                 \
    B_GEOMETRY_REQUIRE(!BG_FN(matrix4, suffix, perspective)((pi) * (scalar)0.5, 0, 1, 10, &matrix));                                                 \
    B_GEOMETRY_REQUIRE(!BG_FN(matrix4, suffix, perspective)((pi) * (scalar)0.5, 1, 10, 1, &matrix));                                                 \
    B_GEOMETRY_REQUIRE(!BG_FN(matrix4, suffix, perspective)((pi) * (scalar)0.5, 1, 0, 10, &matrix));                                                 \
                                                                                                                                                     \
    /* Orthographic: the volume corners map to the unit cube corners. */                                                                             \
    B_GEOMETRY_REQUIRE(BG_FN(matrix4, suffix, orthographic)(-2, 2, -1, 1, 1, 5, &matrix));                                                           \
    result = BG_FN(matrix4, suffix, point_apply)(&matrix, BG_FN(vector3, suffix, make)(2, 1, -1));                                                   \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, result, 1, 1, 0, tol));                                                                       \
    result = BG_FN(matrix4, suffix, point_apply)(&matrix, BG_FN(vector3, suffix, make)(-2, -1, -5));                                                 \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, result, -1, -1, 1, tol));                                                                     \
    B_GEOMETRY_REQUIRE(!BG_FN(matrix4, suffix, orthographic)(1, 1, -1, 1, 1, 5, &matrix));                                                           \
    B_GEOMETRY_REQUIRE(!BG_FN(matrix4, suffix, orthographic)(-1, 1, 2, 2, 1, 5, &matrix));                                                           \
    B_GEOMETRY_REQUIRE(!BG_FN(matrix4, suffix, orthographic)(-1, 1, -1, 1, 3, 3, &matrix));                                                          \
                                                                                                                                                     \
    return 0;                                                                                                                                        \
  }

#define B_GEOMETRY_BOUNDS_SUITE(suffix, scalar, tol, pi)                                                                                             \
  static int b_geometry_bounds_##suffix(void) {                                                                                                      \
    BG_TY(Aabb3, suffix) box;                                                                                                                        \
    BG_TY(Aabb3, suffix) other;                                                                                                                      \
    BG_TY(Aabb3, suffix) combined;                                                                                                                   \
    BG_TY(Matrix4, suffix) matrix;                                                                                                                   \
    BG_TY(Quaternion, suffix) rotation;                                                                                                              \
    BG_TY(Vector3, suffix) vector;                                                                                                                   \
    BG_TY(Ray3, suffix) ray;                                                                                                                         \
    scalar distance;                                                                                                                                 \
    scalar u;                                                                                                                                        \
    scalar v;                                                                                                                                        \
    scalar w;                                                                                                                                        \
                                                                                                                                                     \
    /* Boxes: the empty box becomes the box of the first point added to it. */                                                                       \
    box = BG_FN(aabb3, suffix, empty_make)();                                                                                                        \
    B_GEOMETRY_REQUIRE(!BG_FN(aabb3, suffix, is_valid)(box));                                                                                        \
    box = BG_FN(aabb3, suffix, expand_point)(box, BG_FN(vector3, suffix, make)(1, 2, 3));                                                            \
    B_GEOMETRY_REQUIRE(BG_FN(aabb3, suffix, is_valid)(box));                                                                                         \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, box.min, 1, 2, 3, 0) && B_GEOMETRY_VECTOR_CLOSE(suffix, box.max, 1, 2, 3, 0));                \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(aabb3, suffix, surface_area_get)(box), 0, tol));                                                       \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(aabb3, suffix, surface_area_get)(BG_FN(aabb3, suffix, empty_make)()), 0, tol));                        \
                                                                                                                                                     \
    box = BG_FN(aabb3, suffix, make)(BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(1, 2, 3));                                  \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(aabb3, suffix, surface_area_get)(box), 22, tol));                                                      \
    vector = BG_FN(aabb3, suffix, center_get)(box);                                                                                                  \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, vector, (scalar)0.5, 1, (scalar)1.5, tol));                                                   \
    vector = BG_FN(aabb3, suffix, extent_get)(box);                                                                                                  \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, vector, 1, 2, 3, tol));                                                                       \
    B_GEOMETRY_REQUIRE(BG_FN(aabb3, suffix, contains_point)(box, BG_FN(vector3, suffix, make)(1, 2, 3)));                                            \
    B_GEOMETRY_REQUIRE(!BG_FN(aabb3, suffix, contains_point)(box, BG_FN(vector3, suffix, make)(1, 2, (scalar)3.01)));                                \
    other = BG_FN(aabb3, suffix, make)(BG_FN(vector3, suffix, make)(1, 0, 0), BG_FN(vector3, suffix, make)(2, 1, 1));                                \
    B_GEOMETRY_REQUIRE(BG_FN(aabb3, suffix, overlaps)(box, other));                                                                                  \
    other = BG_FN(aabb3, suffix, make)(BG_FN(vector3, suffix, make)((scalar)1.01, 0, 0), BG_FN(vector3, suffix, make)(2, 1, 1));                     \
    B_GEOMETRY_REQUIRE(!BG_FN(aabb3, suffix, overlaps)(box, other));                                                                                 \
    combined = BG_FN(aabb3, suffix, union)(box, other);                                                                                              \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, combined.min, 0, 0, 0, 0) && B_GEOMETRY_VECTOR_CLOSE(suffix, combined.max, 2, 2, 3, 0));      \
                                                                                                                                                     \
    /* A quarter turn about z plus a shift: x in [-2, 0] + 1, y in [0, 1]. */                                                                        \
    B_GEOMETRY_REQUIRE(BG_FN(quaternion, suffix, axis_angle_make)(BG_FN(vector3, suffix, make)(0, 0, 1), (pi) * (scalar)0.5, &rotation));            \
    BG_FN(matrix4, suffix, compose)(BG_FN(vector3, suffix, make)(1, 0, 0), rotation, BG_FN(vector3, suffix, make)(1, 1, 1), &matrix);                \
    combined = BG_FN(aabb3, suffix, transform)(box, &matrix);                                                                                        \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, combined.min, -1, 0, 0, (tol) * 4));                                                          \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, combined.max, 1, 1, 3, (tol) * 4));                                                           \
                                                                                                                                                     \
    /* Ray against box: hit, miss, interval clipping, origin inside, and a parallel ray grazing a face. */                                           \
    box = BG_FN(aabb3, suffix, make)(BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(1, 1, 1));                                  \
    ray = BG_FN(ray3, suffix, make)(BG_FN(vector3, suffix, make)(-2, (scalar)0.5, (scalar)0.5), BG_FN(vector3, suffix, make)(1, 0, 0));              \
    B_GEOMETRY_REQUIRE(BG_FN(ray3, suffix, aabb3_intersect)(ray, box, 0, 100, &distance));                                                           \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(distance, 2, tol));                                                                                          \
    B_GEOMETRY_REQUIRE(!BG_FN(ray3, suffix, aabb3_intersect)(ray, box, 0, 1, &distance));                                                            \
    B_GEOMETRY_REQUIRE(!BG_FN(ray3, suffix, aabb3_intersect)(ray, box, 4, 100, &distance));                                                          \
    B_GEOMETRY_REQUIRE(BG_FN(ray3, suffix, aabb3_intersect)(ray, box, (scalar)2.5, 100, &distance));                                                 \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(distance, (scalar)2.5, tol));                                                                                \
    ray = BG_FN(ray3, suffix, make)(BG_FN(vector3, suffix, make)(-2, 2, (scalar)0.5), BG_FN(vector3, suffix, make)(1, 0, 0));                        \
    B_GEOMETRY_REQUIRE(!BG_FN(ray3, suffix, aabb3_intersect)(ray, box, 0, 100, &distance));                                                          \
    ray = BG_FN(ray3, suffix, make)(BG_FN(vector3, suffix, make)(-2, 1, (scalar)0.5), BG_FN(vector3, suffix, make)(1, 0, 0));                        \
    B_GEOMETRY_REQUIRE(BG_FN(ray3, suffix, aabb3_intersect)(ray, box, 0, 100, &distance));                                                           \
    ray = BG_FN(ray3, suffix, make)(BG_FN(vector3, suffix, make)((scalar)0.5, (scalar)0.5, (scalar)0.5), BG_FN(vector3, suffix, make)(0, 0, 1));     \
    B_GEOMETRY_REQUIRE(BG_FN(ray3, suffix, aabb3_intersect)(ray, box, 0, 100, &distance));                                                           \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(distance, 0, tol));                                                                                          \
    ray = BG_FN(ray3, suffix, make)(BG_FN(vector3, suffix, make)(2, 2, 2), BG_FN(vector3, suffix, make)(1, 1, 1));                                   \
    B_GEOMETRY_REQUIRE(!BG_FN(ray3, suffix, aabb3_intersect)(ray, box, 0, 100, &distance));                                                          \
    vector = BG_FN(ray3, suffix, point_get)(ray, 2);                                                                                                 \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, vector, 4, 4, 4, tol));                                                                       \
                                                                                                                                                     \
    /* Ray against triangle: front, back, miss, parallel, interval. */                                                                               \
    ray = BG_FN(ray3, suffix, make)(BG_FN(vector3, suffix, make)((scalar)0.25, (scalar)0.25, 1), BG_FN(vector3, suffix, make)(0, 0, -1));            \
    B_GEOMETRY_REQUIRE(BG_FN(ray3, suffix, triangle_intersect)(ray, BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(1, 0, 0),    \
                                                               BG_FN(vector3, suffix, make)(0, 1, 0), 0, 100, &distance, &u, &v));                   \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(distance, 1, tol) && B_GEOMETRY_CLOSE(u, (scalar)0.25, tol) && B_GEOMETRY_CLOSE(v, (scalar)0.25, tol));      \
    ray = BG_FN(ray3, suffix, make)(BG_FN(vector3, suffix, make)((scalar)0.25, (scalar)0.25, -1), BG_FN(vector3, suffix, make)(0, 0, 1));            \
    B_GEOMETRY_REQUIRE(BG_FN(ray3, suffix, triangle_intersect)(ray, BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(1, 0, 0),    \
                                                               BG_FN(vector3, suffix, make)(0, 1, 0), 0, 100, &distance, &u, &v));                   \
    B_GEOMETRY_REQUIRE(!BG_FN(ray3, suffix, triangle_intersect)(ray, BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(1, 0, 0),   \
                                                                BG_FN(vector3, suffix, make)(0, 1, 0), 0, (scalar)0.5, &distance, &u, &v));          \
    ray = BG_FN(ray3, suffix, make)(BG_FN(vector3, suffix, make)(2, 2, 1), BG_FN(vector3, suffix, make)(0, 0, -1));                                  \
    B_GEOMETRY_REQUIRE(!BG_FN(ray3, suffix, triangle_intersect)(ray, BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(1, 0, 0),   \
                                                                BG_FN(vector3, suffix, make)(0, 1, 0), 0, 100, &distance, &u, &v));                  \
    ray = BG_FN(ray3, suffix, make)(BG_FN(vector3, suffix, make)(-1, (scalar)0.25, 0), BG_FN(vector3, suffix, make)(1, 0, 0));                       \
    B_GEOMETRY_REQUIRE(!BG_FN(ray3, suffix, triangle_intersect)(ray, BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(1, 0, 0),   \
                                                                BG_FN(vector3, suffix, make)(0, 1, 0), 0, 100, &distance, &u, &v));                  \
    ray = BG_FN(ray3, suffix, make)(BG_FN(vector3, suffix, make)((scalar)0.25, (scalar)0.25, -1), BG_FN(vector3, suffix, make)(0, 0, 1));            \
    B_GEOMETRY_REQUIRE(!BG_FN(ray3, suffix, triangle_intersect)(ray, BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(1, 0, 0),   \
                                                                BG_FN(vector3, suffix, make)(0, 1, 0), 2, 100, &distance, &u, &v));                  \
                                                                                                                                                     \
    /* Ray against sphere: front hit, origin inside (second root), miss, zero direction. */                                                          \
    ray = BG_FN(ray3, suffix, make)(BG_FN(vector3, suffix, make)(0, 0, -5), BG_FN(vector3, suffix, make)(0, 0, 1));                                  \
    B_GEOMETRY_REQUIRE(BG_FN(ray3, suffix, sphere_intersect)(ray, BG_FN(vector3, suffix, make)(0, 0, 0), 1, 0, 100, &distance));                     \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(distance, 4, tol));                                                                                          \
    B_GEOMETRY_REQUIRE(!BG_FN(ray3, suffix, sphere_intersect)(ray, BG_FN(vector3, suffix, make)(0, 0, 0), 1, 0, 3, &distance));                      \
    ray = BG_FN(ray3, suffix, make)(BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(0, 0, 1));                                   \
    B_GEOMETRY_REQUIRE(BG_FN(ray3, suffix, sphere_intersect)(ray, BG_FN(vector3, suffix, make)(0, 0, 0), 1, 0, 100, &distance));                     \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(distance, 1, tol));                                                                                          \
    ray = BG_FN(ray3, suffix, make)(BG_FN(vector3, suffix, make)(0, 2, -5), BG_FN(vector3, suffix, make)(0, 0, 1));                                  \
    B_GEOMETRY_REQUIRE(!BG_FN(ray3, suffix, sphere_intersect)(ray, BG_FN(vector3, suffix, make)(0, 0, 0), 1, 0, 100, &distance));                    \
    ray = BG_FN(ray3, suffix, make)(BG_FN(vector3, suffix, make)(0, 0, -5), BG_FN(vector3, suffix, make)(0, 0, 0));                                  \
    B_GEOMETRY_REQUIRE(!BG_FN(ray3, suffix, sphere_intersect)(ray, BG_FN(vector3, suffix, make)(0, 0, 0), 1, 0, 100, &distance));                    \
                                                                                                                                                     \
    /* Triangle queries on the right triangle (0,0,0) (1,0,0) (0,1,0). */                                                                            \
    B_GEOMETRY_REQUIRE(                                                                                                                              \
        B_GEOMETRY_CLOSE(BG_FN(triangle3, suffix, area_get)(BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(1, 0, 0),            \
                                                            BG_FN(vector3, suffix, make)(0, 1, 0)),                                                  \
                         (scalar)0.5, tol));                                                                                                         \
    vector = BG_FN(triangle3, suffix, normal_get)(BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(1, 0, 0),                      \
                                                  BG_FN(vector3, suffix, make)(0, 1, 0));                                                            \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, vector, 0, 0, 1, tol));                                                                       \
    B_GEOMETRY_REQUIRE(BG_FN(triangle3, suffix, barycentric_get)(BG_FN(vector3, suffix, make)((scalar)0.25, (scalar)0.25, 0),                        \
                                                                 BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(1, 0, 0),       \
                                                                 BG_FN(vector3, suffix, make)(0, 1, 0), &u, &v, &w));                                \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(u, (scalar)0.5, tol) && B_GEOMETRY_CLOSE(v, (scalar)0.25, tol) && B_GEOMETRY_CLOSE(w, (scalar)0.25, tol));   \
    B_GEOMETRY_REQUIRE(!BG_FN(triangle3, suffix, barycentric_get)(BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(0, 0, 0),      \
                                                                  BG_FN(vector3, suffix, make)(1, 1, 1), BG_FN(vector3, suffix, make)(2, 2, 2), &u,  \
                                                                  &v, &w));                                                                          \
                                                                                                                                                     \
    vector = BG_FN(triangle3, suffix, closest_point_get)(BG_FN(vector3, suffix, make)((scalar)0.25, (scalar)0.25, 3),                                \
                                                         BG_FN(vector3, suffix, make)(0, 0, 0), BG_FN(vector3, suffix, make)(1, 0, 0),               \
                                                         BG_FN(vector3, suffix, make)(0, 1, 0));                                                     \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, vector, (scalar)0.25, (scalar)0.25, 0, tol));                                                 \
    vector = BG_FN(triangle3, suffix, closest_point_get)(BG_FN(vector3, suffix, make)(-1, -1, 0), BG_FN(vector3, suffix, make)(0, 0, 0),             \
                                                         BG_FN(vector3, suffix, make)(1, 0, 0), BG_FN(vector3, suffix, make)(0, 1, 0));              \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, vector, 0, 0, 0, tol));                                                                       \
    vector = BG_FN(triangle3, suffix, closest_point_get)(BG_FN(vector3, suffix, make)(2, -1, 0), BG_FN(vector3, suffix, make)(0, 0, 0),              \
                                                         BG_FN(vector3, suffix, make)(1, 0, 0), BG_FN(vector3, suffix, make)(0, 1, 0));              \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, vector, 1, 0, 0, tol));                                                                       \
    vector = BG_FN(triangle3, suffix, closest_point_get)(BG_FN(vector3, suffix, make)(-1, 2, 0), BG_FN(vector3, suffix, make)(0, 0, 0),              \
                                                         BG_FN(vector3, suffix, make)(1, 0, 0), BG_FN(vector3, suffix, make)(0, 1, 0));              \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, vector, 0, 1, 0, tol));                                                                       \
    vector = BG_FN(triangle3, suffix, closest_point_get)(BG_FN(vector3, suffix, make)((scalar)0.5, -1, 0), BG_FN(vector3, suffix, make)(0, 0, 0),    \
                                                         BG_FN(vector3, suffix, make)(1, 0, 0), BG_FN(vector3, suffix, make)(0, 1, 0));              \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, vector, (scalar)0.5, 0, 0, tol));                                                             \
    vector = BG_FN(triangle3, suffix, closest_point_get)(BG_FN(vector3, suffix, make)(-1, (scalar)0.5, 0), BG_FN(vector3, suffix, make)(0, 0, 0),    \
                                                         BG_FN(vector3, suffix, make)(1, 0, 0), BG_FN(vector3, suffix, make)(0, 1, 0));              \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, vector, 0, (scalar)0.5, 0, tol));                                                             \
    vector = BG_FN(triangle3, suffix, closest_point_get)(BG_FN(vector3, suffix, make)(1, 1, 0), BG_FN(vector3, suffix, make)(0, 0, 0),               \
                                                         BG_FN(vector3, suffix, make)(1, 0, 0), BG_FN(vector3, suffix, make)(0, 1, 0));              \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, vector, (scalar)0.5, (scalar)0.5, 0, tol));                                                   \
                                                                                                                                                     \
    vector = BG_FN(segment3, suffix, closest_point_get)(BG_FN(vector3, suffix, make)(1, 1, 0), BG_FN(vector3, suffix, make)(0, 0, 0),                \
                                                        BG_FN(vector3, suffix, make)(2, 0, 0));                                                      \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, vector, 1, 0, 0, tol));                                                                       \
    vector = BG_FN(segment3, suffix, closest_point_get)(BG_FN(vector3, suffix, make)(-1, 1, 0), BG_FN(vector3, suffix, make)(0, 0, 0),               \
                                                        BG_FN(vector3, suffix, make)(2, 0, 0));                                                      \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, vector, 0, 0, 0, tol));                                                                       \
    vector = BG_FN(segment3, suffix, closest_point_get)(BG_FN(vector3, suffix, make)(3, 1, 0), BG_FN(vector3, suffix, make)(0, 0, 0),                \
                                                        BG_FN(vector3, suffix, make)(2, 0, 0));                                                      \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, vector, 2, 0, 0, tol));                                                                       \
    vector = BG_FN(segment3, suffix, closest_point_get)(BG_FN(vector3, suffix, make)(3, 1, 0), BG_FN(vector3, suffix, make)(1, 1, 1),                \
                                                        BG_FN(vector3, suffix, make)(1, 1, 1));                                                      \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, vector, 1, 1, 1, tol));                                                                       \
                                                                                                                                                     \
    return 0;                                                                                                                                        \
  }

#define B_GEOMETRY_SAMPLING_SUITE(suffix, scalar, tol, pi)                                                                                           \
  static int b_geometry_sampling_##suffix(void) {                                                                                                    \
    BG_TY(Vector2, suffix) disk;                                                                                                                     \
    BG_TY(Vector3, suffix) direction;                                                                                                                \
    BG_TY(Vector3, suffix) tangent;                                                                                                                  \
    BG_TY(Vector3, suffix) bitangent;                                                                                                                \
    BG_TY(Vector3, suffix) normal;                                                                                                                   \
    BG_TY(Vector3, suffix) crossed;                                                                                                                  \
    scalar mean_sphere;                                                                                                                              \
    scalar mean_hemisphere;                                                                                                                          \
    scalar mean_cosine;                                                                                                                              \
    scalar u;                                                                                                                                        \
    scalar v;                                                                                                                                        \
    int    i;                                                                                                                                        \
    int    j;                                                                                                                                        \
                                                                                                                                                     \
    mean_sphere     = 0;                                                                                                                             \
    mean_hemisphere = 0;                                                                                                                             \
    mean_cosine     = 0;                                                                                                                             \
                                                                                                                                                     \
    /* A midpoint grid over the unit square exercises every mapping, including the concentric sector seams. */                                       \
    for (i = 0; i < 64; i++) {                                                                                                                       \
      for (j = 0; j < 64; j++) {                                                                                                                     \
        u = ((scalar)i + (scalar)0.5) / (scalar)64;                                                                                                  \
        v = ((scalar)j + (scalar)0.5) / (scalar)64;                                                                                                  \
                                                                                                                                                     \
        disk = BG_FN(sampling, suffix, disk_concentric)(u, v);                                                                                       \
        B_GEOMETRY_REQUIRE((disk.x * disk.x) + (disk.y * disk.y) <= (scalar)1 + (tol));                                                              \
                                                                                                                                                     \
        direction = BG_FN(sampling, suffix, sphere_uniform)(u, v);                                                                                   \
        B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(vector3, suffix, magnitude)(direction), 1, (tol) * 4));                                            \
        mean_sphere += direction.z;                                                                                                                  \
                                                                                                                                                     \
        direction = BG_FN(sampling, suffix, hemisphere_uniform)(u, v);                                                                               \
        B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(vector3, suffix, magnitude)(direction), 1, (tol) * 4) && direction.z >= 0);                        \
        mean_hemisphere += direction.z;                                                                                                              \
                                                                                                                                                     \
        direction = BG_FN(sampling, suffix, hemisphere_cosine)(u, v);                                                                                \
        B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(vector3, suffix, magnitude)(direction), 1, (tol) * 4) && direction.z >= 0);                        \
        mean_cosine += direction.z;                                                                                                                  \
                                                                                                                                                     \
        direction = BG_FN(sampling, suffix, cone_uniform)(u, v, (scalar)0.5);                                                                        \
        B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(vector3, suffix, magnitude)(direction), 1, (tol) * 4) && direction.z >= (scalar)0.5 - (tol));      \
      }                                                                                                                                              \
    }                                                                                                                                                \
                                                                                                                                                     \
    mean_sphere /= (scalar)4096;                                                                                                                     \
    mean_hemisphere /= (scalar)4096;                                                                                                                 \
    mean_cosine /= (scalar)4096;                                                                                                                     \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(mean_sphere, 0, (tol) * 4));                                                                                 \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(mean_hemisphere, (scalar)0.5, (tol) * 4));                                                                   \
    /* The expected cosine-weighted mean of z is 2/3; the grid is a quadrature, so the bound is loose. */                                            \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(mean_cosine, (scalar)2 / (scalar)3, (scalar)0.01));                                                          \
                                                                                                                                                     \
    disk = BG_FN(sampling, suffix, disk_concentric)((scalar)0.5, (scalar)0.5);                                                                       \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(disk.x, 0, tol) && B_GEOMETRY_CLOSE(disk.y, 0, tol));                                                        \
    direction = BG_FN(sampling, suffix, cone_uniform)(0, 0, (scalar)0.5);                                                                            \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, direction, 0, 0, 1, tol));                                                                    \
    direction = BG_FN(sampling, suffix, cone_uniform)(1, 0, (scalar)0.5);                                                                            \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(direction.z, (scalar)0.5, tol));                                                                             \
                                                                                                                                                     \
    /* The basis is orthonormal and right-handed for normals on both z hemispheres and off-axis. */                                                  \
    for (i = 0; i < 4; i++) {                                                                                                                        \
      if (i == 0) {                                                                                                                                  \
        normal = BG_FN(vector3, suffix, make)(0, 0, 1);                                                                                              \
      } else if (i == 1) {                                                                                                                           \
        normal = BG_FN(vector3, suffix, make)(0, 0, -1);                                                                                             \
      } else if (i == 2) {                                                                                                                           \
        normal = BG_FN(vector3, suffix, make)(1, 0, 0);                                                                                              \
      } else {                                                                                                                                       \
        B_GEOMETRY_REQUIRE(BG_FN(vector3, suffix, normalize)(BG_FN(vector3, suffix, make)(1, 2, 3), &normal));                                       \
      }                                                                                                                                              \
                                                                                                                                                     \
      BG_FN(sampling, suffix, orthonormal_basis)(normal, &tangent, &bitangent);                                                                      \
      B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(vector3, suffix, dot)(tangent, normal), 0, (tol) * 4));                                              \
      B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(vector3, suffix, dot)(bitangent, normal), 0, (tol) * 4));                                            \
      B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(vector3, suffix, dot)(tangent, bitangent), 0, (tol) * 4));                                           \
      B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(vector3, suffix, magnitude)(tangent), 1, (tol) * 4));                                                \
      B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(vector3, suffix, magnitude)(bitangent), 1, (tol) * 4));                                              \
      crossed = BG_FN(vector3, suffix, cross)(tangent, bitangent);                                                                                   \
      B_GEOMETRY_REQUIRE(B_GEOMETRY_VECTOR_CLOSE(suffix, crossed, normal.x, normal.y, normal.z, (tol) * 4));                                         \
    }                                                                                                                                                \
                                                                                                                                                     \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(sampling, suffix, power_heuristic)(1, 1), (scalar)0.5, tol));                                          \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(sampling, suffix, power_heuristic)(1, 0), 1, tol));                                                    \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(sampling, suffix, power_heuristic)(0, 1), 0, tol));                                                    \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(sampling, suffix, power_heuristic)(0, 0), 0, tol));                                                    \
    B_GEOMETRY_REQUIRE(B_GEOMETRY_CLOSE(BG_FN(sampling, suffix, power_heuristic)(2, 1), (scalar)0.8, tol));                                          \
                                                                                                                                                     \
    return 0;                                                                                                                                        \
  }

B_GEOMETRY_QUATERNION_SUITE(f32, real32, 0.0001F, BLAZE_NUMERICS_PI_F32)
B_GEOMETRY_QUATERNION_SUITE(f64, real64, 0.0000000001, BLAZE_NUMERICS_PI_F64)
B_GEOMETRY_QUATERNION_SUITE(f, f_real, B_GEOMETRY_F_REAL_TOLERANCE, BLAZE_NUMERICS_PI)
B_GEOMETRY_MATRIX_SUITE(f32, real32, 0.0001F, BLAZE_NUMERICS_PI_F32)
B_GEOMETRY_MATRIX_SUITE(f64, real64, 0.0000000001, BLAZE_NUMERICS_PI_F64)
B_GEOMETRY_MATRIX_SUITE(f, f_real, B_GEOMETRY_F_REAL_TOLERANCE, BLAZE_NUMERICS_PI)
B_GEOMETRY_BOUNDS_SUITE(f32, real32, 0.0001F, BLAZE_NUMERICS_PI_F32)
B_GEOMETRY_BOUNDS_SUITE(f64, real64, 0.0000000001, BLAZE_NUMERICS_PI_F64)
B_GEOMETRY_BOUNDS_SUITE(f, f_real, B_GEOMETRY_F_REAL_TOLERANCE, BLAZE_NUMERICS_PI)
B_GEOMETRY_SAMPLING_SUITE(f32, real32, 0.0001F, BLAZE_NUMERICS_PI_F32)
B_GEOMETRY_SAMPLING_SUITE(f64, real64, 0.0000000001, BLAZE_NUMERICS_PI_F64)
B_GEOMETRY_SAMPLING_SUITE(f, f_real, B_GEOMETRY_F_REAL_TOLERANCE, BLAZE_NUMERICS_PI)

int main(void) {
  if (b_geometry_quaternion_f32() != 0 || b_geometry_quaternion_f64() != 0 || b_geometry_quaternion_f() != 0) {
    return 1;
  }

  if (b_geometry_matrix_f32() != 0 || b_geometry_matrix_f64() != 0 || b_geometry_matrix_f() != 0) {
    return 1;
  }

  if (b_geometry_bounds_f32() != 0 || b_geometry_bounds_f64() != 0 || b_geometry_bounds_f() != 0) {
    return 1;
  }

  if (b_geometry_sampling_f32() != 0 || b_geometry_sampling_f64() != 0 || b_geometry_sampling_f() != 0) {
    return 1;
  }

  return 0;
}
