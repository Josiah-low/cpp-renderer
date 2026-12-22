#pragma once

#include "core/mat3.h"
#include "core/vec3.h"
#include "rasterizer/mesh.h"

// small struct for mesh instances
struct Instance {
  Mesh mesh;
  Mat3 scalingMat;
  Mat3 rotationMat;
  Vec3 translationVec;

  Instance(const Mesh &mesh, const Mat3 &scalingMat = IDENTITY_MAT_3,
           const Mat3 &rotationMat = IDENTITY_MAT_3,
           const Vec3 &translationVec = ORIGIN)
      : mesh(mesh), scalingMat(scalingMat), rotationMat(rotationMat),
        translationVec(translationVec) {}
};