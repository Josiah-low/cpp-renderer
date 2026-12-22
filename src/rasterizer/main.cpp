#include "core/camera.h"
#include "core/canvas.h"
#include "core/vec3.h"
#include "rasterizer/tri2D.h"

#include <cmath>
#include <cstdlib>
#include <iostream>

int main() {
  std::cout << "Running rasterizer" << std::endl;

  Canvas canvas(1024, 1024);
  Camera camera;

  Vec3 red(0.86f, 0.20f, 0.20f);
  Vec3 green(0.20f, 0.71f, 0.31f);
  Vec3 blue(0.24f, 0.35f, 0.86f);
  Vec3 black(0.0f, 0.0f, 0.0f);

  canvas.save("testing.ppm");
}
