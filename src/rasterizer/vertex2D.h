#pragma once

#include "core/vec2.h"
#include "core/vec3.h"

#include <cassert>

// vertex with its attributes
struct Vertex2D {
  // position on 2D screen
  Vec2 position;
  // color defined as 3 RGB float values, each [0.0, 1.0]
  Vec3 color;

  Vertex2D(const Vec2 &position, const Vec3 &color)
      : position(position), color(color) {
    assert(color.x >= 0.0f && color.x <= 1.0f);
    assert(color.y >= 0.0f && color.y <= 1.0f);
    assert(color.z >= 0.0f && color.z <= 1.0f);
  }

  Vertex2D(float x, float y, float r, float g, float b)
      : Vertex2D(Vec2(x, y), Vec3(r, g, b)) {}

  Vertex2D(const Vec2 &position, float r, float g, float b)
      : Vertex2D(position, Vec3(r, g, b)) {}

  Vertex2D(float x, float y, const Vec3 &color) : Vertex2D(Vec2(x, y), color) {}
};