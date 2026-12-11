#pragma once
#include "core/canvas.h"
#include "core/vec3.h"

struct Camera {
  float viewportW = 1.0f;
  float viewportH = 1.0f;
  float viewportD = 1.0f;

  Vec3 canvasToViewport(const Canvas &canvas, float x, float y) const {
    return Vec3(x * (this->viewportW / canvas.w),
                y * (this->viewportH / canvas.h), this->viewportD);
  }
};