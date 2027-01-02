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
  // camera.setPosition(-0.78f, 0.78f, 0.42f);
  camera.setPosition(0, 0, -1);
  // camera.setRotation(1, 1, 0, 54.7f);

  renderScene(canvas, camera, rasterizerScene);

  canvas.save("testing.ppm");
}
