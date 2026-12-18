#pragma once

#include "core/canvas.h"
#include "core/color.h"
#include "core/vec2.h"
#include "rasterizer/tri2D.h"

#include <vector>

namespace cpp_renderer::rasterizer::internal {
// draws a single-pixel wide horizontal line from xLeft to xRight at height y
// helper method for fillTri2D()
void drawHorizontalLine(Canvas &canvas, int xLeft, int xRight, int y,
                        const Color &color);

// fills in triangle given the bottom and top y values, and the lists of
// corresponding left and right x values for each y value. helper method for
// drawTri2DShaded()
void fillTri2D(Canvas &canvas, const std::vector<float> &xLefts,
               const std::vector<float> &xRights, int yBottom, int yTop,
               const Color &color);
} // namespace cpp_renderer::rasterizer::internal

// returns list of linearly interpolated values (floats) for the dependent
// variable for the range of values (integers) of the independent variable. i =
// indept var, d = dept var.
std::vector<float> interpolate(int i0, float d0, int i1, float d1);

// draws colored line segment between p0 and p1. don't pass points by reference,
// if not will possibly mutate the original arguments passed. And need to
// possibly mutate the arguments due to swapVec2().
void drawLine(Canvas &canvas, Vec2 p0, Vec2 p1, const Color &color);

// draws colored wireframe (outline) of a given triangle
void drawTri2DWireframe(Canvas &canvas, const Tri2D &tri, const Color &color);

// draws a triangle filled with a given color. helper method: fillTri2D, which
// uses drawHorizontalLine
void drawTri2DShaded(Canvas &canvas, const Tri2D &tri, const Color &color);