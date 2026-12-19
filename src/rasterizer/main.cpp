#include "core/canvas.h"
#include "core/vec3.h"
#include "rasterizer.h"
#include "rasterizer/tri2D.h"

#include <cmath>
#include <cstdlib>
#include <iostream>

int main() {
  std::cout << "Running rasterizer" << std::endl;

  Canvas canvas(1024, 1024);

  // Vec3 red(0.86f, 0.20f, 0.20f);
  // Vec3 green(0.20f, 0.71f, 0.31f);
  // Vec3 blue(0.24f, 0.35f, 0.86f);
  // Vec3 black(0.0f, 0.0f, 0.0f);

  // Tri2D triRed(-420.0f, -300.0f, 60.0f, -380.0f, -150.0f, 200.0f, black);
  // Tri2D triGreen(-100.0f, -330.0f, 430.0f, -250.0f, 180.0f, 350.0f, green);
  // Tri2D triBlue(-300.0f, 100.0f, 350.0f, 60.0f, -20.0f, 440.0f, blue);

  // drawFilledTriangle(canvas, triRed, red);
  // drawFilledTriangle(canvas, triGreen, green);
  // drawFilledTriangle(canvas, triBlue, blue);

  // drawWireframeTriangle(canvas, triGreen, black);
  // drawWireframeTriangle(canvas, triBlue, black);

  Vec3 red(1.0f, 0.0f, 0.0f);
  Vec3 green(0.0f, 1.0f, 0.0f);
  Vec3 blue(0.0f, 0.0f, 1.0f);
  Vec3 black(0.0f, 0.0f, 0.0f);

  Tri2D testTri(-420.0f, -300.0f, red, 420.0f, -380.0f, green, 0.0f, 420.0f,
                blue);
  drawShadedTriangle(canvas, testTri);
  drawWireframeTriangle(canvas, testTri, black);

  canvas.save("testing.ppm");
}
