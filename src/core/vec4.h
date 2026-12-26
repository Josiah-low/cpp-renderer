#pragma once

#include "core/vec3.h"

#include <cassert>
#include <cmath>

struct Vec4 {

  float x;
  float y;
  float z;
  float w;

  constexpr Vec4(float x, float y, float z, float w) {
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
  }

  constexpr Vec4(const Vec3 &v, float w = 1.0f) : Vec4(v.x, v.y, v.z, w) {}

  float &operator[](int index) {
    assert(index >= 0 && index < 3);
    switch (index) {
    case 0:
      return this->x;
    case 1:
      return this->y;
    case 2:
      return this->z;
    default:
      return this->w;
    }
  }

  // read-only
  float operator[](int index) const {
    assert(index >= 0 && index < 4);
    switch (index) {
    case 0:
      return this->x;
    case 1:
      return this->y;
    case 2:
      return this->z;
    default:
      return this->w;
    }
  }

  // converts homogeneous (x, y, z, w) -> to 3D coordinates (x/w, y/w, z/w)
  Vec3 toVec3() const { return Vec3(this->x / w, this->y / w, this->z / w); }
};

inline Vec4 operator+(const Vec4 &v1, const Vec4 &v2) {
  return Vec4(v1.x + v2.x, v1.y + v2.y, v1.z + v2.z, v1.w + v2.w);
}

inline Vec4 operator-(const Vec4 &v1, const Vec4 &v2) {
  return Vec4(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z, v1.w - v2.w);
}

// multiplies channels pairwise
inline Vec4 operator*(const Vec4 &v1, const Vec4 &v2) {
  return Vec4(v1.x * v2.x, v1.y * v2.y, v1.z * v2.z, v1.w * v2.w);
}

// scales vector by a scalar
inline Vec4 operator*(float factor, const Vec4 &v) {
  return Vec4(factor * v.x, factor * v.y, factor * v.z, factor * v.w);
}

// scales vector by a scalar
inline Vec4 operator*(const Vec4 &v, float factor) { return factor * v; }

// divides channels pairwise
inline Vec4 operator/(const Vec4 &v1, const Vec4 &v2) {
  return Vec4(v1.x / v2.x, v1.y / v2.y, v1.z / v2.z, v1.w / v2.w);
}

// divides vector by a scalar
inline Vec4 operator/(const Vec4 &v1, float factor) {
  return Vec4(v1.x / factor, v1.y / factor, v1.z / factor, v1.w / factor);
}

// swaps the contents of v1 and v2 (MODIFIES POINTS PASSED TO THIS FUNCTION)
inline void swapVec4(Vec4 &v1, Vec4 &v2) {
  Vec4 temp = v1;
  v1 = v2;
  v2 = temp;
}