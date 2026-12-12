#pragma once
#include "../core/color.h"
#include "light.h"
#include "sphere.h"
#include <memory>
#include <vector>

struct Scene {
  std::vector<Sphere> spheres;
  std::vector<std::unique_ptr<Light>> lights;
  Vec3 ambientLight = Vec3(0.2f, 0.0f, 0.0f);
  Color backgroundColor = Color(2, 2, 20);
};