#include "core/camera.h"
#include "core/canvas.h"
#include "rasterizer/rasterizer.h"
#include "rasterizer/rasterizerScene.h"

#include <cmath>
#include <cstdlib>
#include <iostream>

int main() {
  std::cout << "Running rasterizer" << std::endl;

  RasterizerScene rasterizerScene = buildDemoRasterizerScene();
  Canvas canvas(1024, 1024);
  Camera camera;
  camera.setPosition(10, 2, 10);
  camera.setRotation(0, 0.966f, 0.259f, 90);

  renderScene(canvas, camera, rasterizerScene.instances);

  canvas.save("testing.ppm");
}
