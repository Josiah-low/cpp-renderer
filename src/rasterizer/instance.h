#pragma once

#include "core/mat3.h"
#include "core/mat4.h"
#include "core/vec3.h"
#include "rasterizer/mesh.h"

// small struct for mesh instances
struct Instance {
  const Mesh &mesh;
  Mat4 scalingMat4;
  Mat4 rotationMat4;
  Mat4 translationMat4;

  Instance(const Mesh &mesh, const Mat4 &scalingMat4 = IDENTITY_MAT_4,
           const Mat4 &rotationMat4 = IDENTITY_MAT_4,
           const Mat4 &translationMat4 = IDENTITY_MAT_4)
      : mesh(mesh), scalingMat4(scalingMat4), rotationMat4(rotationMat4),
        translationMat4(translationMat4) {}
};