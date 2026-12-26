#pragma once

#include "core/mat3.h"
#include "core/vec4.h"

#include <cassert>
#include <cmath>

struct Mat4 {
  float m[4][4]{};

  constexpr Mat4(float m00, float m01, float m02, float m03, float m10,
                 float m11, float m12, float m13, float m20, float m21,
                 float m22, float m23, float m30, float m31, float m32,
                 float m33)
      : m{{m00, m01, m02, m03},
          {m10, m11, m12, m13},
          {m20, m21, m22, m23},
          {m30, m31, m32, m33}} {}

  constexpr Mat4()
      : Mat4(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
             0.0f, 0.0f, 0.0f, 0.0f, 0.0f) {}
};

inline const Mat4 IDENTITY_MAT_4{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
                                 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                                 0.0f, 0.0f, 0.0f, 1.0f};

inline Mat4 operator+(const Mat4 &first, const Mat4 &second) {
  Mat4 result;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      result.m[i][j] = first.m[i][j] + second.m[i][j];
    }
  }
  return result;
}

inline Mat4 operator-(const Mat4 &first, const Mat4 &second) {
  Mat4 result;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      result.m[i][j] = first.m[i][j] - second.m[i][j];
    }
  }
  return result;
}

inline Mat4 operator*(const Mat4 &first, const Mat4 &second) {
  Mat4 result;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      result.m[i][j] =
          first.m[i][0] * second.m[0][j] + first.m[i][1] * second.m[1][j] +
          first.m[i][2] * second.m[2][j] + first.m[i][3] * second.m[3][j];
    }
  }
  return result;
}

inline Mat4 operator*(float scaleFactor, const Mat4 &mat) {
  Mat4 result;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      result.m[i][j] = scaleFactor * mat.m[i][j];
    }
  }
  return result;
}

inline Mat4 operator*(const Mat4 &mat, float scaleFactor) {
  return scaleFactor * mat;
}

// get rotation matrix for rotation about vector (x, y, z) by degrees
inline Mat4 getRotationMat4(float x, float y, float z, float degrees) {
  assert(x != 0.0f || y != 0.0f || z != 0.0f);

  // pad Mat3's rotation matrix in this way
  Mat3 R = getRotationMat3(x, y, z, degrees);
  return Mat4{R.m[0][0], R.m[0][1], R.m[0][2], 0.0f,      R.m[1][0], R.m[1][1],
              R.m[1][2], 0.0f,      R.m[2][0], R.m[2][1], R.m[2][2], 0.0f,
              0.0f,      0.0f,      0.0f,      1.0f};
}

// get scaling matrix for scaling along x-axis by sX, y-axis by sY, and z-axis
// by sZ
inline Mat4 getScalingMat4(float sX, float sY, float sZ) {
  return Mat4{sX,   0.0f, 0.0f, 0.0f, 0.0f, sY,   0.0f, 0.0f,
              0.0f, 0.0f, sZ,   0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
}

// get translation matrix for translating along x-axis by tX, y-axis by tY, and
// z-axis by tZ
inline Mat4 getTranslationMat4(float tX, float tY, float tZ) {
  return Mat4{1.0f, 0.0f, 0.0f, tX, 0.0f, 1.0f, 0.0f, tY,
              0.0f, 0.0f, 1.0f, tZ, 0.0f, 0.0f, 0.0f, 1.0f};
}

inline Vec4 operator*(const Mat4 &mat, const Vec4 &vec) {
  return Vec4(mat.m[0][0] * vec.x + mat.m[0][1] * vec.y + mat.m[0][2] * vec.z +
                  mat.m[0][3] * vec.w,
              mat.m[1][0] * vec.x + mat.m[1][1] * vec.y + mat.m[1][2] * vec.z +
                  mat.m[1][3] * vec.w,
              mat.m[2][0] * vec.x + mat.m[2][1] * vec.y + mat.m[2][2] * vec.z +
                  mat.m[2][3] * vec.w,
              mat.m[3][0] * vec.x + mat.m[3][1] * vec.y + mat.m[3][2] * vec.z +
                  mat.m[3][3] * vec.w);
}

// basically the transpose of mat, padded into Mat4
inline Mat4 getInverseRotation(const Mat3 &mat) {
  Mat4 result;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (i < 3 && j < 3) {
        result.m[i][j] = mat.m[j][i];
      } else if (i == 3 && j == 3) {
        result.m[i][j] = 1;
      } else {
        result.m[i][j] = 0;
      }
    }
  }
  return result;
}