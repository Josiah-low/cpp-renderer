#pragma once

#include "core/canvas.h"
#include "core/mat4.h"
#include "core/vec3.h"
#include "rasterizer/instance.h"
#include "rasterizer/rasterizerScene.h"
#include "rasterizer/tri2D.h"
#include "rasterizer/vertex2D.h"

#include <vector>

inline constexpr int NUM_OF_CLIPPING_PLANES = 5;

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