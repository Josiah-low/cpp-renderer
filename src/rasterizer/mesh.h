#pragma once

#include "core/vec3.h"
#include <vector>

// small struct for representing tris with 3 vertex INDICES v0, v1, v2, and a
// Vec3 color
struct IndexedTri {
  int v0;
  int v1;
  int v2;
  Vec3 color;
};

struct Mesh {
  std::vector<Vec3> vertices;
  std::vector<IndexedTri> tris;

  Mesh(const std::vector<Vec3> &vertices, const std::vector<IndexedTri> &tris)
      : vertices(vertices), tris(tris) {
      }
};