#pragma once

#include "core/vec3.h"
#include "rasterizer/vertex3D.h"

struct Tri3D {
  Vertex3D v0;
  Vertex3D v1;
  Vertex3D v2;

  Tri3D(const Vertex3D &v0, const Vertex3D &v1, const Vertex3D &v2)
      : v0(v0), v1(v1), v2(v2) {}

  // same color for all 3 vertices
  Tri3D(float v0_x, float v0_y, float v0_z, float v1_x, float v1_y, float v1_z,
        float v2_x, float v2_y, float v2_z, const Vec3 &color)
      : Tri3D(Vertex3D(v0_x, v0_y, v0_z, color),
              Vertex3D(v1_x, v1_y, v1_z, color),
              Vertex3D(v2_x, v2_y, v2_z, color)) {}

  // unique color per vertex
  Tri3D(float v0_x, float v0_y, , float v0_z, const Vec3 &v0_c, float v1_x,
        float v1_y, float v1_z, const Vec3 &v1_c, float v2_x, float v2_y,
        float v2_z, const Vec3 &v2_c)
      : Tri3D(Vertex3D(v0_x, v0_y, v0_z, v0_c),
              Vertex3D(v1_x, v1_y, v1_z, v1_c),
              Vertex3D(v2_x, v2_y, v2_z, v2_c)) {}
};