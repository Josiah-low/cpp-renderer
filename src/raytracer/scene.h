#pragma once

#include "../core/color.h"
#include "core/vec3.h"
#include "light.h"
#include "sphere.h"

#include <cassert>
#include <memory>
#include <vector>

constexpr Vec3 DEFAULT_AMBIENT_LIGHT = Vec3(0.2f, 0.0f, 0.0f);

const Color DEFAULT_BACKGROUND_COLOR = Color(2, 2, 20);

// scene properties, including the objects, lights, and background color
struct Scene {
  std::vector<Sphere> spheres;
  std::vector<std::unique_ptr<Light>> lights;
  Vec3 ambientLight;
  Color backgroundColor;

  Scene(const Vec3 &ambientLight = DEFAULT_AMBIENT_LIGHT,
        const Color &backgroundColor = DEFAULT_BACKGROUND_COLOR)
      : ambientLight(ambientLight), backgroundColor(backgroundColor) {
    assert(ambientLight.x >= 0);
    assert(ambientLight.y >= 0);
    assert(ambientLight.z >= 0);
  }
};

// // build demo scene with 6 spheres, 2 directional lights, 1 point light, and
// // default ambient light and background color
// inline Scene buildDemoScene() {
//   Scene scene;

//   // add spheres
//   scene.spheres.emplace_back(0.0f, 2.0f, 5.0f, 0.5f, 255, 150, 40, 255, 150,
//   40,
//                              255, 150, 40, 1000.0f, 0.1f);
//   scene.spheres.emplace_back(-1.0f, -1.0f, 3.0f, 1.0f, 200, 200, 200, 200,
//   200,
//                              200, 200, 200, 200, MATTE, 0.5f);
//   scene.spheres.emplace_back(2.0f, 2.0f, 8.0f, 2.0f, 40, 255, 255, 40, 255,
//   255,
//                              40, 255, 255, 50.0f, 0.5f);
//   scene.spheres.emplace_back(2.0f, 2.0f, -1.0f, 2.0f, 255, 0, 255, 255, 0,
//   255,
//                              255, 0, 255, 1000.0f, 0.0f);
//   scene.spheres.emplace_back(0.0f, -51.0f, 2.0f, 50.0f, 255, 255, 5, 255,
//   255,
//                              5, 255, 255, 5, 100.0f, 0.0f);
//   scene.spheres.emplace_back(0.0f, 0.0f, 2.0f, 0.1f, 200, 200, 200, 200, 200,
//                              200, 200, 200, 200, 200.0f, 0.05f);

//   // add lights
//   scene.lights.push_back(
//       std::make_unique<DirectionalLight>(0.0f, 0.0f, -1.0f, 0.5, 0.3f,
//       0.0f));
//   scene.lights.push_back(
//       std::make_unique<DirectionalLight>(1.0f, -1.0f,
//       0.0f, 1.0f, 1.0f, 1.0f));
//   scene.lights.push_back(
//       std::make_unique<PointLight>(0.0f, 0.0f, 1.0f, 0.6f, 0.6f, 0.5f));

//   return scene;
// }

// // (Original one, for single-color member spheres.) build demo scene with 6
// spheres, 2 directional lights, 1 point light, and
// // default ambient light and background color
// inline Scene buildDemoScene() {
//   Scene scene;

//   // add spheres
//   scene.spheres.emplace_back(0.0f, 2.0f, 5.0f, 0.5f, 255, 150, 40, 255, 150,
//   40,
//                              255, 150, 40, 1000.0f, 0.1f);
//   scene.spheres.emplace_back(-1.0f, -1.0f, 3.0f, 1.0f, 200, 200, 200, 200,
//   200,
//                              200, 200, 200, 200, MATTE, 0.5f);
//   scene.spheres.emplace_back(2.0f, 2.0f, 8.0f, 2.0f, 40, 255, 255, 40, 255,
//   255,
//                              40, 255, 255, 50.0f, 0.5f);
//   scene.spheres.emplace_back(2.0f, 2.0f, -1.0f, 2.0f, 255, 0, 255, 255, 0,
//   255,
//                              255, 0, 255, 1000.0f, 0.0f);
//   scene.spheres.emplace_back(0.0f, -51.0f, 2.0f, 50.0f, 255, 255, 5, 255,
//   255,
//                              5, 255, 255, 5, 100.0f, 0.0f);
//   scene.spheres.emplace_back(0.0f, 0.0f, 2.0f, 0.1f, 200, 200, 200, 200, 200,
//                              200, 200, 200, 200, 200.0f, 0.05f);

