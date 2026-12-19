#pragma once

#include "core/canvas.h"
#include "core/vec2.h"
#include "core/vec3.h"
#include "rasterizer/tri2D.h"

#include <vector>

// returns list of linearly interpolated values (d_type) for the dependent
// variable for the range of values (float) of the independent variable. i =
// indept var, d = dept var.
template <typename d_type>
std::vector<d_type> interpolate(int i0, d_type d0, int i1, d_type d1);

// draws colored line segment between p0 and p1. don't pass points by reference,
// if not will possibly mutate the original arguments passed. And need to
// possibly mutate the arguments due to swapVec2().
void drawLine(Canvas &canvas, Vec2 p0, Vec2 p1, const Vec3 &color);

// draws colored wireframe (outline) of a given triangle. ignores the triangle's
// vertex colors.
void drawWireframeTriangle(Canvas &canvas, const Tri2D &tri, const Vec3 &color);

// FILL TRI (ignores vertex colors)

// draws a single-pixel wide colored horizontal line from xLeft to xRight at
// height y. helper method for fillTri2D()
void drawHorizontalLine(Canvas &canvas, int xLeft, int xRight, int y,
                        const Vec3 &color);

// fills in triangle given the bottom and top y values, and the lists of
// corresponding left and right x values for each y value. helper method for
// drawFilledTriangle()
void fillTri(Canvas &canvas, const std::vector<float> &xLefts,
               const std::vector<float> &xRights, int yBottom, int yTop,
               const Vec3 &color);

// draws a triangle filled with a solid color. ignores the triangle's vertex
// colors. helper method: fillTri2D, which uses drawHorizontalLine
void drawFilledTriangle(Canvas &canvas, const Tri2D &tri, const Vec3 &color);

// SHADE TRI (uses vertex colors)

// draws a single-pixel wide colored horizontal line from xLeft to xRight with
// interpolated colors at height y. helper method for fillTri2D() helper method
// for shadeTri2D()
void drawInterpolatedHorizontalLine(Canvas &canvas, int xLeft, int xRight,
                                    int y,
                                    std::vector<Vec3> interpolatedColors);

// shades triangle given the bottom and top y values, and the lists of
// corresponding left and right colors and x values for each y value. helper
// method for drawShadedTriangle()
void shadeTri(Canvas &canvas, const std::vector<float> &xLefts,
                const std::vector<Vec3> &cLefts,
                const std::vector<float> &xRights,
                const std::vector<Vec3> &cRights, int yBottom, int yTop);

// draws a triangle with color interpolation using its vertex colors
void drawShadedTriangle(Canvas &canvas, const Tri2D &tri);