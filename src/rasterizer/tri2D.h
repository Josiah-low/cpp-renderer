#pragma once

#include "core/vec3.h"
#include "rasterizer/vertex2D.h"

struct Tri2D {
  Vertex2D v0;
  Vertex2D v1;
  Vertex2D v2;

  Tri2D(const Vertex2D &v0, const Vertex2D &v1, const Vertex2D &v2)
      : v0(v0), v1(v1), v2(v2) {}

  // same color for all 3 vertices
  Tri2D(float v0_x, float v0_y, float v1_x, float v1_y, float v2_x, float v2_y,
        const Vec3 &color)
      : Tri2D(Vertex2D(v0_x, v0_y, color), Vertex2D(v1_x, v1_y, color),
              Vertex2D(v2_x, v2_y, color)) {}

  // unique color per vertex
  Tri2D(float v0_x, float v0_y, const Vec3 &v0_c, float v1_x, float v1_y,
        const Vec3 &v1_c, float v2_x, float v2_y, const Vec3 &v2_c)
      : Tri2D(Vertex2D(v0_x, v0_y, v0_c), Vertex2D(v1_x, v1_y, v1_c),
              Vertex2D(v2_x, v2_y, v2_c)) {}
};