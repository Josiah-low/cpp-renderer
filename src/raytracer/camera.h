#pragma once

#include "core/canvas.h"
#include "core/vec3.h"
#include <cerrno>

// default configuration
constexpr float VIEWPORT_WIDTH = 1.0f;
constexpr float VIEWPORT_HEIGHT = 1.0f;
constexpr float VIEWPORT_DISTANCE = 1.0f;
constexpr Vec3 CAMERA_POSITION(ORIGIN);

struct Camera {
  float viewportW = VIEWPORT_WIDTH;
  float viewportH = VIEWPORT_HEIGHT;
  float viewportD = VIEWPORT_DISTANCE;
  Vec3 position = CAMERA_POSITION;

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