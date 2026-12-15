#pragma once

#include "core/vec3.h"

#include <cassert>
#include <cmath>
#include <numbers>
#include <iostream>

struct Mat3 {
  float m[3][3]{};

  constexpr Mat3(float m00, float m01, float m02, float m10, float m11,
                 float m12, float m20, float m21, float m22)
      : m{{m00, m01, m02}, {m10, m11, m12}, {m20, m21, m22}} {}

  Mat3() { Mat3(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f); }
};

inline const Mat3 IDENTITY_MAT_3{
    1.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 1.0f
};

std::ostream& operator<<(std::ostream& os, const Mat3 &m) {
    os << "{ " << m.m[0][0] << ' ' << m.m[0][1] << ' ' << m.m[0][2] << '\n';
    os << "{ " << m.m[1][0] << ' ' << m.m[1][1] << ' ' << m.m[1][2] << '\n';
    os << "{ " << m.m[2][0] << ' ' << m.m[2][1] << ' ' << m.m[2][2] << '\n';
    return os; 
}

inline constexpr float toRadians(float degrees) {
    return (degrees / 180.0f) * std::numbers::pi_v<float>;
}

inline Mat3 getRotXMat3(float degrees) {
  float radians = toRadians(degrees);
  float c = cosf(radians);
  float s = sinf(radians);
  return Mat3(1.0f, 0.0f, 0.0f, 
              0.0f, c, -s,
              0.0f, s, c);
}

inline Mat3 getRotYMat3(float degrees) {
  float radians = toRadians(degrees);
  float c = cosf(radians);
  float s = sinf(radians);
  return Mat3(c, 0.0f, s,
              0.0f, 1.0f, 0.0f, 
              -s, 0.0f, c);
}

inline Mat3 getRotZMat3(float degrees) {
  float radians = toRadians(degrees);
  float c = cosf(radians);
  float s = sinf(radians);
  return Mat3(c, -s, 0.0f,
              s, c, 0.0f, 
              0.0f, 0.0f, 1.0f);
}

inline Mat3 operator+(const Mat3 &first, const Mat3 &second) {
  Mat3 result;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      result.m[i][j] = first.m[i][j] + second.m[i][j];
    }
  }
  return result;
}

inline Mat3 operator-(const Mat3 &first, const Mat3 &second) {
  Mat3 result;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      result.m[i][j] = first.m[i][j] - second.m[i][j];
    }
  }
  return result;
}

inline Mat3 operator*(const Mat3 &first, const Mat3 &second) {
  Mat3 result;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      result.m[i][j] = first.m[i][0] * second.m[0][j] +
                       first.m[i][1] * second.m[1][j] +
                       first.m[i][2] * second.m[2][j];
    }
  }
  return result;
}

inline Mat3 operator*(float scaleFactor, const Mat3 &mat) {
  Mat3 result;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      result.m[i][j] = scaleFactor * mat.m[i][j];
    }
  }
  return result;
}

inline Mat3 operator*(const Mat3 &mat, float scaleFactor) {
  return scaleFactor * mat;
}

// get rotation matrix for rotation about vector (x, y, z) by degrees
inline Mat3 getRotationMat3(float x, float y, float z, float degrees) {
  assert(x != 0.0f || y != 0.0f || z != 0.0f);

  float radians = toRadians(degrees);
  Vec3 normalized = Vec3(x, y, z).normalized();
  float ux = normalized.x;
  float uy = normalized.y;
  float uz = normalized.z;

  // skew-symmetric matrix K
  Mat3 K(0.0f, -uz, uy, 
         uz, 0.0f, -ux,
         -uy, ux, 0.0f);

  // rodrigues' rotation formula
  Mat3 R = IDENTITY_MAT_3 + (sinf(radians) * K) + ((1 - cosf(radians)) * (K * K));
  return R;
}

inline Vec3 operator*(const Mat3 &mat, const Vec3 &vec) {
    return Vec3(
        mat.m[0][0] * vec.x + mat.m[0][1] * vec.y + mat.m[0][2] * vec.z,
        mat.m[1][0] * vec.x + mat.m[1][1] * vec.y + mat.m[1][2] * vec.z,
        mat.m[2][0] * vec.x + mat.m[2][1] * vec.y + mat.m[2][2] * vec.z                
    );
}


