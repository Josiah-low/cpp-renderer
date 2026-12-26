#pragma once

#include "core/mat4.h"
#include "core/vec3.h"
#include "rasterizer/instance.h"
#include "rasterizer/mesh.h"

#include <memory>
#include <vector>

struct RasterizerScene {
  std::vector<Instance> instances;

  RasterizerScene(const std::vector<Instance> &instances)
      : instances(instances) {}
};

inline RasterizerScene buildDemoRasterizerScene() {
  std::vector<std::shared_ptr<const Mesh>> meshes;
  std::vector<Instance> instances;

  Vec3 red(0.86f, 0.20f, 0.20f);
  Vec3 green(0.20f, 0.71f, 0.31f);
  Vec3 blue(0.24f, 0.35f, 0.86f);
  Vec3 black(0.0f, 0.0f, 0.0f);

  std::shared_ptr<const Mesh> cube =
      std::make_shared<const Mesh>(Mesh{{{-1, -1, -1},
                                         {1, -1, -1},
                                         {1, -1, 1},
                                         {-1, -1, 1},
                                         {-1, 1, -1},
                                         {1, 1, -1},
                                         {1, 1, 1},
                                         {-1, 1, 1}},
                                        {{0, 1, 2, blue},
                                         {2, 3, 0, blue},
                                         {0, 1, 5, green},
                                         {5, 4, 0, green},
                                         {1, 2, 6, red},
                                         {6, 5, 1, red},
                                         {2, 3, 7, green},
                                         {7, 6, 2, green},
                                         {3, 0, 4, red},
                                         {4, 7, 3, red},
                                         {4, 5, 6, blue},
                                         {6, 7, 4, blue}}});

  Instance cube1(cube, getScalingMat4(2.0f, 1.0f, 1.0f),
                 getRotationMat4(0, 1, 0, 45), getTranslationMat4(2, 1.5, 10));
  Instance cube2(cube, getScalingMat4(1.0f, 3.0f, 0.75f),
                 getRotationMat4(0, 1, 0, 10), getTranslationMat4(-2, 0, 7));

  instances.push_back(cube1);
  instances.push_back(cube2);

  return RasterizerScene(instances);
}