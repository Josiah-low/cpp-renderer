#include "raytracer.h"
#include "core/color.h"
#include "core/vec3.h"
#include "raytracer/light.h"
#include "raytracer/scene.h"
#include "raytracer/sphere.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <utility>

// in world units (valid as the direction vector (shadow ray vector) used with
// this is unit length)
constexpr float SHADOW_RAY_T_MIN = 0.001f;

// in world units (valid as the direction vector (reflected ray vector) used
// with this is unit length)
constexpr float REFLECTED_RAY_T_MIN = 0.001f;

std::pair<float, float> solveQuadratic(float a, float b, float c) {
  assert(a != 0);

  float discriminant = (b * b) - (4 * (a * c));

  if (discriminant < 0) {
    return std::pair<float, float>(INFINITY, INFINITY);
  }

  float root1 = (-b + sqrtf(discriminant)) / (2 * a);
  float root2 = (-b - sqrtf(discriminant)) / (2 * a);

  if (discriminant == 0) {
    return std::pair<float, float>(root1, root1);
  }

  // discriminant > 0
  return std::pair<float, float>(std::min(root1, root2),
                                 std::max(root1, root2));
}

std::pair<const Sphere *, float> closestIntersection(const Scene &scene,
                                                     const Vec3 &O,
                                                     const Vec3 &D, float tMin,
                                                     float tMax) {
  float tClosest = INFINITY;
  const Sphere *sphereClosest = nullptr;

  float a = dot(D, D);

  // find closest sphere that this ray intersects with the corresponding t value
  for (const auto &s : scene.spheres) {
    // float a = dot(D, D);
    float b = 2 * dot(O - s.centre, D);
    float c = dot(O - s.centre, O - s.centre) - (s.radius * s.radius);

    std::pair<float, float> roots = solveQuadratic(a, b, c);

    // only consider roots within range [tMin, tMax). Use the smaller valid root
    // to compare
    if (roots.first >= tMin && roots.first < tMax) {
      if (roots.first < tClosest) {
        tClosest = roots.first;
        sphereClosest = &s;
      }
    } else if (roots.second >= tMin && roots.second < tMax) {
      if (roots.second < tClosest) {
        tClosest = roots.second;
        sphereClosest = &s;
      }
    }
  }

  return std::pair<const Sphere *, float>(sphereClosest, tClosest);
}

bool hasIntersection(const Scene &scene, const Vec3 &O, const Vec3 &D,
                     float tMin, float tMax) {
  float tClosest = INFINITY;

  float a = dot(D, D);

  // find closest sphere that this ray intersects with the corresponding t value
  for (const auto &s : scene.spheres) {
    float b = 2 * dot(O - s.centre, D);
    float c = dot(O - s.centre, O - s.centre) - (s.radius * s.radius);

    std::pair<float, float> roots = solveQuadratic(a, b, c);

    // only consider roots within range [tMin, tMax). Use the smaller valid root
    // to compare
    if (roots.first >= tMin && roots.first < tMax) {
      if (roots.first < tClosest) {
        return true;
      }
    } else if (roots.second >= tMin && roots.second < tMax) {
      if (roots.second < tClosest) {
        return true;
      }
    }
  }

  return false;
}

Color traceRay(const Scene &scene, const Vec3 &O, const Vec3 &D, float tMin,
               float tMax, int recursionDepth) {

  std::pair<const Sphere *, float> closestSphereAndT =
      closestIntersection(scene, O, D, tMin, tMax);

  const Sphere *sphereClosest = closestSphereAndT.first;
  float tClosest = closestSphereAndT.second;

  // ray hits a sphere, calculate color of that point
  if (sphereClosest != nullptr) {
    // P (unnormalized, as it is a position vector)
    Vec3 pointPosition = O + tClosest * D;

    // N unnormalized
    Vec3 pointNormal = pointPosition - sphereClosest->centre;
    // N (normalized)
    Vec3 N = pointNormal.normalized();

    // V unnormalized
    Vec3 pointToViewer = O - pointPosition;
    // V (normalized)
    Vec3 V = pointToViewer.normalized();

    // add ambient light color first
    Vec3 accumulatedDiffuseLight = Vec3(0.0f, 0.0f, 0.0f);
    Vec3 accumulatedSpecularLight = Vec3(0.0f, 0.0f, 0.0f);

    // accumulate the light colors by adding each light's intensity (light
    // color * N•L)
    for (const auto &q : scene.lights) {
      PointToLightInfo pointToLightInfo = q->sampleFrom(pointPosition);
      // L (normalized)
      const Vec3 &L = pointToLightInfo.direction;
      // |distance from point to light|
      float dist = pointToLightInfo.distance;
      // attenuation factor (light intensity falloff based on distance)
      float attenuationFactor = pointToLightInfo.attenuationFactor;

      // skip this light if it's hitting the backface (i.e. when N•L <= 0)
      float N_dot_L = dot(N, L);
      if (N_dot_L <= 0.0f) {
        continue;
      }

      // test for shadows
      bool shadowRayIntersectsSurface =
          hasIntersection(scene, pointPosition, L, SHADOW_RAY_T_MIN, dist);

      // only if no object blocking shadow ray, this light contributes to the
      // point's color. Otherwise, skip this light.
      if (!shadowRayIntersectsSurface) {
        diffuseAndSpecularLight diffuseAndSpecular = q->computeLighting(
            N, L, N_dot_L, attenuationFactor, V, sphereClosest->shininess);
        accumulatedDiffuseLight =
            accumulatedDiffuseLight + diffuseAndSpecular.diffuseLight;
        accumulatedSpecularLight =
            accumulatedSpecularLight + diffuseAndSpecular.specularLight;
      }
    }

    // local color = Iphong = IaKa + Kd * accumulatedDiffuseLight + Ks *
    // accumulatedSpecularLight
    Color localColor = scene.ambientLight * sphereClosest->ambientColor +
                       accumulatedDiffuseLight * sphereClosest->diffuseColor +
                       accumulatedSpecularLight * sphereClosest->specularColor;

    float r = sphereClosest->reflectivity;

    // stop recursing if reach max recursion depth or current point is
    // non-reflective
    if (recursionDepth <= 0 || r <= 0.0f) {
      return localColor;
    }

    // Recursively compute color of reflected ray
    Vec3 reflectedVector = reflect(V, N);
    Color reflectedColor =
        traceRay(scene, pointPosition, reflectedVector, REFLECTED_RAY_T_MIN,
                 INFINITY, recursionDepth - 1);
    // return Iphong + reflectivity * (next ray color)
    return localColor * (1 - r) + (reflectedColor * r);
  }

  // ray doesn't hit any sphere
  return scene.backgroundColor;
}