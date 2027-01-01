#pragma once

#include "core/camera.h"
#include "core/mat4.h"
#include "core/vec3.h"
#include "core/vec4.h"
#include "rasterizer/mesh.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

// small struct for mesh instances
struct Instance {
  std::shared_ptr<const Mesh> mesh;
  // Is
  Mat4 scalingMat4;
  // Ir
  Mat4 rotationMat4;
  // It
  Mat4 translationMat4;

  Instance(std::shared_ptr<const Mesh> mesh,
           const Mat4 &scalingMat4 = IDENTITY_MAT_4,
           const Mat4 &rotationMat4 = IDENTITY_MAT_4,
           const Mat4 &translationMat4 = IDENTITY_MAT_4)
      : mesh(std::move(mesh)), scalingMat4(scalingMat4),
        rotationMat4(rotationMat4), translationMat4(translationMat4) {}

  Instance() = default;

  // mesh to instance transform model matrix (mesh -> instance)
  Mat4 getModelMatrix() const {
    return this->translationMat4 * this->rotationMat4 * this->scalingMat4;
  }

  float getMaxScaleFactor() const {
    return std::max({std::abs(this->scalingMat4.m[0][0]),
                     std::abs(this->scalingMat4.m[1][1]),
                     std::abs(this->scalingMat4.m[2][2])});
  }
};

