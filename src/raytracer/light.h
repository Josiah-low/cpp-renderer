#pragma once
#include "../core/vec3.h"
#include <cassert>

enum class LightType { AMBIENT, POINT, DIRECTIONAL };

struct Light {

  LightType type;
  Vec3 position;
  // use 3 floats to represent r, g, b channels for light color instead of
  // the Color Struct, so that can do light multiplication with a Color without
  // clamping
  Vec3 color;

  // light color channel values are fractions, NOT the 0-255 range
  Light(LightType type, const Vec3 &position, const Vec3 &color)
      : type(type), position(position), color(color) {
    assert(color.x >= 0);
    assert(color.y >= 0);
    assert(color.z >= 0);
  }

  // light color channel values are fractions, NOT the 0-255 range
  Light(LightType type, float x, float y, float z, const Vec3 &color)
      : Light(type, Vec3(x, y, z), color) {}

  // light color channel values are fractions, NOT the 0-255 range
  Light(LightType type, float x, float y, float z, float r, float g, float b)
      : Light(type, Vec3(x, y, z), Vec3(r, g, b)) {}

  // light color channel values are fractions, NOT the 0-255 range
  Light(LightType type, const Vec3 &position, int r, int g, int b)
      : Light(type, position, Vec3(r, g, b)) {}
};