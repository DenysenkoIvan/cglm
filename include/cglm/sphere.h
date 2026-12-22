/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#ifndef cglm_sphere_h
#define cglm_sphere_h

#include "common.h"
#include "mat4.h"

/*
  Sphere Representation in cglm: [center.x, center.y, center.z, radii]

  You could use this representation or you can convert it to vec4 before call
  any function
 */

/*!
 * @brief helper for getting sphere radius
 *
 * @param[in]   s  sphere
 *
 * @return returns radii
 */
CGLM_INLINE
float
glm_sphere_radii(const vec4 s) {
  return s[3];
}

/*!
 * @brief apply transform to sphere, it is just wrapper for glm_mat4_mulv3
 *
 * @param[in]  s    sphere
 * @param[in]  m    transform matrix
 * @param[out] dest transformed sphere
 */
CGLM_INLINE
void
glm_sphere_transform(const vec4 s, CGLM_CONST mat4 m, vec4 dest) {
  glm_mat4_mulv3(m, s, 1.0f, dest);
  dest[3] = s[3];
}

/*!
 * @brief merges two spheres and creates a new one
 *
 * two sphere must be in same space, for instance if one in world space then
 * the other must be in world space too, not in local space.
 *
 * @param[in]  s1   sphere 1
 * @param[in]  s2   sphere 2
 * @param[out] dest merged/extended sphere
 */
CGLM_INLINE
void
glm_sphere_merge(const vec4 s1, const vec4 s2, vec4 dest) {
  vec3  v;
  float dist, diff;

  glm_vec3_sub(s2, s1, v);

  dist = glm_vec3_norm(v);
  diff = s2[3] - s1[3];

  if (dist <= fabsf(diff)) {
    glm_vec4_ucopy(diff > 0.0f ? s2 : s1, dest);
    return;
  }

  glm_vec3_scale(v, 0.5f + 0.5f * diff / dist, v);
  glm_vec3_add(s1, v, dest);
  dest[3] = (dist + s1[3] + s2[3]) * 0.5f;
}

/*!
 * @brief check if two sphere intersects
 *
 * @param[in]   s1  sphere
 * @param[in]   s2  other sphere
 */
CGLM_INLINE
bool
glm_sphere_sphere(const vec4 s1, const vec4 s2) {
  return glm_vec3_distance2(s1, s2) <= glm_pow2(s1[3] + s2[3]);
}

/*!
 * @brief check if sphere intersects with point
 *
 * @param[in]   s      sphere
 * @param[in]   point  point
 */
CGLM_INLINE
bool
glm_sphere_point(const vec4 s, const vec3 point) {
  float rr;
  rr = s[3] * s[3];
  return glm_vec3_distance2(point, s) <= rr;
}

#endif /* cglm_sphere_h */
