#include "../core/color.h"
#include "../core/vec2.h"
#include "core/canvas.h"
#include "rasterizer/tri2D.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

std::vector<float> interpolate(int i0, float d0, int i1, float d1);

void drawLine(Canvas &canvas, Vec2 P0, Vec2 P1, const Color &color);

void drawTri2DWireframe(Canvas &canvas, const Tri2D &tri, const Color &color);

void drawTri2DShaded(Canvas &canvas, const Tri2D &tri, const Color &color);

int main() {
  std::cout << "Running rasterizer" << std::endl;

  Canvas canvas(2000, 2000);

  Color black(0, 0, 0);
  Color blue(0, 0, 255);

  //   drawLine(canvas, Vec2(25, -45), Vec2(30, 40), black);
  //   drawLine(canvas, Vec2(-30, -5), Vec2(40, 10), black);
  //   drawLine(canvas, Vec2(-30, -30), Vec2(30, 30), black);

  //   drawTri2DWireframe(canvas, Tri2D(0.0f, 0.0f, 5.0f, 5.0f, 0.0f, -10.0f),
  //  black);
  drawTri2DShaded(canvas,
                  Tri2D(-200.0f, -130.5f, 120.25f, 0.1341f, 0.03413f, 490.6f),
                  black);
  drawTri2DShaded(canvas, Tri2D(-600, -600, 600, -600, 300, 459 * 2), blue);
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

// don't pass points by reference, if not will possibly mutate the original
// arguments passed. And need to possibly mutate the arguments due to
// swapVec2().
void drawLine(Canvas &canvas, Vec2 P0, Vec2 P1, const Color &color) {
  if (std::abs(P1.x - P0.x) > std::abs(P1.y - P0.y)) {
    // line is more horizontal than vertical (x = indept, y = dept)
    if (P0.x > P1.x) {
      // make sure P0 is to the left of P1
      swapVec2(P0, P1);
    }
    // convert indept variable arguments (x) to int
    int x0 = std::lround(P0.x);
    int x1 = std::lround(P1.x);
    std::vector<float> ys = interpolate(x0, P0.y, x1, P1.y);
    for (int x = x0; x <= x1; x++) {
      canvas.putPixel(
          x, std::lround(ys.at(x - x0)),
          color); // make sure the y value is rounded from float to int
    }
  } else {
    // line is more vertical than horizontal
    if (P0.y > P1.y) {
      // make sure P0 is below P1
      swapVec2(P0, P1);
    }
    // convert indept variable arguments (y) to int
    int y0 = std::lround(P0.y);
    int y1 = std::lround(P1.y);
    std::vector<float> xs = interpolate(y0, P0.x, y1, P1.x);
    for (int y = y0; y <= y1; y++) {
      canvas.putPixel(
          std::lround(xs.at(y - y0)), y,
          color); // make sure the x value is rounded from float to int
    }
  }
}

void drawTri2DWireframe(Canvas &canvas, const Tri2D &tri, const Color &color) {
  drawLine(canvas, tri.P0, tri.P1, color);
  drawLine(canvas, tri.P1, tri.P2, color);
  drawLine(canvas, tri.P2, tri.P0, color);
}

// draws a single-pixel wide horizontal line from xLeft to xRight at height y
// helper method for fillTri2D()
void drawHorizontalLine(Canvas &canvas, int xLeft, int xRight, int y,
                        const Color &color) {
  for (int x = xLeft; x <= xRight; x++) {
    canvas.putPixel(x, y, color);
  }
}

// fills in triangle given the bottom and top y values, and the lists of
// corresponding left and right x values for each y value. helper method for
// drawTri2DShaded()
void fillTri2D(Canvas &canvas, const std::vector<float> &xLefts,
               const std::vector<float> &xRights, int yBottom, int yTop,
               const Color &color) {
  // for each y from bottom to top
  for (int y = yBottom; y <= yTop; y++) {
    // draw horizontal line from respective xLeft to xRight
    drawHorizontalLine(canvas, std::lround(xLefts.at(y - yBottom)),
                       std::lround(xRights.at(y - yBottom)), y, color);
  }
}

// draws a triangle filled with a given color. helper method: fillTri2D, which
// uses drawHorizontalLine
void drawTri2DShaded(Canvas &canvas, const Tri2D &tri, const Color &color) {
  Vec2 P2 = tri.P2;
  Vec2 P1 = tri.P1;
  Vec2 P0 = tri.P0;

  // sort points P2, P1, P0 in descending order of y-values correspondingly
  if (P1.y < P0.y) {
    swapVec2(P1, P0);
  }
  if (P2.y < P0.y) {
    swapVec2(P2, P0);
  }
  if (P2.y < P1.y) {
    swapVec2(P2, P1);
  }

  // convert the y floats to ints (since y is the indept variable and
  // interpolation() treats independent var arguments as ints)
  int y0 = std::lround(P0.y);
  int y1 = std::lround(P1.y);
  int y2 = std::lround(P2.y);

  // the 2 short sides combined form one 'side' (left or right) of the tri
  // one short side (P0P1)
  std::vector<float> x01 = interpolate(y0, P0.x, y1, P1.x);
  // other short side (P1P2)
  std::vector<float> x12 = interpolate(y1, P1.x, y2, P2.x);

  // the long side form the other 'side' (left or right) of the tri
  // long side (P0P2)
  std::vector<float> x02 = interpolate(y0, P0.x, y2, P2.x);

  // remove last elem (P1.x) of x01 (as it is repeated in the first elem of x12)
  x01.pop_back();

  // combine the 2 short sides
  x01.insert(x01.end(), x12.begin(), x12.end()); // now x01 = x012

  // check which 'side' is left and plot points accordingly using middle
  // horizontal line test
  int middleY = x02.size() / 2;
  if (x02.at(middleY) < x01.at(middleY)) {
    // means x02 (long side) is left side, x012 (shorter sides, combined) is
    // right side
    fillTri2D(canvas, x02, x01, y0, y2, color);
  } else {
    // vice versa
    fillTri2D(canvas, x01, x02, y0, y2, color);
  }
}