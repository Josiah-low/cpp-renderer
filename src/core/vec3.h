#pragma once
#include <cassert>
#include <cmath>

struct Vec3 {

  float x;
  float y;
  float z;

  Vec3(float x, float y, float z) {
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

  float length() const;

  void normalize() {
    float len = this->length();
    // stops 0 division (cannot normalize 0 vectors)
    assert(len > 0);
    this->x = this->x / len;
    this->y = this->y / len;
    this->z = this->z / len;
  }

};

inline const Vec3 ORIGIN(0.0f, 0.0f, 0.0f); 

inline Vec3 operator+(const Vec3 v1, const Vec3 v2) {
  return Vec3(v1.x + v2.x, v1.y + v2.y, v1.z + v2.z);
}

inline Vec3 operator-(const Vec3 v1, const Vec3 v2) {
  return Vec3(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z);
}

// multiplies channels pairwise
inline Vec3 operator*(const Vec3 v1, const Vec3 v2) {
  return Vec3(v1.x * v2.x, v1.y * v2.y, v1.z * v2.z);
}


// scales vector by a scalar
inline Vec3 operator*(float factor, const Vec3 v) {
  return Vec3(factor * v.x, factor * v.y, factor * v.z);
}

// scales vector by a scalar
inline Vec3 operator*(const Vec3 v, float factor) {
  return factor * v;
}

// divides channels pairwise
inline Vec3 operator/(const Vec3 v1, const Vec3 v2) {
  return Vec3(v1.x / v2.x, v1.y / v2.y, v1.z / v2.z);
}

inline Vec3 cross(const Vec3 v1, const Vec3 v2) {
  float x = v1.y * v2.z - v1.z * v2.y;
  float y = v1.z * v2.x - v1.x * v2.z;
  float z = v1.x * v2.y - v1.y * v2.x;
  return Vec3(x, y, z);
}

inline float dot(const Vec3 v1, const Vec3 v2) {
  return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

inline float Vec3::length() const { return sqrtf(dot(*this, *this)); }