#pragma once
#include "../core/color.h"
#include "../core/vec3.h"
#include <cassert>

struct Light {

  Vec3 position;
  // use 3 floats to represent r, g, b channels for light color instead of
  // the Color Struct, so that can do light multiplication with a Color without
  // clamping
  Vec3 color;

  // light color channel values are fractions, NOT the 0-255 range
  Light(const Vec3 &position, const Vec3 &color)
      : position(position), color(color) {
    assert(color.x >= 0);
    assert(color.y >= 0);
    assert(color.z >= 0);
  }

  // light color channel values are fractions, NOT the 0-255 range
  Light(float x, float y, float z, const Vec3 &color)
      : position(Vec3(x, y, z)), color(color) {
    assert(color.x >= 0);
    assert(color.y >= 0);
    assert(color.z >= 0);
  }

  // light color channel values are fractions, NOT the 0-255 range
  Light(float x, float y, float z, float r, float g, float b)
      : position(Vec3(x, y, z)), color(Vec3(r, g, b)) {
    assert(r >= 0);
    assert(g >= 0);
    assert(b >= 0);
  }

  // light color channel values are fractions, NOT the 0-255 range
  Light(const Vec3 &position, int r, int g, int b)
      : position(position), color(Vec3(r, g, b)) {
    assert(r >= 0);
    assert(g >= 0);
    assert(b >= 0);
  }
};