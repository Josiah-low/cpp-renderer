#pragma once

#include "core/canvas.h"
#include "core/mat3.h"
#include "core/mat4.h"
#include "core/vec2.h"
#include "core/vec3.h"

#include <cassert>
#include <vector>

// default configuration
constexpr float VIEWPORT_WIDTH = 1.0f;
constexpr float VIEWPORT_HEIGHT = 1.0f;
// distance of viewport in front of camera
constexpr float VIEWPORT_DISTANCE = 1.0f;
constexpr Vec3 CAMERA_POSITION = ORIGIN;

struct ClippingPlane {
  Vec3 normal;
  float d;

  float signedDistance(const Vec3 &vertex) const {
    return dot(this->normal, vertex) + this->d;
  }

  Vec3 solveLineIntersection(const Vec3 &a, const Vec3 &b) const {
    float t = (-this->d - dot(a, this->normal)) / dot((b - a), this->normal);
    return a + t * (b - a);
  }
};

struct Camera {
  float viewportW;
  float viewportH;
  float viewportD;
  Vec3 position;
  // camera rotation is always applied (at ORIGIN) before translation (by
  // position), keeping behaviour predictable
  Mat3 rotationMatrix = IDENTITY_MAT_3;

  Camera(float viewportW = VIEWPORT_WIDTH, float viewportH = VIEWPORT_HEIGHT,
         float viewportD = VIEWPORT_DISTANCE,
         const Vec3 &position = CAMERA_POSITION)
      : viewportW(viewportW), viewportH(viewportH), viewportD(viewportD),
        position(position) {}

  // converts (x, y) coordinates on canvas space to (x, y, z) coordinates in 3D
  // world space. Applies rotation to the result. used for raytracer
  Vec3 canvasToViewport(const Canvas &canvas, float x, float y) const {
    return rotationMatrix * Vec3(x * (this->viewportW / canvas.w),
                                 y * (this->viewportH / canvas.h),
                                 this->viewportD);
  }

  // converts (x, y) coordinates on viewport (in 3D world space, with z fixed at
  // VIEWPORT_DISTANCE) to 2D coordinates on canvas. used for rasterizer
  Vec2 viewportToCanvas(const Canvas &canvas, float x, float y) const {
    return Vec2(x * (canvas.w / this->viewportW),
                y * (canvas.h / this->viewportH));
  }

  // perspective matrix P (world -> viewport)
  Mat4 getPerspectiveMatrix() const {
    return Mat4{1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                1.0f, 0.0f, 0.0f, 0.0f, 1.0f / this->viewportD,
                0.0f};
  }

  // viewport to canvas matrix M (viewport -> canvas)
  Mat4 getViewportToCanvasMatrix(const Canvas &canvas) const {
    float xRatio = canvas.w / this->viewportW;
    float yRatio = canvas.h / this->viewportH;
    return getScalingMat4(xRatio, yRatio, 1.0f);
  }

  // Projection matrix M•P (world -> canvas)
  Mat4 getProjectionMatrix(const Canvas &canvas) const {
    return getViewportToCanvasMatrix(canvas) * getPerspectiveMatrix();
  }

  // Inverse camera translation matrix C_T^-1
  Mat4 getInverseTranslationMatrix() const {
    return getTranslationMat4(-this->position.x, -this->position.y,
                              -this->position.z);
  }

  // Inverse camera rotation matrix C_R^-1
  Mat4 getInverseRotationMatrix() const {
    return getInverseRotation(this->rotationMatrix);
  }

  // Inverse camera transform matrix C_R^-1 • C_T^-1
  Mat4 getCameraMatrix() const {
    return getInverseRotationMatrix() * getInverseTranslationMatrix();
  }

  // returns the (x, y) coordinates on the canvas after projection to
  // viewport then to canvas
  Vec2 project(const Canvas &canvas, const Vec3 &position) const {
    assert(position.z != 0);
    float scale = this->viewportD / position.z;
    return viewportToCanvas(canvas, position.x * scale, position.y * scale);
  }

  // sets camera position to x, y, z
  void setPosition(float x, float y, float z) {
    this->position = Vec3(x, y, z);
  }

  // rotates camera about the vector (x, y, z) by degrees (pivot point = ORIGIN)
  void setRotation(float x, float y, float z, float degrees) {
    this->rotationMatrix = getRotationMat3(x, y, z, degrees);
  }

  // returns the clipping planes of the viewing frustum in order: near, left,
  // right, top, bottom
  std::vector<ClippingPlane> getClippingPlanes() const {
    Vec3 nNormal = Vec3(0.0f, 0.0f, 1.0f);

    // helper Vec3s
    Vec3 toViewport(0.0f, 0.0f, this->viewportD);
    Vec3 toRight(this->viewportW / 2, 0.0f, 0.0f);
    Vec3 toTop(0.0f, this->viewportH / 2, 0.0f);

    Vec3 lNormal = cross(toViewport - toRight, -toTop).normalized();
    Vec3 rNormal = cross(toViewport + toRight, toTop).normalized();
    Vec3 tNormal = cross(toViewport + toTop, -toRight).normalized();
    Vec3 bNormal = cross(toViewport - toTop, toRight).normalized();

    return {{nNormal, -this->viewportD},
            {lNormal, 0.0f},
            {rNormal, 0.0f},
            {tNormal, 0.0f},
            {bNormal, 0.0f}};
  }
};