//   // add lights
//   scene.lights.push_back(
//       std::make_unique<DirectionalLight>(0.0f, 0.0f, -1.0f, 0.5, 0.3f,
//       0.0f));
//   scene.lights.push_back(
//       std::make_unique<DirectionalLight>(1.0f, -1.0f,
//       0.0f, 1.0f, 1.0f, 1.0f));
//   scene.lights.push_back(
//       std::make_unique<PointLight>(0.0f, 0.0f, 1.0f, 0.6f, 0.6f, 0.5f));

//   return scene;
// }

// build demo scene with 6 spheres, 2 directional lights, 1 point light, and
// default ambient light and background color
inline Scene buildDemoScene() {
  Scene scene;

  // add spheres
  // small orange
  scene.spheres.emplace_back(0.0f, 2.0f, 5.0f, 0.5f, 120, 70, 20, 255, 150, 40,
                             255, 240, 220, 1000.0f, 0.1f);
  // matte grey
  scene.spheres.emplace_back(-1.0f, -1.0f, 3.0f, 1.0f, 60, 60, 80, 200, 200,
                             200, 0, 0, 0, MATTE, 0.5f);
  // big cyan
  scene.spheres.emplace_back(2.0f, 2.0f, 8.0f, 2.0f, 10, 70, 70, 40, 255, 255,
                             200, 255, 255, 50.0f, 0.5f);
  // magenta
  scene.spheres.emplace_back(2.0f, 2.0f, -1.0f, 2.0f, 90, 0, 90, 255, 0, 255,
                             255, 200, 255, 1000.0f, 0.0f);
  // yellow ground
  scene.spheres.emplace_back(0.0f, -51.0f, 2.0f, 50.0f, 80, 80, 5, 255, 255, 5,
                             150, 150, 150, 100.0f, 0.0f);
  // tiny grey sphere
  scene.spheres.emplace_back(0.0f, 0.0f, 2.0f, 0.1f, 60, 60, 60, 200, 200, 200,
                             255, 255, 255, 200.0f, 0.05f);

  // add lights
  scene.lights.push_back(
      std::make_unique<DirectionalLight>(0.0f, 0.0f, -1.0f, 0.5, 0.3f, 0.0f));
  scene.lights.push_back(
      std::make_unique<DirectionalLight>(1.0f, -1.0f, 0.0f, 1.0f, 1.0f, 1.0f));
  scene.lights.push_back(
      std::make_unique<PointLight>(0.0f, 0.0f, 1.0f, 0.6f, 0.6f, 0.5f));

  return scene;
}

inline Scene buildDemoSceneSingleSphere() {
  Scene scene;

  // add sphere
  scene.spheres.emplace_back(0.0f, 0.0f, 5.0f, 1.0f, 120, 70, 20, 255, 50, 50,
                             50, 50, 255, 75.0f, 0.2f);

  // add light
  scene.lights.push_back(
      std::make_unique<PointLight>(0.0f, 0.0f, 1.0f, 2.0f, 2.0f, 2.0f));

  return scene;
}

inline Scene buildAttenuationDemoScene() {
  Scene scene;

  // 4 identical spheres in a row
  const float xs[4] = {-2.25f, -0.75f, 0.75f, 2.25f};
  for (float x : xs) {
    scene.spheres.emplace_back(x, 0.0f, 6.0f, 0.5f, 220, 220, 220, 220, 220,
                               220, 220, 220, 220, MATTE, 0.0f);
  }

  // 1 point light, close to the leftmost sphere, in front of row
  scene.lights.push_back(
      std::make_unique<PointLight>(-3.0f, 0.0f, 1.75f, 0.9f, 0.9f, 0.9f));

  return scene;
}