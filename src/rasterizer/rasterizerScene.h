#pragma once

#include "rasterizer/instance.h"
#include "rasterizer/mesh.h"

#include <vector>

struct RasterizerScene {
  std::vector<Mesh> meshes;
  std::vector<Instance> instances;

  RasterizerScene(const std::vector<Mesh> &meshes,
                  const std::vector<Instance> instances)
      : meshes(meshes), instances(instances) {}
};