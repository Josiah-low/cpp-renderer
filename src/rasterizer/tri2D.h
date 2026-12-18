#pragma once

#include "../core/vec2.h"

struct Tri2D {
  Vec2 p0;
  Vec2 p1;
  Vec2 p2;

  Tri2D(const Vec2 &p0, const Vec2 &p1, const Vec2 &p2)
      : p0(p0), p1(p1), p2(p2) {}

  Tri2D(float p0_x, float p0_y, float p1_x, float p1_y, float p2_x, float p2_y)
      : Tri2D(Vec2(p0_x, p0_y), Vec2(p1_x, p1_y), Vec2(p2_x, p2_y)){}
};