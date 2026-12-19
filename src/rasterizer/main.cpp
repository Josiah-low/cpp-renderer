#include "../core/color.h"
#include "core/canvas.h"
#include "rasterizer.h"
#include "rasterizer/tri2D.h"

#include <cmath>
#include <cstdlib>
#include <iostream>

int main() {
  std::cout << "Running rasterizer" << std::endl;

  // Canvas canvas(1024, 1024);
  Canvas canvas(450, 450);

  Color red(220, 50, 50);
  Color green(50, 180, 80);
  Color blue(60, 90, 220);
  Color black(0, 0, 0);

  Tri2D triRed(-420, -300, 60, -380, -150, 200);
  Tri2D triGreen(-100, -330, 430, -250, 180, 350);
  Tri2D triBlue(-300, 100, 350, 60, -20, 440);

  drawTri2DShaded(canvas, triRed, red);
  drawTri2DShaded(canvas, triGreen, green);
  drawTri2DShaded(canvas, triBlue, blue);

  drawTri2DWireframe(canvas, triRed, black);
  drawTri2DWireframe(canvas, triGreen, black);
  drawTri2DWireframe(canvas, triBlue, black);

  canvas.save("testing.ppm");
}
