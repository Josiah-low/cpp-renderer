#pragma once

#include "core/mat4.h"
#include "rasterizer/mesh.h"

// small struct for mesh instances
struct Instance {
  const Mesh &mesh;
  // Is
  Mat4 scalingMat4;
  // Ir
  Mat4 rotationMat4;
  // It
  Mat4 translationMat4;

  Instance(const Mesh &mesh, const Mat4 &scalingMat4 = IDENTITY_MAT_4,
           const Mat4 &rotationMat4 = IDENTITY_MAT_4,
           const Mat4 &translationMat4 = IDENTITY_MAT_4)
      : mesh(mesh), scalingMat4(scalingMat4), rotationMat4(rotationMat4),
        translationMat4(translationMat4) {}

  // mesh to instance transform model matrix (mesh -> instance)
  Mat4 getModelMatrix() const {
    return this->translationMat4 * this->rotationMat4 * this->scalingMat4;
  }
};