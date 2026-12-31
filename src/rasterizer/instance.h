#pragma once

#include "core/camera.h"
#include "core/mat4.h"
#include "core/vec3.h"
#include "rasterizer/mesh.h"
#include <cstddef>
#include <memory>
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

  // mesh to instance transform model matrix (mesh -> instance)
  Mat4 getModelMatrix() const {
    return this->translationMat4 * this->rotationMat4 * this->scalingMat4;
  }
};

inline float signedDistance(const ClippingPlane &plane, const Vec3 &vertex) {
  return dot(plane.normal, vertex) + plane.d;
}

inline bool clipInstanceAgainstPlane(const Instance &instance,
                                     const ClippingPlane &plane) {
  float d = signedDistance(plane, instance.mesh->boundingSphere.centre);
  if (d >= 0) {
    if (d >= instance.mesh->boundingSphere.radius) {
      return true;
    }
  }
  if (d < 0) {
    if (d <= -instance.mesh->boundingSphere.radius) {
      return false;
    }
  }
}

inline bool clipInstance(const Instance &instance,
                         const std::vector<ClippingPlane> &planes) {
  for (const ClippingPlane &plane : planes) {
    if (clipInstanceAgainstPlane(instance, plane) == false) {
      return false;
    }
  }
  return true;
}