#pragma once
#include "../core/vec3.h"
#include <cassert>

struct Light {
  // use 3 floats to represent r, g, b channels for light color instead of
  // the Color Struct, so that can do light multiplication with a Color without
  // clamping
  Vec3 color;

  Light(float r, float g, float b) : color(Vec3(r, g, b)){};

  Light(const Vec3 &color) : color(color){};
};

struct AmbientLight : public Light {
  AmbientLight(float r, float g, float b) : Light(Vec3(float)){};

  AmbientLight(const Vec3 &color) : Light(color){};
};

struct PointLight : public Light {
  Vec3 position;

  PointLight(float r, float g, float b, float x, float y, float z)
      : Light(Vec3(r, g, b)), position(Vec3(x, y, z)){};

  PointLight(const Vec3 &color, float x, float y, float z)
      : Light(color), position(Vec3(x, y, z)){};

  PointLight(const Vec3 &color, const Vec3 &position)
      : Light(color), position(position){};

  PointLight(float r, float g, float b, const Vec3 &position)
      : Light(Vec3(r, g, b)), position(position){};
};

struct DirectionalLight : public Light {
  Vec3 direction;

  DirectionalLight(float r, float g, float b, float x, float y, float z)
      : Light(Vec3(r, g, b)), direction(Vec3(x, y, z)){};

  DirectionalLight(const Vec3 &color, float x, float y, float z)
      : Light(color), direction(Vec3(x, y, z)){};

  DirectionalLight(const Vec3 &color, const Vec3 &direction)
      : Light(color), direction(direction){};

  DirectionalLight(float r, float g, float b, const Vec3 &direction)
      : Light(Vec3(r, g, b)), direction(direction){};
};