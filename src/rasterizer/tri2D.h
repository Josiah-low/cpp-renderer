#pragma once

#include "../core/vec2.h"

struct Tri2D {
  Vec2 P0;
  Vec2 P1;
  Vec2 P2;

  Tri2D(const Vec2 &P0, const Vec2 &P1, const Vec2 &P2)
      : P0(P0), P1(P1), P2(P2) {}

  Tri2D(float P0_x, float P0_y, float P1_x, float P1_y, float P2_x, float P2_y)
      : Tri2D(Vec2(P0_x, P0_y), Vec2(P1_x, P1_y), Vec2(P2_x, P2_y)){}
};