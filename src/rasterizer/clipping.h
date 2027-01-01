#pragma once

#include "core/mat4.h"
#include "core/vec3.h"
#include "rasterizer/instance.h"
#include "rasterizer/mesh.h"
#include <optional>
#include <vector>

// info about BS in relation to a clipping plane
enum BSCPInfo {
  // means BS fully inside clipping plane
  INSIDE,
  // means BS fully outside clipping plane
  OUTSIDE,
  // means BS halfway inside and outside clipping plane
  PARTIAL
};

struct ClippingPlane {
  Vec3 normal;
  float d;

  float signedDistance(const Vec3 &vertex) const {
    return dot(this->normal, vertex) + this->d;
  }

  Vec3 intersectionWithLine(const Vec3 &a, const Vec3 &b) const {
    float t = (-this->d - dot(a, this->normal)) / dot((b - a), this->normal);
    return a + t * (b - a);
  }
};

struct CameraSpaceGeometry {
  std::vector<Vec3> vertices;
  std::vector<IndexedTri> tris;
};

BSCPInfo sphereIsWithinClippingPlane(const ClippingPlane &plane,
                                     const Vec3 &centre, float radius);

CameraSpaceGeometry
clipInstanceAgainstPlane(const ClippingPlane &plane,
                         const CameraSpaceGeometry &cameraSpaceGeometry);

std::optional<CameraSpaceGeometry>
clipInstance(const Instance &instance, const std::vector<ClippingPlane> &planes,
             const Mat4 &cameraModelMatrix);