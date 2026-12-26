#pragma once

#include "core/vec2.h"
#include <cassert>
#include <cmath>

struct Vec3 {

  float x;
  float y;
  float z;

  constexpr Vec3(float x, float y, float z) {
    this->x = x;
    this->y = y;
    this->z = z;
  }

  float &operator[](int index) {
    assert(index >= 0 && index < 3);
    switch (index) {
    case 0:
      return this->x;
    case 1:
      return this->y;
    default:
      return this->z;
    }
  }

  // read-only
  float operator[](int index) const {
    assert(index >= 0 && index < 3);
    switch (index) {
    case 0:
      return this->x;
    case 1:
      return this->y;
    default:
      return this->z;
    }
  }

  // negates channels
  Vec3 operator-() const { return Vec3(-this->x, -this->y, -this->z); }

  // mutates original Vec3
  constexpr Vec3 &operator+=(const Vec3 &other) {
    this->x += other.x;
    this->y += other.y;
    this->z += other.z;
    return *this;
  }

  float length() const;

  Vec3 normalized() const {
    float len = this->length();
    // stops 0 division (cannot normalize 0 vectors)
    assert(len > 0);
    return Vec3(this->x / len, this->y / len, this->z / len);
  }

  // simply drop the z coordinate
  Vec2 toVec2() const {
    return Vec2(this->x, this->y);
  }
};

inline constexpr Vec3 ORIGIN(0.0f, 0.0f, 0.0f);

inline Vec3 operator+(const Vec3 &v1, const Vec3 &v2) {
  return Vec3(v1.x + v2.x, v1.y + v2.y, v1.z + v2.z);
}

inline Vec3 operator-(const Vec3 &v1, const Vec3 &v2) {
  return Vec3(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z);
}

// multiplies channels pairwise
inline Vec3 operator*(const Vec3 &v1, const Vec3 &v2) {
  return Vec3(v1.x * v2.x, v1.y * v2.y, v1.z * v2.z);
}

// scales vector by a scalar
inline Vec3 operator*(float factor, const Vec3 &v) {
  return Vec3(factor * v.x, factor * v.y, factor * v.z);
}

// scales vector by a scalar
inline Vec3 operator*(const Vec3 &v, float factor) { return factor * v; }

// divides channels pairwise
inline Vec3 operator/(const Vec3 &v1, const Vec3 &v2) {
  return Vec3(v1.x / v2.x, v1.y / v2.y, v1.z / v2.z);
}

// divides vector by a scalar
inline Vec3 operator/(const Vec3 &v1, float factor) {
  return Vec3(v1.x / factor, v1.y / factor, v1.z / factor);
}

inline Vec3 cross(const Vec3 &v1, const Vec3 &v2) {
  float x = v1.y * v2.z - v1.z * v2.y;
  float y = v1.z * v2.x - v1.x * v2.z;
  float z = v1.x * v2.y - v1.y * v2.x;
  return Vec3(x, y, z);
}

inline float dot(const Vec3 &v1, const Vec3 &v2) {
  return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

inline float Vec3::length() const { return sqrtf(dot(*this, *this)); }

// NOTE: assumes v and n are normalized, and
// returns normalized reflected vector
inline Vec3 reflect(const Vec3 &v, const Vec3 &n) {
  Vec3 vNormalized = v.normalized();
  Vec3 nNormalized = n.normalized();
  return 2 * dot(nNormalized, vNormalized) * nNormalized - vNormalized;
}

// swaps the contents of v1 and v2 (MODIFIES POINTS PASSED TO THIS FUNCTION)
inline void swapVec3(Vec3 &v1, Vec3 &v2) {
  Vec3 temp = v1;
  v1 = v2;
  v2 = temp;
}