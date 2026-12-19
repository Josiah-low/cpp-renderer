#include "../core/color.h"
#include "core/canvas.h"
#include "rasterizer.h"
#include "rasterizer/tri2D.h"

#include <cmath>
#include <cstdlib>
#include <iostream>

int main() {
  std::cout << "Running rasterizer" << std::endl;

  Canvas canvas(1024, 1024);

  Color red(220, 50, 50);
  Color green(50, 180, 80);
  Color blue(60, 90, 220);
  Color black(0, 0, 0);

  Tri2D triRed(-420, -300, 60, -380, -150, 200);
  Tri2D triGreen(-100, -330, 430, -250, 180, 350);
  Tri2D triBlue(-300, 100, 350, 60, -20, 440);

  drawFilledTriangle(canvas, triRed, red);
  drawFilledTriangle(canvas, triGreen, green);
  drawFilledTriangle(canvas, triBlue, blue);

  drawWireframeTriangle(canvas, triRed, black);
  drawWireframeTriangle(canvas, triGreen, black);
  drawWireframeTriangle(canvas, triBlue, black);

  canvas.save("testing.ppm");
}
