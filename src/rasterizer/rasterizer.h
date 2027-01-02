#pragma once

#include "core/camera.h"
#include "core/canvas.h"
#include "core/mat4.h"
#include "core/vec3.h"
#include "rasterizer/clipping.h"
#include "rasterizer/instance.h"
#include "rasterizer/rasterizerScene.h"
#include "rasterizer/tri2D.h"
#include "rasterizer/vertex2D.h"

#include <vector>

// returns list of linearly interpolated values (d_type) for the dependent
// variable for the range of values (float) of the independent variable. i =
// indept var, d = dept var.
template <typename d_type>
std::vector<d_type> interpolate(float i0, d_type d0, float i1, d_type d1);

// draws colored line segment between p0 and p1. don't pass points by reference,
// if not will possibly mutate the original arguments passed. And need to
// possibly mutate the arguments due to swapVec2().
void drawLine(Canvas &canvas, Vertex2D v0, Vertex2D v1, const Vec3 &color);

// draws colored wireframe (outline) of a given triangle. ignores the triangle's
// vertex colors.
void drawWireframeTriangle(Canvas &canvas, const Tri2D &tri, const Vec3 &color);

// FILL TRI (ignores vertex colors)

// draws a single-pixel wide colored horizontal line from xLeft to xRight at
// height y. helper method for fillTri()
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
// for shadeTri()
void drawInterpolatedHorizontalLine(
    Canvas &canvas, int xLeft, int xRight, int y,
    const std::vector<Vec3> &interpolatedColors);

// shades triangle given the bottom and top y values, and the lists of
// corresponding left and right colors and x values for each y value. helper
// method for drawShadedTriangle()
void shadeTri(Canvas &canvas, const std::vector<float> &xLefts,
              const std::vector<Vec3> &cLefts,
              const std::vector<float> &xRights,
              const std::vector<Vec3> &cRights, int yBottom, int yTop);

// draws a triangle with color interpolation using its vertex colors
void drawShadedTriangle(Canvas &canvas, const Tri2D &tri);

void renderWireframeInstance(Canvas &canvas, const Mat4 &canvasMatrix,
                             const Mat4 &cameraMatrix, const Instance &instance,
                             const std::vector<ClippingPlane> &clippingPlanes);

void renderWireframeScene(Canvas &canvas, const Camera &camera,
                          const RasterizerScene &rasterizerScene);

void renderInstance(Canvas &canvas, const Mat4 &canvasMatrix,
                    const Mat4 &cameraMatrix, const Instance &instance,
                    const std::vector<ClippingPlane> &clippingPlanes);

void renderScene(Canvas &canvas, const Camera &camera,
                 const RasterizerScene &rasterizerScene);