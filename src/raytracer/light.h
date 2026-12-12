#pragma once
#include "../core/vec3.h"
#include <algorithm>
#include <cassert>
#include <cmath>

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

  virtual ~Light(){};

  virtual Vec3 const computeLighting(const Vec3 &pointPosition,
                                     const Vec3 &pointNormal,
                                     const Vec3 &pointToViewer,
                                     float shininess) = 0;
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

  ~PointLight() override{};

  Vec3 const computeLighting(const Vec3 &pointPosition, const Vec3 &pointNormal,
                       const Vec3 &pointToViewer, float shininess) override {

    // N = normal at point
    Vec3 N = pointNormal.normalized();

    // L = point to light, normalized
    Vec3 pointToLight = this->position - pointPosition;
    Vec3 L = pointToLight.normalized();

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

struct DirectionalLight : public Light {
  Vec3 direction;

  DirectionalLight(float r, float g, float b, float x, float y, float z)
      : Light(Vec3(r, g, b)), direction(Vec3(x, y, z)) {
        assert(!(x == 0 && y == 0 && z == 0));
      }

  DirectionalLight(const Vec3 &color, float x, float y, float z)
      : DirectionalLight(color.x, color.y, color.z, x, y, z) {}

  DirectionalLight(const Vec3 &color, const Vec3 &direction)
      : DirectionalLight(color.x, color.y, color.z, direction.x, direction.y, direction.z) {}

  DirectionalLight(float r, float g, float b, const Vec3 &direction)
      : DirectionalLight(r, g, b, direction.x, direction.y, direction.z) {}

  ~DirectionalLight() override{};

  Vec3 const computeLighting(const Vec3 &pointPosition, const Vec3 &pointNormal,
                       const Vec3 &pointToViewer, float shininess) override {

    // N = normal at point
    Vec3 N = pointNormal.normalized();

    // L = point to light = NEGATIVE of this->direction, normalized
    Vec3 pointToLight = -this->direction;
    Vec3 L = pointToLight.normalized();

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