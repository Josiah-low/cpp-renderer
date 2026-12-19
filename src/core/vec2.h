#pragma once

#include <cassert>
#include <cmath>

struct Vec2 {

  float x;
  float y;

  constexpr Vec2(float x, float y) {
    this->x = x;
    this->y = y;
  }

  float &operator[](int index) {
    assert(index >= 0 && index < 2);
    switch (index) {
    case 0:
      return this->x;
    default:
      return this->y;
    }
  }

  // read-only
  float operator[](int index) const {
    assert(index >= 0 && index < 2);
    switch (index) {
    case 0:
      return this->x;
    default:
      return this->y;
    }
  }

  // negates channels
  Vec2 operator-() const { return Vec2(-this->x, -this->y); }

  float length() const;

  Vec2 normalized() const {
    float len = this->length();
    // stops 0 division (cannot normalize 0 vectors)
    assert(len > 0);
    return Vec2(this->x / len, this->y / len);
  }
};

inline constexpr Vec2 ORIGIN_VEC_2(0.0f, 0.0f);

inline Vec2 operator+(const Vec2 &v1, const Vec2 &v2) {
  return Vec2(v1.x + v2.x, v1.y + v2.y);
}

inline Vec2 operator-(const Vec2 &v1, const Vec2 &v2) {
  return Vec2(v1.x - v2.x, v1.y - v2.y);
}

// multiplies channels pairwise
inline Vec2 operator*(const Vec2 &v1, const Vec2 &v2) {
  return Vec2(v1.x * v2.x, v1.y * v2.y);
}

// scales vector by a scalar
inline Vec2 operator*(float factor, const Vec2 &v) {
  return Vec2(factor * v.x, factor * v.y);
}

// scales vector by a scalar
inline Vec2 operator*(const Vec2 &v, float factor) { return factor * v; }

// divides channels pairwise
inline Vec2 operator/(const Vec2 &v1, const Vec2 &v2) {
  return Vec2(v1.x / v2.x, v1.y / v2.y);
}

// divides vector by a scalar
inline Vec2 operator/(const Vec2 &v1, float factor) {
  return Vec2(v1.x / factor, v1.y / factor);
}

inline float dot(const Vec2 &v1, const Vec2 &v2) {
  return v1.x * v2.x + v1.y * v2.y;
}

inline float Vec2::length() const { return sqrtf(dot(*this, *this)); }

// NOTE: assumes v and n are normalized, and
// returns normalized reflected vector
inline Vec2 reflect(const Vec2 &v, const Vec2 &n) {
  Vec2 vNormalized = v.normalized();
  Vec2 nNormalized = n.normalized();
  return 2 * dot(nNormalized, vNormalized) * nNormalized - vNormalized;
}

// swaps the contents of v1 and v2 (MODIFIES POINTS PASSED TO THIS FUNCTION)
inline void swapVec2(Vec2 &v1, Vec2 &v2) {
  Vec2 temp = v1;
  v1 = v2;
  v2 = temp;
}
