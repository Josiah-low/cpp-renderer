#pragma once

#include "../core/color.h"
#include "../core/vec3.h"

#include <cassert>

inline constexpr float MATTE = -1.0f;

struct Sphere {

  Vec3 centre;
  float radius;
  Color color;

  // MATTE if non-specular
  float shininess = MATTE;

  // value between 0 and 1 for recursive reflections
  float reflectivity;

  Sphere(const Vec3 &centre, float radius, const Color &color, float shininess,
         float reflectivity)
      : centre(centre), radius(radius), color(color), shininess((shininess)),
        reflectivity(reflectivity) {
    assert(radius > 0.0f);
    assert(shininess > 0.0f || shininess == MATTE);
    assert(reflectivity >= 0.0f && reflectivity <= 1.0f);
  }

  Sphere(float x, float y, float z, float radius, const Color &color,
         float shininess, float reflectivity)
      : Sphere(Vec3(x, y, z), radius, color, shininess, reflectivity) {}

  Sphere(float x, float y, float z, float radius, int r, int g, int b,
         float shininess, float reflectivity)
      : Sphere(Vec3(x, y, z), radius, Color(r, g, b), shininess, reflectivity) {
  }

  Sphere(const Vec3 &centre, float radius, int r, int g, int b, float shininess,
         float reflectivity)
      : Sphere(centre, radius, Color(r, g, b), shininess, reflectivity) {}
};