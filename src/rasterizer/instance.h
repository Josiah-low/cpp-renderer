#pragma once

#include "core/mat4.h"
#include "rasterizer/mesh.h"

#include <algorithm>
#include <cstdlib>
#include <memory>
#include <utility>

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

  // mesh to instance transform model matrix (local space -> world space)
  Mat4 getModelMatrix() const {
    return this->translationMat4 * this->rotationMat4 * this->scalingMat4;
  }

  float getMaxScaleFactor() const {
    return std::max({std::abs(this->scalingMat4.m[0][0]),
                     std::abs(this->scalingMat4.m[1][1]),
                     std::abs(this->scalingMat4.m[2][2])});
  }
};
