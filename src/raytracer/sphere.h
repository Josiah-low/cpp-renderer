#pragma once

#include "../core/color.h"
#include "../core/vec3.h"

#include <cassert>

inline constexpr float MATTE = -1.0f;

struct Sphere {

  Vec3 centre;
  float radius;
  Color ambientColor;
  Color diffuseColor;
  Color specularColor;

  // MATTE if non-specular
  float shininess = MATTE;

  // value between 0 and 1 for recursive reflections
  float reflectivity;

  Sphere(const Vec3 &centre, float radius, const Color &ambientColor,
         const Color &diffuseColor, const Color &specularColor, float shininess,
         float reflectivity)
      : centre(centre), radius(radius), ambientColor(ambientColor),
        diffuseColor(diffuseColor), specularColor(specularColor),
        shininess((shininess)), reflectivity(reflectivity) {
    assert(radius > 0.0f);
    assert(shininess > 0.0f || shininess == MATTE);
    assert(reflectivity >= 0.0f && reflectivity <= 1.0f);
  }

  Sphere(float x, float y, float z, float radius, const Color &ambientColor,
         const Color &diffuseColor, const Color &specularColor, float shininess,
         float reflectivity)
      : Sphere(Vec3(x, y, z), radius, ambientColor, diffuseColor, specularColor,
               shininess, reflectivity) {}

  Sphere(float x, float y, float z, float radius, int ambientR, int ambientG,
         int ambientB, int diffuseR, int diffuseG, int diffuseB, int specularR,
         int specularG, int specularB, float shininess, float reflectivity)
      : Sphere(Vec3(x, y, z), radius, Color(ambientR, ambientG, ambientB),
               Color(diffuseR, diffuseG, diffuseB),
               Color(specularR, specularG, specularB), shininess,
               reflectivity) {}

  Sphere(const Vec3 &centre, float radius, int ambientR, int ambientG,
         int ambientB, int diffuseR, int diffuseG, int diffuseB, int specularR,
         int specularG, int specularB, float shininess, float reflectivity)
      : Sphere(centre, radius, Color(ambientR, ambientG, ambientB),
               Color(diffuseR, diffuseG, diffuseB),
               Color(specularR, specularG, specularB), shininess,
               reflectivity) {}
};