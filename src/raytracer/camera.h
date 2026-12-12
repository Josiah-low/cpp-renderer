#pragma once

#include "core/canvas.h"
#include "core/vec3.h"
#include <cerrno>

// tMin value to use in traceRay() for camera rays. Multiplied by
// camera-to-pixel vector. The ray reaches z = viewportD at t = 1, which is the
// plane the pixel sits on. Not a world-unit distance, unlike the shadow and
// reflection rays' tMins. Only correct when D = camera-to-pixel direction
// vector unnormalized.
inline constexpr float CAMERA_RAY_T_MIN = 1.0f;

// default configuration
constexpr float VIEWPORT_WIDTH = 1.0f;
constexpr float VIEWPORT_HEIGHT = 1.0f;
constexpr float VIEWPORT_DISTANCE = 1.0f;
// distance in front of camera
constexpr Vec3 CAMERA_POSITION = ORIGIN;

struct Camera {
  float viewportW;
  float viewportH;
  float viewportD;
  Vec3 position;

  Camera(float viewportW = VIEWPORT_WIDTH, float viewportH = VIEWPORT_HEIGHT,
         float viewportD = VIEWPORT_DISTANCE,
         const Vec3 &position = CAMERA_POSITION)
      : viewportW(viewportW), viewportH(viewportH), viewportD(viewportD),
        position(position) {}

  Vec3 canvasToViewport(const Canvas &canvas, float x, float y) const {
    return Vec3(x * (this->viewportW / canvas.w),
                y * (this->viewportH / canvas.h), this->viewportD);
  }
};