#pragma once

#include "core/vec3.h"

#include <cassert>
#include <cmath>
#include <numbers>

struct Mat3 {
  float m[3][3];

  Mat3(float m00, float m01, float m02, float m10, float m11, float m12,
       float m20, float m21, float m22) {
    this->m[0][0] = m00;
    this->m[0][1] = m01;
    this->m[0][2] = m02;
    this->m[1][0] = m10;
    this->m[1][1] = m11;
    this->m[1][2] = m12;
    this->m[2][0] = m20;
    this->m[2][1] = m21;
    this->m[2][2] = m22;
  }

  Mat3() { Mat3(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f); }
};

inline const Mat3 IDENTITY_MAT_3 =
    Mat3(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);

inline Mat3 getRotXMat3(float theta) {
  float thetaInRadians = (theta / 180.0f) * std::numbers::pi_v<float>;
  return Mat3(1.0f, 0.0f, 0.0f, 0.0f, cosf(thetaInRadians),
              -sinf(thetaInRadians), 0.0f, sinf(thetaInRadians),
              cosf(thetaInRadians));
}

inline Mat3 getRotYMat3(float theta) {
  float thetaInRadians = (theta / 180.0f) * std::numbers::pi_v<float>;
  return Mat3(cosf(thetaInRadians), 0.0f, sinf(thetaInRadians), 0.0f, 1.0f,
              0.0f, -sinf(thetaInRadians), 0.0f, cosf(thetaInRadians));
}

inline Mat3 getRotZMat3(float theta) {
  float thetaInRadians = (theta / 180.0f) * std::numbers::pi_v<float>;

  return Mat3(cosf(thetaInRadians), -sinf(thetaInRadians), 0.0f,
              sinf(thetaInRadians), cosf(thetaInRadians), 0.0f, 0.0f, 0.0f,
              1.0f);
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

// get rotation matrix for rotation about vector (x, y, z) by theta degrees
inline Mat3 getRotationMat3(float x, float y, float z, float theta) {
  float thetaInRadians = (theta / 180.0f) * std::numbers::pi_v<float>;
  Vec3 normalized = Vec3(x, y, z).normalized();
  float ux = normalized.x;
  float uy = normalized.y;
  float uz = normalized.z;
  // skew-symmetric matrix K
  Mat3 K = Mat3(0.0f, -uz, uy, uz, 0, -ux, -uy, ux, 0);
  // rodrigues' rotation formula
  Mat3 R = IDENTITY_MAT_3 + (sinf(thetaInRadians) * K) +
           ((1 - cosf(thetaInRadians)) * (K * K));
  return R;
}

inline Vec3 operator*(const Mat3 &mat, const Vec3 &vec) {
  float ans[3];
  for (int i = 0; i < 3; i++) {
    ans[i] = mat.m[i][0] * vec.x + mat.m[i][1] * vec.y + mat.m[i][2] * vec.z;
  }
  return Vec3(ans[0], ans[1], ans[2]);
}
