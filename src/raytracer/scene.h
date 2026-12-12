#pragma once

#include "../core/color.h"
#include "core/vec3.h"
#include "light.h"
#include "sphere.h"

#include <cassert>
#include <memory>
#include <vector>

inline constexpr Vec3 DEFAULT_AMBIENT_LIGHT = Vec3(0.2f, 0.0f, 0.0f);

inline const Color DEFAULT_BACKGROUND_COLOR = Color(2, 2, 20);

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