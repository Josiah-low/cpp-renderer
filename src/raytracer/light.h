#pragma once

#include "../core/vec3.h"
#include <algorithm>
#include <cassert>
#include <cmath>

// contains information pertaining to the relationship between a point and this
// light, namely direction (L): normalized vector from point to light L,
// distance: distance between point and light (in world units), and
// attenuationFactor: light intensity falloff based on distance from point
struct PointToLightInfo {
  Vec3 direction; // normalized
  float distance;
  float attenuationFactor; // >= 0.0f and <= 1.0f
};

// contains lighting information that computeLighting() returns.
// diffuseLighting: diffuse lighting contribution from this light to the given
// point. specularLighting: specular lighting contribution from this light to
// the given point.
struct diffuseAndSpecularLight {
  Vec3 diffuseLight;
  Vec3 specularLight;
};

// only for Point and Directional lights, ambient light is specified as a Vec3
// explicitly in the scene
struct Light {
  // use 3 floats to represent r, g, b channels for light color instead of
  // the Color Struct, so that can do light multiplication with a Color without
  // clamping
  Vec3 color;

  explicit Light(const Vec3 &color) : color(color) {
    assert(color.x >= 0);
    assert(color.y >= 0);
    assert(color.z >= 0);
  }

  virtual ~Light() {}

  virtual PointToLightInfo sampleFrom(const Vec3 &pointPosition) const = 0;

  // computes this light's diffuse + specular contribution to a point
  diffuseAndSpecularLight computeLighting(const Vec3 &N, const Vec3 &L, float N_dot_L,
                       float attenuationFactor, const Vec3 &V, float n) const {
    /* Diffuse calculation */

    // make sure N•L > 0 (means light is hitting front face). the N•L condition
    // check in traceRay() should already enforce this
    assert(N_dot_L > 0.0f);

    // attenuation factor * light color * N•L
    Vec3 diffuseLight = attenuationFactor * this->color * N_dot_L;

    /* Specular calculation */

    Vec3 specularLight(0.0f, 0.0f, 0.0f);

    if (n > 0.0f) {
      // only add specular lighting if sphere is not matte

      // reflected ray R = 2(N•L)N - L
      // R is automatically normalized because N and L are unit vectors
      Vec3 R = 2 * N_dot_L * N - L;

      // R•V, clamped to >= 0
      float R_dot_V = std::max(dot(R, V), 0.0f);
      // (clamped R•V)^n
      float R_dot_V_pow_n = std::pow(R_dot_V, n);

      // attenuation factor * light color * (clamped R•V)^n
      specularLight = attenuationFactor * this->color * R_dot_V_pow_n;
    }

    return {diffuseLight, specularLight};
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

  // for PointLight, direction (L): normalized vector from point to light,
  // distance: distance from point to light (in world units),
  // attenuationFactor: light intensity falloff based on distance
  PointToLightInfo sampleFrom(const Vec3 &pointPosition) const override {
    Vec3 pointToLight = this->position - pointPosition;
    float distance = pointToLight.length();
    Vec3 direction = pointToLight / distance;
    float attenuationFactor =
        1.0f / (1.0 + 0.09 * distance + 0.032 * std::pow(distance, 2.0f));
    assert(attenuationFactor >= 0.0f && attenuationFactor <= 1.0f);
    return PointToLightInfo{direction, distance, attenuationFactor};
  }
};

struct DirectionalLight : public Light {
  Vec3 direction;

  // the specified direction vector is normalized by this constructor
  DirectionalLight(float x, float y, float z, float r, float g, float b)
      : Light(Vec3(r, g, b)), direction(Vec3(x, y, z).normalized()) {}

  DirectionalLight(float x, float y, float z, const Vec3 &color)
      : DirectionalLight(x, y, z, color.x, color.y, color.z) {}

  DirectionalLight(const Vec3 &direction, const Vec3 &color)
      : DirectionalLight(direction.x, direction.y, direction.z, color.x,
                         color.y, color.z) {}

  DirectionalLight(const Vec3 &direction, float r, float g, float b)
      : DirectionalLight(direction.x, direction.y, direction.z, r, g, b) {}

  ~DirectionalLight() override{};

  // for DirectionalLight, for every point, direction (L): NEGATIVE of
  // this->direction, and distance: INFINITY (in world units),
  // attenuationFactor: always 1.0f (light intensity has no distance falloff)
  PointToLightInfo sampleFrom(const Vec3 & /*pointPosition*/) const override {
    return PointToLightInfo{-this->direction, INFINITY, 1.0f};
  }
};