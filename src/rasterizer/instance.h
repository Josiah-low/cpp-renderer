#pragma once

#include "core/camera.h"
#include "core/mat4.h"
#include "core/vec3.h"
#include "core/vec4.h"
#include "rasterizer/mesh.h"
#include <algorithm>
#include <cstdlib>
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

  float getMaxScaleFactor() const {
    return std::max({std::abs(this->scalingMat4.m[0][0]),
                     std::abs(this->scalingMat4.m[1][1]),
                     std::abs(this->scalingMat4.m[2][2])});
  }
};

inline float signedDistance(const ClippingPlane &plane, const Vec3 &vertex) {
  return dot(plane.normal, vertex) + plane.d;
}

inline bool clipInstanceAgainstPlane(const ClippingPlane &plane,
                                     const Vec3 &instanceBoundingSphereCentre,
                                     float instanceBoundingSphereRadius) {
  float d = signedDistance(plane, instanceBoundingSphereCentre);
  return !(d < -instanceBoundingSphereRadius);
}

inline bool clipInstance(const Instance &instance,
                         const std::vector<ClippingPlane> &planes,
                         const Mat4 &cameraMatrix) {
  const BoundingSphere &bs = instance.mesh->boundingSphere;
  Vec3 centre = (cameraMatrix * Vec4(bs.centre, 1.0f)).toVec3();
  float radius = instance.getMaxScaleFactor() * bs.radius;
  for (const ClippingPlane &plane : planes) {
    if (clipInstanceAgainstPlane(plane, centre, radius) == false) {
      return false;
    }
  }
  return true;
}