#include "../core/canvas.h"
#include "../core/color.h"
#include "../core/vec3.h"
#include "camera.h"
#include "sphere.h"
#include <cmath>
#include <cstddef>

Color traceRay(const Vec3 &v1, const Vec3 &v2, float tMin, float tMax);

Sphere s1 = Sphere(0.0f, 2.0f, 5.0f, 0.5f, 255, 0, 0);
Sphere s2 = Sphere(-1.0f, -1.0f, 3.0f, 1.0f, 0, 255, 0);
Sphere s3 = Sphere(2.0f, 2.0f, 8.0f, 2.0f, 0, 255, 255);
Sphere s4 = Sphere(2.0f, 2.0f, -1.0f, 2.0f, 100, 0, 255);
Sphere spheres[4] = {s1, s2, s3, s4};

int main() {
  Camera camera(1.0f, 1.0f, 1.0f);
  Canvas canvas(20, 20);
  for (int y = canvas.minY; y <= canvas.maxY; y++) {
    for (int x = canvas.minX; x <= canvas.maxX; x++) {
      Color pixelColor = traceRay(ORIGIN, camera.canvasToViewport(canvas, x, y), 0, INFINITY);
      canvas.putPixel(x, y, pixelColor);
    }
  }

  canvas.save("out.ppm");
}

/**
 * Solves a quadratic equation in the form of ax^2 + bx + c = 0.
 *
 * Returns vector<float> containing the roots. Empty if no real roots,
 * size of 1 if 1 real root, and size of 2 with the smaller root in front if 2
 * real roots.
 */
const std::vector<float> solveQuadratic(float a, float b, float c) {
  assert(a != 0);

  std::vector<float> roots;

  float discriminant = (b * b) - (4 * (a * c));

  if (discriminant < 0) {
    return roots;
  }

  float root1 = (-b + sqrtf(discriminant)) / (2 * a);
  float root2 = (-b - sqrtf(discriminant)) / (2 * a);

  if (discriminant == 0) {
    roots.push_back(root1);
    return roots;
  }

  // discriminant > 0, push both roots (smaller in front, larger behind)
  roots.push_back(std::min(root1, root2));
  roots.push_back(std::max(root1, root2));
  return roots;
}

Color traceRay(const Vec3 &v1, const Vec3 &v2, float tMin, float tMax) {
  float tClosest = INFINITY;
  Sphere *sphereClosest = NULL;

  for (Sphere &s : spheres) {

    float a = dot(v2, v2);
    float b = 2 * dot(v1 - s.centre, v2);
    float c = dot(v1 - s.centre, v1 - s.centre) - (s.radius * s.radius);

    std::vector<float> roots = solveQuadratic(a, b, c);

    if (roots.empty()) {
      // no real roots, skip this sphere
      continue;
    } else {
      // take the smaller root to compare
      float root = roots.at(0);

      if (root >= tMin && root < tMax) {
        if (root < tClosest) {
          tClosest = root;
          sphereClosest = &s;
        }
      }
    }
  }

  if (sphereClosest != NULL) {
    return sphereClosest->color;
  }

  return Color(255, 255, 255);
}