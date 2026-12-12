#include "../core/canvas.h"
#include "../core/color.h"
#include "../core/vec3.h"
#include "camera.h"
#include "light.h"
#include "sphere.h"
#include <cmath>
#include <memory>

// temporary scene settings

const Color BACKGROUND_COLOR(255, 255, 255);

Color traceRay(const Vec3 &v1, const Vec3 &v2, float tMin, float tMax);

Sphere s1 = Sphere(0.0f, 2.0f, 5.0f, 0.5f, 255, 150, 40, 1.0f);
Sphere s2 = Sphere(-1.0f, -1.0f, 3.0f, 1.0f, 40, 80, 40, 30.0f);
Sphere s3 = Sphere(2.0f, 2.0f, 8.0f, 2.0f, 40, 255, 255, 10.0f);
Sphere s4 = Sphere(2.0f, 2.0f, -1.0f, 2.0f, 100, 40, 255, 1000.0f);
Sphere s5 = Sphere(0.0f, -5001.0f, 2.0f, 5000.0f, 255, 255, 5, 100.0f);
Sphere s6 = Sphere(0.0f, 0.0f, 2.0f, 0.1f, 255, 255, 255, 100.0f);
Sphere spheres[6] = {s1, s2, s3, s4, s5, s6};

// single ambient light defined explicitly here
const Vec3 ambientLight(0.2f, 0.0f, 0.0f);
// PointLight q1 = PointLight(0.4f, 0.4f, 0.4f, 1.0f, 1.0f, 0.0f);
// PointLight q2 = PointLight(0.6f, 0.0f, 0.5f, -5.0f, 0.0f, 4.0f);
// DirectionalLight q3 = DirectionalLight(0.5, 0.3f, 0.0f, 0.0f, 0.0f, -1.0f);
// DirectionalLight q4 = DirectionalLight(0.5f, 0.2f, 0.0f, -1.0f, -1.0f, 1.0f);
PointLight q5 = PointLight(0.6f, 0.6f, 0.5f, 0.0f, 0.0f, 1.0f);
std::vector<std::unique_ptr<Light>> lights;

int main() {
  // lights.push_back(std::make_unique<PointLight>(q1));
  // lights.push_back(std::make_unique<PointLight>(q2));
  // lights.push_back(std::make_unique<DirectionalLight>(q3));
  // lights.push_back(std::make_unique<DirectionalLight>(q4));
  lights.push_back(std::make_unique<PointLight>(q5));

  Camera camera;
  Canvas canvas(1024, 1024);
  for (int y = canvas.minY; y <= canvas.maxY; y++) {
    for (int x = canvas.minX; x <= canvas.maxX; x++) {
      Vec3 pixelCoordsInWorldSpace = camera.canvasToViewport(canvas, x, y);
      Color pixelColor =
          traceRay(camera.position, pixelCoordsInWorldSpace, 1, INFINITY);
      canvas.putPixel(x, y, pixelColor);
    }
  }

  canvas.save("out.ppm");
}

/**
 * Solves a quadratic equation in the form of ax^2 + bx + c = 0.
 *
 * Returns pair<float, float> containing the roots. [INF, INF] if no real roots,
 * [root, root] if 1 real root, and [smaller root, larger root]  if 2 real
 * roots.
 */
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

std::pair<Sphere *, float> closestIntersection(const Vec3 &O, const Vec3 &D,
                                               float tMin, float tMax) {
  float tClosest = INFINITY;
  Sphere *sphereClosest = nullptr;

  float a = dot(D, D);

  // find closest sphere that this ray intersects with the corresponding t value
  for (Sphere &s : spheres) {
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

  return std::pair<Sphere *, float>(sphereClosest, tClosest);
}

Color traceRay(const Vec3 &O, const Vec3 &D, float tMin, float tMax) {
  std::pair<Sphere *, float> closestSphereAndT =
      closestIntersection(O, D, tMin, tMax);
  const Sphere *sphereClosest = closestSphereAndT.first;
  float tClosest = closestSphereAndT.second;

  // ray hits sphere, calculate color of point
  if (sphereClosest != nullptr) {
    // P unnormalized
    Vec3 pointPosition = O + tClosest * D;
    // N unnormalized
    Vec3 pointNormal = pointPosition - sphereClosest->centre;
    // V unnormalized
    Vec3 pointToViewer = O - pointPosition;
    // add ambient light color first
    Vec3 accumulatedLightColor = ambientLight;

    for (const auto &q : lights) {
      // accumulate the light colors by adding each light's intensity (light
      // color * N•L)
      accumulatedLightColor =
          accumulatedLightColor + q->computeLighting(pointPosition, pointNormal,
                                                     pointToViewer,
                                                     sphereClosest->shininess);
    }

    // multiply accumulated light color with the sphere's color
    return accumulatedLightColor * sphereClosest->color;
  }

  // ray doesn't hit any sphere
  return BACKGROUND_COLOR;
}