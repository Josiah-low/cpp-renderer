#pragma once
#include "../core/color.h"
#include "light.h"
#include "sphere.h"
#include <cassert>
#include <memory>
#include <vector>

// scene properties, including the objects, lights, and background color
struct Scene {
  std::vector<Sphere> spheres;
  std::vector<std::unique_ptr<Light>> lights;
  Vec3 ambientLight;
  Color backgroundColor;

  Scene(const Vec3 &ambientLight = Vec3(0.2f, 0.0f, 0.0f),
        const Color &backgroundColor = Color(2, 2, 20))
      : ambientLight(ambientLight), backgroundColor(backgroundColor) {
    assert(ambientLight.x >= 0);
    assert(ambientLight.y >= 0);
    assert(ambientLight.z >= 0);
  }
};