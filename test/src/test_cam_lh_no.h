/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#include "test_common.h"
#include "../../include/cglm/clipspace/persp_lh_no.h"
#include "../../include/cglm/call/clipspace/persp_lh_no.h"
#include "../../include/cglm/clipspace/ortho_lh_no.h"
#include "../../include/cglm/call/clipspace/ortho_lh_no.h"

TEST_IMPL(GLM_PREFIX, perspective_lh_no) {
  mat4 dst;
  const float fovy     = glm_rad(45.0f);
  const float aspect   = 640/480.0f;
  const float zNearVal = 0.1f;
  const float zFarVal  = 100.0f;

  GLM(perspective_lh_no)(fovy, aspect, zNearVal, zFarVal, dst);

  /* Sanity mk. I: longhand version */
  ASSERT(test_eq(dst[0][0],  1.0f / (tanf(fovy / 2) * aspect)))
  ASSERT(test_eq(dst[1][1],  1.0f / tanf(fovy / 2)))
  ASSERT(test_eq(dst[2][2],  (zFarVal + zNearVal) / (zFarVal - zNearVal)))
  ASSERT(test_eq(dst[2][3],  1.0f))
  ASSERT(test_eq(dst[3][2], -2 * zFarVal * zNearVal / (zFarVal - zNearVal)))

  /* Sanity mk. II */
  /*reference test data for glm_perspective_lh_no*/
  mat4 cmp = {0};
  cmp[0][0] =  1.8106601f;
  cmp[1][1] =  2.4142134f;
  cmp[2][2] =  1.0020020f;
  cmp[2][3] =  1.0000000f;
  cmp[3][2] = -0.2002002f;

  return test_assert_mat4_eq(dst, cmp);
}

TEST_IMPL(GLM_PREFIX, frustum_lh_no) {
  mat4  proj;
  vec4  v, nearLB = {-0.4f, -0.3f, 0.5f, 1.0f},
        farRT  = {70.0f, 60.0f, 50.0f, 1.0f};
  float n, f, t, b, l, r;

  GLM(frustum_lh_no)(-0.4f, 0.7f, -0.3f, 0.6f, 0.5f, 50.0f, proj);

  glm_mat4_mulv(proj, nearLB, v);
  ASSERT(test_eq(v[0] / v[3], -1.0f))
  ASSERT(test_eq(v[1] / v[3], -1.0f))
  ASSERT(test_eq(v[2] / v[3], -1.0f))

  glm_mat4_mulv(proj, farRT, v);
  ASSERT(test_eq(v[0] / v[3], 1.0f))
  ASSERT(test_eq(v[1] / v[3], 1.0f))
  ASSERT(test_eq(v[2] / v[3], 1.0f))

  GLM(persp_decomp_lh_no)(proj, &n, &f, &t, &b, &l, &r);
  ASSERT(fabsf(l + 0.4f) < 0.0001f)
  ASSERT(fabsf(r - 0.7f) < 0.0001f)
  ASSERT(fabsf(b + 0.3f) < 0.0001f)
  ASSERT(fabsf(t - 0.6f) < 0.0001f)

  l = r = t = b = 0.0f;
  GLM(persp_decomp_x_lh_no)(proj, &l, &r);
  GLM(persp_decomp_y_lh_no)(proj, &t, &b);
  ASSERT(fabsf(l + 0.4f) < 0.0001f)
  ASSERT(fabsf(r - 0.7f) < 0.0001f)
  ASSERT(fabsf(b + 0.3f) < 0.0001f)
  ASSERT(fabsf(t - 0.6f) < 0.0001f)

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, ortho_aabb_lh_no) {
  mat4 proj;
  vec3 box[2] = {{-2.0f, -3.0f, 1.0f}, {4.0f, 5.0f, 9.0f}};
  vec4 v, min = {-2.0f, -3.0f, 1.0f, 1.0f}, max = {4.0f, 5.0f, 9.0f, 1.0f};

  GLM(ortho_aabb_lh_no)(box, proj);
  glm_mat4_mulv(proj, min, v);
  ASSERT(test_eq(v[0], -1.0f))
  ASSERT(test_eq(v[1], -1.0f))
  ASSERT(test_eq(v[2], -1.0f))
  glm_mat4_mulv(proj, max, v);
  ASSERT(test_eq(v[0], 1.0f))
  ASSERT(test_eq(v[1], 1.0f))
  ASSERT(test_eq(v[2], 1.0f))

  GLM(ortho_aabb_p_lh_no)(box, 1.0f, proj);
  max[0] += 1.0f; max[1] += 1.0f; max[2] += 1.0f;
  glm_mat4_mulv(proj, max, v);
  ASSERT(test_eq(v[0], 1.0f))
  ASSERT(test_eq(v[2], 1.0f))

  GLM(ortho_aabb_pz_lh_no)(box, 1.0f, proj);
  glm_mat4_mulv(proj, max, v);
  ASSERT(test_eq(v[2], 1.0f))

  TEST_SUCCESS
}
