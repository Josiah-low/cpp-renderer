#pragma once

#include "core/canvas.h"
#include "core/mat3.h"
#include "core/vec2.h"
#include "core/vec3.h"
#include "rasterizer/vertex2D.h"
#include "rasterizer/vertex3D.h"

// tMin value to use in traceRay() for camera rays. Multiplied by
// camera-to-pixel vector. The ray reaches z = viewportD at t = 1, which is the
// plane the pixel sits on. Not a world-unit distance, unlike the shadow and
// reflection rays' tMins. Only correct when D = camera-to-pixel direction
// vector unnormalized.
inline constexpr float CAMERA_RAY_T_MIN = 1.0f;

// default configuration
constexpr float VIEWPORT_WIDTH = 1.0f;
constexpr float VIEWPORT_HEIGHT = 1.0f;
// distance of viewport in front of camera
constexpr float VIEWPORT_DISTANCE = 1.0f;
constexpr Vec3 CAMERA_POSITION = ORIGIN;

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

  // returns the Vertex2D on the canvas after projection to
  // viewport then to canvas
  Vertex2D project(const Canvas &canvas, const Vertex3D &v) const {
    float scale = this->viewportD / v.position.z;
    return Vertex2D(
        viewportToCanvas(canvas, v.position.x * scale, v.position.y * scale),
        v.color);
  }

  // sets camera position to x, y, z
  void setPosition(float x, float y, float z) {
    this->position = Vec3(x, y, z);
  }

  // rotates camera about the vector (x, y, z) by degrees (pivot point = ORIGIN)
  void setRotation(float x, float y, float z, float degrees) {
    this->rotationMatrix = getRotationMat3(x, y, z, degrees);
  }
};