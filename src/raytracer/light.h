#pragma once
#include "../core/vec3.h"
#include <algorithm>
#include <cassert>
#include <cmath>

inline constexpr float POINT_LIGHT_SHADOW_RAY_T_MAX = 1.0f;
inline constexpr float DIRECTIONAL_LIGHT_SHADOW_RAY_T_MAX = INFINITY;
inline constexpr float SHADOW_RAY_T_MIN = 0.001f;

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

  virtual ~Light() {}

  // returns the vector from a given point to this light (unnormalized)
  virtual const Vec3 pointToLight(const Vec3 &pointPosition) = 0;

  // returns the tMax value for shadow ray intersection computation
  virtual float shadowRayTMax() const = 0;

  // computes this light's diffuse + specular contribution to a point
  Vec3 const computeLighting(const Vec3 &pointPosition, const Vec3 &pointNormal,
                             const Vec3 &pointToViewer, float shininess) {
    // N = normal at point
    Vec3 N = pointNormal.normalized();

    // L = point to light = NEGATIVE of this->direction, normalized
    Vec3 L = this->pointToLight(pointPosition).normalized();

    /* Diffuse calculation */

    // N•L, clamped to >= 0
    float diffuseScaleFactor = std::max(dot(N, L), 0.0f);

    // if hitting backface, no diffuse or specular contribution from this light
    if (diffuseScaleFactor == 0.0f) {
      return Vec3(0.0f, 0.0f, 0.0f);
    }

    // light color * N•L
    Vec3 diffuseLight = this->color * diffuseScaleFactor;

    /* Specular calculation */

    Vec3 specularLight(0.0f, 0.0f, 0.0f);

    if (shininess > 0.0f) {
      // only add specular lighting if sphere is not matte

      // reflectedRay = 2(N•L)N - L
      Vec3 reflectedRay = 2 * diffuseScaleFactor * N - L;

      // R = refelcted ray, normalized = (2(N•L)N - L).normalized()
      Vec3 R = reflectedRay.normalized();

      // V = point to viewer, normalized
      Vec3 V = pointToViewer.normalized();

      // R•V, clamped to >= 0
      float RdotV = std::max(dot(R, V), 0.0f);
      float specularScaleFactor = std::pow(RdotV, shininess);
      specularLight = this->color * specularScaleFactor;
    }

    return diffuseLight + specularLight;
  }
};

struct PointLight : public Light {
  Vec3 position;

  PointLight(float x, float y, float z, float r, float g, float b)
      : Light(Vec3(r, g, b)), position(Vec3(x, y, z)) {}

  PointLight(float x, float y, float z, const Vec3 &color)
      : Light(color), position(Vec3(x, y, z)) {}

  PointLight(const Vec3 &position, const Vec3 &color)
      : Light(color), position(position) {}

  PointLight(const Vec3 &position, float r, float g, float b)
      : Light(Vec3(r, g, b)), position(position) {}

  ~PointLight() override{};

  // returns UNNORMALIZED L
  const Vec3 pointToLight(const Vec3 &pointPosition) override {
    return this->position - pointPosition;
  }

  virtual float shadowRayTMax() const override {
    return POINT_LIGHT_SHADOW_RAY_T_MAX;
  }
};

struct DirectionalLight : public Light {
  Vec3 direction;

  DirectionalLight(float x, float y, float z, float r, float g, float b)
      : Light(Vec3(r, g, b)), direction(Vec3(x, y, z)) {
    assert(!(x == 0 && y == 0 && z == 0));
  }

  DirectionalLight(float x, float y, float z, const Vec3 &color)
      : DirectionalLight(color.x, color.y, color.z, x, y, z) {}

  DirectionalLight(const Vec3 &direction, const Vec3 &color)
      : DirectionalLight(color.x, color.y, color.z, direction.x, direction.y,
                         direction.z) {}

  DirectionalLight(const Vec3 &direction, float r, float g, float b)
      : DirectionalLight(r, g, b, direction.x, direction.y, direction.z) {}

  ~DirectionalLight() override{};

  // returns UNNORMALIZED L = NEGATIVE this->direction
  const Vec3 pointToLight(const Vec3 & /*pointPosition*/) override {
    return -this->direction;
  }

  virtual float shadowRayTMax() const override {
    return DIRECTIONAL_LIGHT_SHADOW_RAY_T_MAX;
  }
};