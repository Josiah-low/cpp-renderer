#include "../core/canvas.h"
#include "../core/color.h"
#include "../core/vec3.h"
#include "camera.h"
#include "sphere.h"
#include "light.h"
#include <cmath>
#include <cstddef>

const Color BACKGROUND_COLOR(255, 255, 255); 

Color traceRay(const Vec3 &v1, const Vec3 &v2, float tMin, float tMax);

Sphere s1 = Sphere(0.0f, 2.0f, 5.0f, 0.5f, 255, 255, 40);
Sphere s2 = Sphere(-1.0f, -1.0f, 3.0f, 1.0f, 40, 255, 40);
Sphere s3 = Sphere(2.0f, 2.0f, 8.0f, 2.0f, 40, 255, 255);
Sphere s4 = Sphere(2.0f, 2.0f, -1.0f, 2.0f, 100, 40, 255);
Sphere spheres[4] = {s1, s2, s3, s4};

Light q1 = Light(LightType::POINT, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f);
Light q2 = Light(LightType::POINT, -0.5, 0.0f, 4.0f, 1.0f, 0.0f, 1.0f);
Light lights[2] = {q1, q2};

int main() {
  Camera camera(1.0f, 1.0f, 1.0f);
  Canvas canvas(500, 500);
  for (int y = canvas.minY; y <= canvas.maxY; y++) {
    for (int x = canvas.minX; x <= canvas.maxX; x++) {
      Color pixelColor =
          traceRay(ORIGIN, camera.canvasToViewport(canvas, x, y), 1, INFINITY);
      canvas.putPixel(x, y, pixelColor);
    }
  }

  canvas.save("out.ppm");
}

/**
 * Solves a quadratic equation in the form of ax^2 + bx + c = 0.
 *
 * Returns pair<float, float> containing the roots. [INF, INF] if no real roots,
 * [root, root] if 1 real root, and [smaller root, larger root]  if 2 real roots.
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

Color traceRay(const Vec3 &O, const Vec3 &D, float tMin, float tMax) {
  float tClosest = INFINITY;
  Sphere *sphereClosest = NULL;

  for (Sphere &s : spheres) {

    float a = dot(D, D);
    float b = 2 * dot(O - s.centre, D);
    float c = dot(O - s.centre, O - s.centre) - (s.radius * s.radius);

    std::pair<float, float> roots = solveQuadratic(a, b, c);

    // take the smaller root to compare
    float root = roots.first;

    // only consider if root within range [tMin, tMax)
    if (root >= tMin && root < tMax) {
      if (root < tClosest) {
        tClosest = root;
        sphereClosest = &s;
      }
    }
  }

  // ray hits sphere
  if (sphereClosest != NULL) {
    // P
    Vec3 pointPosition = O + tClosest * D;
    // N 
    Vec3 pointNormal = pointPosition - sphereClosest->centre;

    Color surfaceColor = sphereClosest->color;
    Vec3 accumulatedLightColor(0.0f, 0.0f, 0.0f);

    for (Light &q : lights) {
      // L
      Vec3 pointToLight = q.position - pointPosition;
      // N•L
      float scaleFactor = std::clamp(dot(pointNormal.normalized(), pointToLight.normalized()), 0.0f, 1.0f); 
      // color = color * light color * N•L
      accumulatedLightColor = accumulatedLightColor + q.color * scaleFactor;
    }

    return accumulatedLightColor * surfaceColor;
  }

  // ray doesn't hit any sphere
  return BACKGROUND_COLOR;
}