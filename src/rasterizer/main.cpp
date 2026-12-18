#include "../core/color.h"
#include "core/canvas.h"
#include "rasterizer.h"
#include "rasterizer/tri2D.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

int main() {
  std::cout << "Running rasterizer" << std::endl;

  Canvas canvas(500, 500);

  Color black(0, 0, 0);
  Color blue(0, 0, 255);

  //   drawLine(canvas, Vec2(25, -45), Vec2(30, 40), black);
  //   drawLine(canvas, Vec2(-30, -5), Vec2(40, 10), black);
  //   drawLine(canvas, Vec2(-30, -30), Vec2(30, 30), black);

  //   drawTri2DWireframe(canvas, Tri2D(0.0f, 0.0f, 5.0f, 5.0f, 0.0f, -10.0f),
  //  black);
  Tri2D testTri(-200, -100, 250, -250, 0.4f, 40.0f);
  drawTri2DShaded(canvas, testTri, blue);
  drawTri2DWireframe(canvas, testTri, black);
  canvas.save("testing.ppm");
}

// returns list of linearly interpolated values (floats) for the dependent
// variable for the range of values (integers) of the independent variable. i =
// indept var, d = dept var.
std::vector<float> interpolate(int i0, float d0, int i1, float d1) {
  std::vector<float> results;
  if (i0 == i1) {
    // edge case: single point
    results.push_back(d0);
  } else {
    float m = (d1 - d0) / (i1 - i0);
    float d = d0;
    for (int i = i0; i <= i1; i++) {
      results.push_back(d);
      d += m;
    }
  }
  return results;
}
