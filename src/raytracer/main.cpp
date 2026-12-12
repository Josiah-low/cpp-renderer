#include "../core/canvas.h"
#include "../core/color.h"
#include "../core/vec3.h"
#include "camera.h"
#include "light.h"
#include "raytracer.h"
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