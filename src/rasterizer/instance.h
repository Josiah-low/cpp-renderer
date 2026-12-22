#pragma once

#include "core/mat3.h"
#include "core/vec3.h"
#include "rasterizer/mesh.h"

// small struct for mesh instances
struct Instance {
  const Mesh &mesh;
  Vec3 scalingVec;
  Mat3 rotationMat;
  Vec3 translationVec;

  Instance(const Mesh &mesh, const Vec3 &scalingVec = Vec3(1.0f, 1.0f, 1.0f),
           const Mat3 &rotationMat = IDENTITY_MAT_3,
           const Vec3 &translationVec = ORIGIN)
      : mesh(mesh), scalingVec(scalingVec), rotationMat(rotationMat),
        translationVec(translationVec) {}
};