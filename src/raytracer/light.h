#pragma once
#include "../core/vec3.h"
#include <cassert>
#include <iostream>

// only for Point and Directional lights, ambient light is specified as a Vec3
// explicitly in the scene
struct Light {
  // use 3 floats to represent r, g, b channels for light color instead of
  // the Color Struct, so that can do light multiplication with a Color without
  // clamping
  Vec3 color;

  Light(float r, float g, float b) : color(Vec3(r, g, b)) {
    assert(r >= 0);
    assert(g >= 0);
    assert(b >= 0);
  }

  explicit Light(const Vec3 &color) : color(color) {}

  virtual ~Light() { std::cout << "Light destructor called." << std::endl; };

  virtual Vec3 computeLighting(const Vec3 &pointPosition,
                               const Vec3 &pointNormal) = 0;
};

struct PointLight : public Light {
  Vec3 position;

  PointLight(float r, float g, float b, float x, float y, float z)
      : Light(Vec3(r, g, b)), position(Vec3(x, y, z)) {}

  PointLight(const Vec3 &color, float x, float y, float z)
      : Light(color), position(Vec3(x, y, z)) {}

  PointLight(const Vec3 &color, const Vec3 &position)
      : Light(color), position(position) {}

  PointLight(float r, float g, float b, const Vec3 &position)
      : Light(Vec3(r, g, b)), position(position) {}

  ~PointLight() override {
    std::cout << "PointLight destructor called." << std::endl;
  };

  Vec3 computeLighting(const Vec3 &pointPosition,
                       const Vec3 &pointNormal) override {
    // L
    Vec3 pointToLight = this->position - pointPosition;
    // N•L
    float scaleFactor = std::max(
        dot(pointNormal.normalized(), pointToLight.normalized()), 0.0f);
    // light color * N•L
    return this->color * scaleFactor;
  };
};

struct DirectionalLight : public Light {
  Vec3 direction;

  DirectionalLight(float r, float g, float b, float x, float y, float z)
      : Light(Vec3(r, g, b)), direction(Vec3(x, y, z)) {}

  DirectionalLight(const Vec3 &color, float x, float y, float z)
      : Light(color), direction(Vec3(x, y, z)) {}

  DirectionalLight(const Vec3 &color, const Vec3 &direction)
      : Light(color), direction(direction) {}

  DirectionalLight(float r, float g, float b, const Vec3 &direction)
      : Light(Vec3(r, g, b)), direction(direction) {}

  ~DirectionalLight() override {
    std::cout << "DirectionalLight destructor called." << std::endl;
  };

  Vec3 computeLighting(const Vec3 & /*pointPosition*/,
                       const Vec3 &pointNormal) override {
    // L = -this->direction
    Vec3 pointToLight = -this->direction;   
    // N•L
    float scaleFactor = std::max(
        // ensures that N•L >= 0. Backfaces resolve to N•L = 0, so this light will return 0 vector
        dot(pointNormal.normalized(), pointToLight.normalized()), 0.0f);
    // light color * N•L
    return this->color * scaleFactor;
  };
};