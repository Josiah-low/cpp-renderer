#pragma once

#include "core/vec3.h"
#include <algorithm>
#include <cassert>
#include <vector>

// small struct for representing tris with 3 vertex INDICES v0, v1, v2, and a
// Vec3 color
struct IndexedTri {
  int v0;
  int v1;
  int v2;
  Vec3 color;
};

struct BoundingSphere {
  Vec3 centre;
  float radius;
};

inline BoundingSphere computeBoundingSphere(const std::vector<Vec3> &vertices);

struct Mesh {
  std::vector<Vec3> vertices;
  std::vector<IndexedTri> tris;
  BoundingSphere boundingSphere;

  Mesh(const std::vector<Vec3> &vertices, const std::vector<IndexedTri> &tris)
      : vertices(vertices), tris(tris),
        boundingSphere(computeBoundingSphere(vertices)) {}

  Mesh() : boundingSphere({ORIGIN, 0.0f}) {}
};

// computes rough bounding sphere of a mesh
BoundingSphere computeBoundingSphere(const std::vector<Vec3> &vertices) {
  // ensure the mesh is non-empty
  assert(!vertices.empty());

  // define centre of bounding sphere to be the vertex centroid
  Vec3 centroid(0.0, 0.0, 0.0);
  for (const Vec3 &v : vertices) {
    centroid += v;
  }
  centroid = centroid / vertices.size();

  // define radius of bounding sphere to be the distance between the centroid
  // and furthest vertex
  float radius = 0.0f;
  for (const Vec3 &v : vertices) {
    radius = std::max(radius, (v - centroid).length());
  }

  return BoundingSphere{centroid, radius};
}