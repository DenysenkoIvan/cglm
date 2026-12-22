/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#ifndef cglm_affine_post_h
#define cglm_affine_post_h

/*
 Functions:
   CGLM_INLINE void glm_translated_to(CGLM_CONST mat4 m, const vec3 v, mat4 dest);
   CGLM_INLINE void glm_translated(mat4 m, const vec3 v);
   CGLM_INLINE void glm_translated_x(mat4 m, float to);
   CGLM_INLINE void glm_translated_y(mat4 m, float to);
   CGLM_INLINE void glm_translated_z(mat4 m, float to);
   CGLM_INLINE void glm_rotated_x(CGLM_CONST mat4 m, float angle, mat4 dest);
   CGLM_INLINE void glm_rotated_y(CGLM_CONST mat4 m, float angle, mat4 dest);
   CGLM_INLINE void glm_rotated_z(CGLM_CONST mat4 m, float angle, mat4 dest);
   CGLM_INLINE void glm_rotated(mat4 m, float angle, const vec3 axis);
   CGLM_INLINE void glm_rotated_at(mat4 m, const vec3 pivot, float angle, const vec3 axis);
   CGLM_INLINE void glm_spinned(mat4 m, float angle, const vec3 axis);
 */

#include "common.h"
#include "util.h"
#include "vec3.h"
#include "vec4.h"
#include "mat4.h"
#include "affine-mat.h"

/*!
 * @brief translate existing transform matrix by v vector
 *        and stores result in same matrix
 *
 *  this is POST transform, applies to existing transform as last transform
 *
 * @param[in, out]  m  affine transform
 * @param[in]       v  translate vector [x, y, z]
 */
CGLM_INLINE
void
glm_translated(mat4 m, const vec3 v) {
  glm_vec3_add(m[3], v, m[3]);
}

/*!
 * @brief translate existing transform matrix by v vector
 *        and store result in dest
 *
 * source matrix will remain same
 *
 *  this is POST transform, applies to existing transform as last transform
 *
 * @param[in]  m    affine transform
 * @param[in]  v    translate vector [x, y, z]
 * @param[out] dest translated matrix
 */
CGLM_INLINE
void
glm_translated_to(CGLM_CONST mat4 m, const vec3 v, mat4 dest) {
  glm_mat4_copy(m, dest);
  glm_translated(dest, v);
}

/*!
 * @brief translate existing transform matrix by x factor
 *
 *  this is POST transform, applies to existing transform as last transform
 *
 * @param[in, out]  m  affine transform
 * @param[in]       x  x factor
 */
CGLM_INLINE
void
glm_translated_x(mat4 m, float x) {
  m[3][0] += x;
}

/*!
 * @brief translate existing transform matrix by y factor
 *
 *  this is POST transform, applies to existing transform as last transform
 *
 * @param[in, out]  m  affine transform
 * @param[in]       y  y factor
 */
CGLM_INLINE
void
glm_translated_y(mat4 m, float y) {
  m[3][1] += y;
}

/*!
 * @brief translate existing transform matrix by z factor
 *
 *  this is POST transform, applies to existing transform as last transform
 *
 * @param[in, out]  m  affine transform
 * @param[in]       z  z factor
 */
CGLM_INLINE
void
glm_translated_z(mat4 m, float z) {
  m[3][2] += z;
}

/*!
 * @brief rotate existing transform matrix around X axis by angle
 *        and store result in dest
 *
 *  this is POST transform, applies to existing transform as last transform
 *
 * @param[in]   m      affine transform
 * @param[in]   angle  angle (radians)
 * @param[out]  dest   rotated matrix
 */
CGLM_INLINE
void
glm_rotated_x(CGLM_CONST mat4 m, float angle, mat4 dest) {
  float c = cosf(angle), s = sinf(angle);
  CGLM_ALIGN(16) vec4 c4 = {1.0f, c, c, 1.0f}, s4 = {0.0f, -s, s, 0.0f};
  int i;

  for (i = 0; i < 4; i++) {
    CGLM_ALIGN(16) vec4 v = {0.0f, m[i][2], m[i][1], 0.0f};

    glm_vec4_mul(v, s4, v);
    glm_vec4_muladd(m[i], c4, v);
    glm_vec4_copy(v, dest[i]);
  }
}

