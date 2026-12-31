#pragma once

#include "core/camera.h"
#include "core/mat4.h"
#include "core/vec3.h"
#include "rasterizer/mesh.h"
#include <algorithm>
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

  Vec3 getTranslationVec3() const {
    return Vec3(this->translationMat4.m[0][3], this->translationMat4.m[1][3],
                this->translationMat4.m[2][3]);
  }

  float getMaxScaleFactor() const {
    return std::max({this->scalingMat4.m[0][0], this->scalingMat4.m[1][1],
                     this->scalingMat4.m[2][2]});
  }
};

inline float signedDistance(const ClippingPlane &plane, const Vec3 &vertex) {
  return dot(plane.normal, vertex) + plane.d;
}

inline bool clipInstanceAgainstPlane(const Instance &instance,
                                     const ClippingPlane &plane,
                                     const Vec3 &instanceBoundingSphereCentre,
                                     float instanceBoundingSphereRadius) {
  float d = signedDistance(plane, instanceBoundingSphereCentre);
  if (d >= 0) {
    if (d >= instanceBoundingSphereRadius) {
      return true;
    }
  }
  if (d < 0) {
    if (d <= -instanceBoundingSphereRadius) {
      return false;
    }
  }
  return false;
}

inline bool clipInstance(const Instance &instance,
                         const std::vector<ClippingPlane> &planes,
                         const Vec3 &boundingSphereTranslation,
                         float boundingSphereScaleFactor) {
  for (const ClippingPlane &plane : planes) {
    if (clipInstanceAgainstPlane(
            instance, plane,
            instance.mesh->boundingSphere.centre + boundingSphereTranslation,
            instance.mesh->boundingSphere.radius * boundingSphereScaleFactor) ==
        false) {
      return false;
    }
  }
  return true;
}