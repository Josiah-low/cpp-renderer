#pragma once

#include "core/camera.h"
#include "core/canvas.h"
#include "core/vec2.h"
#include "core/vec3.h"

#include <cassert>

// vertex with its attributes
struct Vertex3D {
  // position on 2D screen
  Vec3 position;
  // color defined as 3 RGB float values, each [0.0, 1.0]
  Vec3 color;

  Vertex3D(const Vec3 &position, const Vec3 &color)
      : position(position), color(color) {
    assert(color.x >= 0.0f && color.x <= 1.0f);
    assert(color.y >= 0.0f && color.y <= 1.0f);
    assert(color.z >= 0.0f && color.z <= 1.0f);
  }

  Vertex3D(float x, float y, float z, float r, float g, float b)
      : Vertex3D(Vec3(x, y, z), Vec3(r, g, b)) {}

  Vertex3D(const Vec3 &position, float r, float g, float b)
      : Vertex3D(position, Vec3(r, g, b)) {}

  Vertex3D(float x, float y, float z, const Vec3 &color)
      : Vertex3D(Vec3(x, y, z), color) {}

  // returns the coordinates of the vertex on the canvas after projection to
  // viewport then to canvas
  Vec2 projectToCanvas(const Camera &camera, const Canvas &canvas) {
    // project to viewport using x' = x * (z'/z), y' = y * (z'/z)
    // then project to canvas

    // z'/z
    float scale = camera.viewportD / this->position.z;
    return camera.viewportToCanvas(canvas, this->position.x * scale,
                                   this->position.y * scale);
  }
};