inline std::optional<Instance>
clipInstanceAgainstPlane(const ClippingPlane &plane,
                         const std::optional<Instance> &instance,
                         const std::vector<Vec3> &cameraSpaceVertices,
                         const Vec3 &instanceBoundingSphereCentre,
                         float instanceBoundingSphereRadius) {
  // test against sphere
  float d = plane.signedDistance(instanceBoundingSphereCentre);
  if (d >= 0 && d >= instanceBoundingSphereRadius) {
    // sphere fully inside, return full instance (still in local space)
    return instance;
  } else if (d < 0 && d <= -instanceBoundingSphereRadius) {
    // sphere fully outside, return null
    return std::nullopt;
  } else {
    // sphere partially inside and outside, test against each tri
    Mesh clippedMesh;
    for (const IndexedTri &t : instance->mesh->tris) {
      // test all 3 vertices
      Vec3 v0 = cameraSpaceVertices.at(t.v0);
      Vec3 v1 = cameraSpaceVertices.at(t.v1);
      Vec3 v2 = cameraSpaceVertices.at(t.v2);
      float d0 = plane.signedDistance(v0);
      float d1 = plane.signedDistance(v1);
      float d2 = plane.signedDistance(v2);

      // CASE 1: all 3 vertices inside, append to mesh
      if (d0 >= 0 && d1 >= 0 && d2 >= 0) {
        clippedMesh.vertices.insert(clippedMesh.vertices.end(), {v0, v1, v2});
        int n = clippedMesh.vertices.size();
        clippedMesh.tris.push_back({n - 3, n - 2, n - 1, t.color});

        // CASE 2: all 3 vertices outside, don't append to mesh
      } else if (d0 < 0 && d1 < 0 && d2 < 0) {

        // CASE 3: 1 inside, 2 outside (3 choose 1 = 3 subcases)
      } else if (d0 >= 0 && d1 < 0 && d2 < 0) {
        // only v0 inside, find the 2 new intersection points
        Vec3 v1_new = plane.solveLineIntersection(v0, v1);
        Vec3 v2_new = plane.solveLineIntersection(v0, v2);
        clippedMesh.vertices.insert(clippedMesh.vertices.end(),
                                    {v0, v1_new, v2_new});
        int n = clippedMesh.vertices.size();
        // tri v0,v1_new,v2_new
        clippedMesh.tris.push_back({n - 3, n - 2, n - 1, t.color});
      } else if (d0 < 0 && d1 >= 0 && d2 < 0) {
        // only v1 inside, find the 2 new intersection points
        Vec3 v0_new = plane.solveLineIntersection(v1, v0);
        Vec3 v2_new = plane.solveLineIntersection(v1, v2);
        clippedMesh.vertices.insert(clippedMesh.vertices.end(),
                                    {v0_new, v1, v2_new});
        int n = clippedMesh.vertices.size();
        // tri v0_new,v1,v2_new
        clippedMesh.tris.push_back({n - 3, n - 2, n - 1, t.color});
      } else if (d0 < 0 && d1 < 0 && d2 >= 0) {
        // only v2 inside, find the 2 new intersection points
        Vec3 v0_new = plane.solveLineIntersection(v2, v0);
        Vec3 v1_new = plane.solveLineIntersection(v2, v1);
        clippedMesh.vertices.insert(clippedMesh.vertices.end(),
                                    {v0_new, v1_new, v2});
        int n = clippedMesh.vertices.size();
        // tri v1_new,v2,v0_new
        clippedMesh.tris.push_back({n - 2, n - 1, n - 3, t.color});

        // CASE 4: 2 inside, 1 outside (3 choose 2 = 3 subcases)
      } else if (d0 >= 0 && d1 >= 0 && d2 < 0) {
        // only v0 and v1 inside, tri -> 2 new tris
        Vec3 v0_new = plane.solveLineIntersection(v0, v2);
        Vec3 v1_new = plane.solveLineIntersection(v1, v2);
        clippedMesh.vertices.insert(clippedMesh.vertices.end(),
                                    {v0, v0_new, v1, v1_new});
        int n = clippedMesh.vertices.size();
        // tri v0,v1,v0_new,
        clippedMesh.tris.push_back({n - 4, n - 2, n - 3, t.color});
        // tri v0_new,v1,v1_new
        clippedMesh.tris.push_back({n - 3, n - 2, n - 1, t.color});
      } else if (d0 >= 0 && d1 < 0 && d2 >= 0) {
        // only v0 and v2 inside, tri -> 2 new tris
        Vec3 v2_new = plane.solveLineIntersection(v2, v1);
        Vec3 v0_new = plane.solveLineIntersection(v0, v1);
        clippedMesh.vertices.insert(clippedMesh.vertices.end(),
                                    {v2, v2_new, v0, v0_new});
        int n = clippedMesh.vertices.size();
        // tri v2,v0,v2_new
        clippedMesh.tris.push_back({n - 4, n - 2, n - 3, t.color});
        // tri v2_new,v0,v0_new
        clippedMesh.tris.push_back({n - 3, n - 2, n - 1, t.color});
      } else {
        // only v1 and v2 inside, tri -> 2 new tris
        Vec3 v1_new = plane.solveLineIntersection(v1, v0);
        Vec3 v2_new = plane.solveLineIntersection(v2, v0);
        clippedMesh.vertices.insert(clippedMesh.vertices.end(),
                                    {v1, v1_new, v2, v2_new});
        int n = clippedMesh.vertices.size();
        // tri v1,v2,v1_new,
        clippedMesh.tris.push_back({n - 4, n - 2, n - 3, t.color});
        // tri v1_new,v2,v2_new
        clippedMesh.tris.push_back({n - 3, n - 2, n - 1, t.color});
      }
    }
    auto clippedMeshPtr = std::make_shared<const Mesh>(clippedMesh);
    // returned mesh instance is already in camera space
    return Instance(clippedMeshPtr);
  }
}

inline std::optional<Instance>
clipInstance(const Instance &instance, const std::vector<ClippingPlane> &planes,
             const Mat4 &cameraModelMatrix) {
  const BoundingSphere &bs = instance.mesh->boundingSphere;
  Vec3 centre = (cameraModelMatrix * Vec4(bs.centre, 1.0f)).toVec3();
  float radius = instance.getMaxScaleFactor() * bs.radius;

  std::optional<Instance> result = instance;

  for (const ClippingPlane &plane : planes) {
    // compute vertices projected to camera space (C^-1R • C^-1T • It • Is •
    // Ir)
    std::vector<Vec3> cameraSpaceVertices;
    cameraSpaceVertices.reserve(result->mesh->vertices.size());
    for (const Vec3 &v : result->mesh->vertices) {
      cameraSpaceVertices.push_back(
          (cameraModelMatrix * Vec4(v, 1.0f)).toVec3());
    }
    result = clipInstanceAgainstPlane(plane, result, cameraSpaceVertices,
                                      centre, radius);
    if (result == std::nullopt) {
      return std::nullopt;
    }
  }
  return result;
}