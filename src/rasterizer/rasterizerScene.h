#pragma once

#include "rasterizer/mesh.h"

#include <vector>

// small struct for mesh instances
struct Instance {
    Mesh mesh;
};

struct RasterizerScene {
  std::vector<Mesh> meshes;

};