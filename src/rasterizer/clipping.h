#pragma once

#include "core/mat4.h"
#include "core/vec3.h"
#include "rasterizer/instance.h"
#include "rasterizer/mesh.h"
#include <cassert>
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

// clipping plane for viewing frustum
struct ClippingPlane {
  Vec3 normal;
  float d;

  // signed distance between this plane and the vertex (D = N•v + d)
  float signedDistance(const Vec3 &vertex) const {
    return dot(this->normal, vertex) + this->d;
  }

  // returns where line segment ab crosses this plane. a and b must be on
  // opposite sides (or one of them on the plane)
  Vec3 intersectionWithLine(const Vec3 &a, const Vec3 &b) const {
    float denominator = dot((b - a), this->normal);
    assert(denominator != 0);
    float t = (-this->d - dot(a, this->normal)) / denominator;
    return a + t * (b - a);
  }
};

// mesh geometry (in camera space)
struct CameraSpaceGeometry {
  std::vector<Vec3> vertices;
  std::vector<IndexedTri> tris;
};

// INSIDE for completely inside, OUTSIDE for completely outside, PARTIAL for
// intersecting
BSCPInfo sphereIsWithinClippingPlane(const ClippingPlane &plane,
                                     const Vec3 &centre, float radius);

// clips camera space geometry against a plane, returning a newly built clipped
// cameraspace geometry
CameraSpaceGeometry
clipInstanceAgainstPlane(const ClippingPlane &plane,
                         const CameraSpaceGeometry &cameraSpaceGeometry);

// clips instance against clipping planes, returning the clipped instance IN
// CAMERA SPACE
std::optional<CameraSpaceGeometry>
clipInstance(const Instance &instance, const std::vector<ClippingPlane> &planes,
             const Mat4 &cameraModelMatrix);