/*!
 * @brief rotate existing transform matrix around Y axis by angle
 *        and store result in dest
 *
 *  this is POST transform, applies to existing transform as last transform
 *
 * @param[in]   m      affine transform
 * @param[in]   angle  angle (radians)
 * @param[out]  dest   rotated matrix
 */
CGLM_INLINE
void
glm_rotated_y(CGLM_CONST mat4 m, float angle, mat4 dest) {
  float c = cosf(angle), s = sinf(angle);
  CGLM_ALIGN(16) vec4 c4 = {c, 1.0f, c, 1.0f}, s4 = {s, 0.0f, -s, 0.0f};
  int i;

  for (i = 0; i < 4; i++) {
    CGLM_ALIGN(16) vec4 v = {m[i][2], 0.0f, m[i][0], 0.0f};

    glm_vec4_mul(v, s4, v);
    glm_vec4_muladd(m[i], c4, v);
    glm_vec4_copy(v, dest[i]);
  }
}

/*!
 * @brief rotate existing transform matrix around Z axis by angle
 *        and store result in dest
 *
 *  this is POST transform, applies to existing transform as last transform
 *
 * @param[in]   m      affine transform
 * @param[in]   angle  angle (radians)
 * @param[out]  dest   rotated matrix
 */
CGLM_INLINE
void
glm_rotated_z(CGLM_CONST mat4 m, float angle, mat4 dest) {
  float c = cosf(angle), s = sinf(angle);
  CGLM_ALIGN(16) vec4 c4 = {c, c, 1.0f, 1.0f}, s4 = {-s, s, 0.0f, 0.0f};
  int i;

  for (i = 0; i < 4; i++) {
    CGLM_ALIGN(16) vec4 v = {m[i][1], m[i][0], 0.0f, 0.0f};

    glm_vec4_mul(v, s4, v);
    glm_vec4_muladd(m[i], c4, v);
    glm_vec4_copy(v, dest[i]);
  }
}

/*!
 * @brief rotate existing transform matrix around given axis by angle
 *
 *  this is POST transform, applies to existing transform as last transform
 *
 * @param[in, out]  m      affine transform
 * @param[in]       angle  angle (radians)
 * @param[in]       axis   axis
 */
CGLM_INLINE
void
glm_rotated(mat4 m, float angle, const vec3 axis) {
  CGLM_ALIGN_MAT mat4 rot;
  glm_rotate_make(rot, angle, axis);
  glm_mat4_mulv(rot, m[3], rot[3]);
  glm_mul_rot(rot, m, m);
}

/*!
 * @brief rotate existing transform
 *        around given axis by angle at given pivot point (rotation center)
 *
 *  this is POST transform, applies to existing transform as last transform
 *
 * @param[in, out]  m      affine transform
 * @param[in]       pivot  rotation center
 * @param[in]       angle  angle (radians)
 * @param[in]       axis   axis
 */
CGLM_INLINE
void
glm_rotated_at(mat4 m, const vec3 pivot, float angle, const vec3 axis) {
  CGLM_ALIGN_MAT mat4 rot;

  glm_rotate_make(rot, angle, axis);
  glm_vec3_copy(pivot, rot[3]);

  glm_vec4_muladds(rot[0], m[3][0] - pivot[0], rot[3]);
  glm_vec4_muladds(rot[1], m[3][1] - pivot[1], rot[3]);
  glm_vec4_muladds(rot[2], m[3][2] - pivot[2], rot[3]);

  glm_mul_rot(rot, m, m);
}

/*!
 * @brief rotate existing transform matrix around given axis by angle around self (doesn't affected by position)
 *
 *  this is POST transform, applies to existing transform as last transform
 *
 * @param[in, out]  m      affine transform
 * @param[in]       angle  angle (radians)
 * @param[in]       axis   axis
 */
CGLM_INLINE
void
glm_spinned(mat4 m, float angle, const vec3 axis) {
  CGLM_ALIGN_MAT mat4 rot;
  glm_rotate_atm(rot, m[3], angle, axis);
  glm_mat4_mul(rot, m, m);
}

#endif /* cglm_affine_post_h */
