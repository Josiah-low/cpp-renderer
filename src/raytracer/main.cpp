#include "../core/canvas.h"
#include "../core/color.h"
#include "../core/vec3.h"
#include "camera.h"
#include "light.h"
#include "scene.h"
#include "sphere.h"
#include <cmath>
#include <memory>
#include <vector>

inline constexpr int RECURSION_MAX_DEPTH = 3;

// in world units (valid as the ray direction used with this is unit length)
inline constexpr float SHADOW_RAY_T_MIN = 0.001f;

// in world units (valid as the ray direction used with this is unit length)
inline constexpr float REFLECTED_RAY_T_MIN = 0.001f;

/**
 * Solves a quadratic equation in the form of ax^2 + bx + c = 0.
 *
 * Returns pair<float, float> containing the roots. [INF, INF] if no real roots,
 * [root, root] if 1 real root, and [smaller root, larger root]  if 2 real
 * roots.
 */
std::pair<float, float> solveQuadratic(float a, float b, float c);

Color traceRay(const Scene &, const Vec3 &, const Vec3 &, float, float, int);

// returns pointer to closest intersecting sphere and the corresponding t value,
// given a ray and its t range. tMin and tMax are distances in world units ONLY
// if D is a unit vector
std::pair<const Sphere *, float>
closestIntersection(const Scene &, const Vec3 &, const Vec3 &, float, float);

Color traceRay(const Scene &, const Vec3 &, const Vec3 &, float, float, int);

// build demo scene with 6 spheres, 2 directional lights, 1 point light, and
// default ambient light and background color
Scene buildDemoScene();

int main() {
  Scene scene = buildDemoScene();
  Camera camera;
  Canvas canvas(1024, 1024);

  for (int y = canvas.minY; y <= canvas.maxY; y++) {
    for (int x = canvas.minX; x <= canvas.maxX; x++) {
      Vec3 pixelCoordsInWorldSpace = camera.canvasToViewport(canvas, x, y);
      Color pixelColor =
          traceRay(scene, camera.position, pixelCoordsInWorldSpace, 1.0f,
                   INFINITY, RECURSION_MAX_DEPTH);
      canvas.putPixel(x, y, pixelColor);
    }
  }

  canvas.save("out.ppm");
}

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

Color traceRay(const Scene &scene, const Vec3 &O, const Vec3 &D, float tMin,
               float tMax, int recursionDepth) {
  std::pair<const Sphere *, float> closestSphereAndT =
      closestIntersection(scene, O, D, tMin, tMax);
  const Sphere *sphereClosest = closestSphereAndT.first;
  float tClosest = closestSphereAndT.second;

  // ray hits sphere, calculate color of point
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
    Vec3 accumulatedLightColor = scene.ambientLight;

    // accumulate the light colors by adding each light's intensity (light
    // color * N•L)
    for (const auto &q : scene.lights) {
      PointToLightInfo pointToLightInfo = q->sampleFrom(pointPosition);
      // L (normalized)
      const Vec3 &L = pointToLightInfo.direction;
      // |distance from point to light|
      float dist = pointToLightInfo.distance;

      // test for shadows
      std::pair<const Sphere *, float> shadowRayIntersection =
          closestIntersection(scene, pointPosition, L, SHADOW_RAY_T_MIN, dist);

      // only if no object blocking shadow ray, this light contributes to the
      // point's color
      if (shadowRayIntersection.first == nullptr) {
        accumulatedLightColor =
            accumulatedLightColor +
            q->computeLighting(N, L, V, sphereClosest->shininess);
      }
    }

    // local color = Iphong = multiply accumulated light color with the sphere's
    // color
    Color localColor = accumulatedLightColor * sphereClosest->color;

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

Scene buildDemoScene() {
  Scene scene;

  // add spheres
  scene.spheres.emplace_back(0.0f, 2.0f, 5.0f, 0.5f, 255, 150, 40, 1000.0f,
                             0.1f);
  scene.spheres.emplace_back(-1.0f, -1.0f, 3.0f, 1.0f, 200, 200, 200, MATTE,
                             0.5f);
  scene.spheres.emplace_back(2.0f, 2.0f, 8.0f, 2.0f, 40, 255, 255, 50.0f, 0.5f);
  scene.spheres.emplace_back(2.0f, 2.0f, -1.0f, 2.0f, 255, 0, 255, 1000.0f,
                             0.0f);
  scene.spheres.emplace_back(0.0f, -51.0f, 2.0f, 50.0f, 255, 255, 5, 100.0f,
                             0.0f);
  scene.spheres.emplace_back(0.0f, 0.0f, 2.0f, 0.1f, 200, 200, 200, 200.0f,
                             0.05f);

  // add lights
  scene.lights.push_back(
      std::make_unique<DirectionalLight>(0.0f, 0.0f, -1.0f, 0.5, 0.3f, 0.0f));
  scene.lights.push_back(
      std::make_unique<DirectionalLight>(1.0f, -1.0f, 0.0f, 1.0f, 1.0f, 1.0f));
  scene.lights.push_back(
      std::make_unique<PointLight>(0.0f, 0.0f, 1.0f, 0.6f, 0.6f, 0.5f));

  return scene;
}