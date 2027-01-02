#include "core/camera.h"
#include "core/canvas.h"
#include "core/color.h"
#include "core/mat4.h"
#include "core/vec2.h"
#include "core/vec3.h"
#include "core/vec4.h"
#include "rasterizer/clipping.h"
#include "rasterizer/instance.h"
#include "rasterizer/mesh.h"
#include "rasterizer/rasterizerScene.h"
#include "rasterizer/tri2D.h"
#include "rasterizer/vertex2D.h"

#include <cmath>
#include <cstdlib>
#include <optional>
#include <utility>
#include <vector>

template <typename d_type>
std::vector<d_type> interpolate(float i0, d_type d0, float i1, d_type d1) {
  int i0_rounded = std::lround(i0);
  int i1_rounded = std::lround(i1);
  std::vector<d_type> results;
  results.reserve(i1_rounded - i0_rounded + 1);

  if (i0_rounded == i1_rounded) {
    // edge case: single point
    results.push_back(d0);
  } else {
    d_type m = (d1 - d0) / (i1 - i0);
    // adjust initial d to account for rounding of i0
    d_type d = d0 + m * (i0_rounded - i0);
    for (int i = i0_rounded; i <= i1_rounded; i++) {
      results.push_back(d);
      d += m;
    }
  }
  return results;
}

void drawLine(Canvas &canvas, Vertex2D v0, Vertex2D v1, const Vec3 &color) {
  Vec2 p0 = v0.position;
  Vec2 p1 = v1.position;
  if (std::abs(p1.x - p0.x) > std::abs(p1.y - p0.y)) {
    // line is more horizontal than vertical (x = indept, y = dept)
    if (p0.x > p1.x) {
      // make sure p0 is to the left of p1
      swapVec2(p0, p1);
    }
    // convert indept variable arguments (x) to int
    std::vector<float> ys = interpolate<float>(p0.x, p0.y, p1.x, p1.y);
    int x0 = std::lround(p0.x);
    int x1 = std::lround(p1.x);
    for (int x = x0; x <= x1; x++) {
      canvas.putPixel(
          x, std::lround(ys.at(x - x0)),
          vec3ToColor(
              color)); // make sure the y value is rounded from float to int
    }
  } else {
    // line is more vertical than horizontal (y = indept, x = dept)
    if (p0.y > p1.y) {
      // make sure p0 is below p1
      swapVec2(p0, p1);
    }
    // convert indept variable arguments (y) to int
    std::vector<float> xs = interpolate<float>(p0.y, p0.x, p1.y, p1.x);
    int y0 = std::lround(p0.y);
    int y1 = std::lround(p1.y);
    for (int y = y0; y <= y1; y++) {
      canvas.putPixel(
          std::lround(xs.at(y - y0)), y,
          vec3ToColor(
              color)); // make sure the x value is rounded from float to int
    }
  }
}

void drawWireframeTriangle(Canvas &canvas, const Tri2D &tri,
                           const Vec3 &color) {
  drawLine(canvas, tri.v0, tri.v1, color);
  drawLine(canvas, tri.v1, tri.v2, color);
  drawLine(canvas, tri.v2, tri.v0, color);
}

// FILL TRI (ignores vertex colors)

void drawHorizontalLine(Canvas &canvas, int xLeft, int xRight, int y,
                        const Vec3 &color) {
  for (int x = xLeft; x <= xRight; x++) {
    canvas.putPixel(x, y, vec3ToColor(color));
  }
}

void fillTri(Canvas &canvas, const std::vector<float> &xLefts,
             const std::vector<float> &xRights, int yBottom, int yTop,
             const Vec3 &color) {
  // for each y from bottom to top
  for (int y = yBottom; y <= yTop; y++) {
    // draw horizontal line from respective xLeft to xRight
    drawHorizontalLine(canvas, std::lround(xLefts.at(y - yBottom)),
                       std::lround(xRights.at(y - yBottom)), y, color);
  }
}

void drawFilledTriangle(Canvas &canvas, const Tri2D &tri, const Vec3 &color) {
  Vec2 p2 = tri.v2.position;
  Vec2 p1 = tri.v1.position;
  Vec2 p0 = tri.v0.position;

  // sort points p2, p1, p0 in descending order of y-values correspondingly
  if (p1.y < p0.y) {
    swapVec2(p1, p0);
  }
  if (p2.y < p0.y) {
    swapVec2(p2, p0);
  }
  if (p2.y < p1.y) {
    swapVec2(p2, p1);
  }

  // the 2 short sides combined form one 'side' (left or right) of the tri
  // one short side (p0p1)
  std::vector<float> x01 = interpolate<float>(p0.y, p0.x, p1.y, p1.x);
  // other short side (p1p2)
  std::vector<float> x12 = interpolate<float>(p1.y, p1.x, p2.y, p2.x);
  // remove last elem (p1.x) from x01 (as it is repeated in the first elem of
  // x12)
  x01.pop_back();
  // combine the 2 short sides
  x01.insert(x01.end(), x12.begin(), x12.end()); // now x01 = x012

  // the long side form the other 'side' (left or right) of the tri
  // long side (p0p2)
  std::vector<float> x02 = interpolate<float>(p0.y, p0.x, p2.y, p2.x);

  // least [rounded p0.y] and largest [rounded p2.y] pixel y-coordinates of tri
  int yBottom = std::lround(p0.y);
  int yTop = std::lround(p2.y);

  // check which 'side' is left and plot points accordingly using
  // horizontal line test at the middle height of the triangle
  int middleY = (yTop - yBottom) / 2;
  if (x02.at(middleY) < x01.at(middleY)) {
    // means x02 (long side) is left side, x012 (shorter sides, combined) is
    // right side
    fillTri(canvas, x02, x01, yBottom, yTop, color);
  } else {
    // vice versa
    fillTri(canvas, x01, x02, yBottom, yTop, color);
  }
}

// SHADE TRI (uses vertex colors)

void drawInterpolatedHorizontalLine(
    Canvas &canvas, int xLeft, int xRight, int y,
    const std::vector<Vec3> &interpolatedColors) {
  for (int x = xLeft; x <= xRight; x++) {
    Vec3 color = interpolatedColors.at(x - xLeft);
    canvas.putPixel(x, y, vec3ToColor(color));
  }
}

void shadeTri(Canvas &canvas, const std::vector<float> &xLefts,
              const std::vector<Vec3> &cLefts,
              const std::vector<float> &xRights,
              const std::vector<Vec3> &cRights, int yBottom, int yTop) {
  // for each y from bottom to top
  for (int y = yBottom; y <= yTop; y++) {
    // draw horizontal line from respective xLeft to xRight
    float xLeft = xLefts.at(y - yBottom);
    Vec3 cLeft = cLefts.at(y - yBottom);
    float xRight = xRights.at(y - yBottom);
    Vec3 cRight = cRights.at(y - yBottom);

    // interpolate left and right colors for this y height
    std::vector<Vec3> horizontalLineColors =
        interpolate(xLeft, cLeft, xRight, cRight);

    drawInterpolatedHorizontalLine(canvas, std::lround(xLeft),
                                   std::lround(xRight), y,
                                   horizontalLineColors);
  }
}

void drawShadedTriangle(Canvas &canvas, const Tri2D &tri) {
  Vertex2D v2 = tri.v2;
  Vertex2D v1 = tri.v1;
  Vertex2D v0 = tri.v0;

  // sort vertices v2, v1, v0 in descending order of
  // y-values correspondingly
  if (v1.position.y < v0.position.y) {
    std::swap(v1, v0);
  }
  if (v2.position.y < v0.position.y) {
    std::swap(v2, v0);
  }
  if (v2.position.y < v1.position.y) {
    std::swap(v2, v1);
  }

  Vec2 p2 = v2.position;
  Vec2 p1 = v1.position;
  Vec2 p0 = v0.position;

  Vec3 c2 = v2.color;
  Vec3 c1 = v1.color;
  Vec3 c0 = v0.color;

  // the 2 short sides combined form one 'side' (left or right) of the tri
  // one short side (p0p1)
  std::vector<float> x01 = interpolate<float>(p0.y, p0.x, p1.y, p1.x);
  std::vector<Vec3> c01 = interpolate<Vec3>(p0.y, c0, p1.y, c1);
  // other short side (p1p2)
  std::vector<float> x12 = interpolate<float>(p1.y, p1.x, p2.y, p2.x);
  std::vector<Vec3> c12 = interpolate<Vec3>(p1.y, c1, p2.y, c2);
  // remove last elem (p1.x) from x01 (as it is repeated in the first elem of
  // x12)
  x01.pop_back();
  c01.pop_back();
  // combine the 2 short sides
  x01.insert(x01.end(), x12.begin(), x12.end()); // now x01 = x012
  c01.insert(c01.end(), c12.begin(), c12.end());

  // the long side form the other 'side' (left or right) of the tri
  // long side (p0p2)
  std::vector<float> x02 = interpolate<float>(p0.y, p0.x, p2.y, p2.x);
  std::vector<Vec3> c02 = interpolate<Vec3>(p0.y, c0, p2.y, c2);

  // // least [rounded p0.y] and largest [rounded p2.y] pixel y-coordinates of
  int yBottom = std::lround(p0.y);
  int yTop = std::lround(p2.y);

  // // check which 'side' is left and plot points accordingly using
  // // horizontal line test at the middle height of the triangle
  int middleY = (yTop - yBottom) / 2;
  if (x02.at(middleY) < x01.at(middleY)) {
    // means x02 (long side) is left side, x012 (shorter sides, combined) is
    // right side
    shadeTri(canvas, x02, c02, x01, c01, yBottom, yTop);
  } else {
    // vice versa
    shadeTri(canvas, x01, c01, x02, c02, yBottom, yTop);
  }
}

void renderWireframeInstance(Canvas &canvas, const Mat4 &canvasMatrix,
                             const Mat4 &cameraMatrix, const Instance &instance,
                             const std::vector<ClippingPlane> &clippingPlanes) {
  // It•Ir•Is
  Mat4 modelMatrix = instance.getModelMatrix();
  // (C_R^-1 • C_T^-1) • It•Ir•Is
  Mat4 cameraModelMatrix = cameraMatrix * modelMatrix;

  // clip instance first. Returns std::nullopt if completely outside frustum.
  // Returns a clipped CameraSpaceGeometry (ALR IN CAMERA SPACE!) otherwise.
  std::optional<CameraSpaceGeometry> clippedInstance =
      clipInstance(instance, clippingPlanes, cameraModelMatrix);
  if (clippedInstance == std::nullopt) {
    // instance is completely outside frustum, reject instance entirely
    return;
  }

  std::vector<Vec2> projected;
  projected.reserve(clippedInstance->vertices.size());

  // store list of transformed vertices projected (order of tranformation =
  // scale, rotate, translate)
  for (const Vec3 &v : clippedInstance->vertices) {
    // v is already in camera space, i.e. premultiplied by
    // C_R^-1C_T^-1•It•Ir•Is. project to canvas, simply premultiply by M•P
    Vec4 vProjected = canvasMatrix * Vec4(v, 1.0f);

    // (x, y, z, w).toVec3().toVec2() -> (x/w, y/w, z/w).toVec2() -> (x/w, y/w)
    projected.push_back(vProjected.toVec3().toVec2());
  }

  for (const IndexedTri &t : clippedInstance->tris) {
    Tri2D projectedTri = Tri2D(Vertex2D(projected.at(t.v0), t.color),
                               Vertex2D(projected.at(t.v1), t.color),
                               Vertex2D(projected.at(t.v2), t.color));
    drawWireframeTriangle(canvas, projectedTri, t.color);
  }
}

void renderWireframeScene(Canvas &canvas, const Camera &camera,
                          const RasterizerScene &rasterizerScene) {
  // M•P
  Mat4 canvasMatrix = camera.getCanvasMatrix(canvas);
  // C_R^-1 • C_T^-1
  Mat4 cameraMatrix = camera.getCameraMatrix();

  // get clipping planes to pass to renderInstance()
  std::vector<ClippingPlane> clippingPlanes = camera.getClippingPlanes();

  for (const Instance &i : rasterizerScene.instances) {
    renderWireframeInstance(canvas, canvasMatrix, cameraMatrix, i,
                            clippingPlanes);
  }
}

void renderInstance(Canvas &canvas, const Mat4 &canvasMatrix,
                    const Mat4 &cameraMatrix, const Instance &instance,
                    const std::vector<ClippingPlane> &clippingPlanes) {
  // It•Ir•Is
  Mat4 modelMatrix = instance.getModelMatrix();
  // (C_R^-1 • C_T^-1) • It•Ir•Is
  Mat4 cameraModelMatrix = cameraMatrix * modelMatrix;

  // clip instance first. Returns std::nullopt if completely outside frustum.
  // Returns a clipped CameraSpaceGeometry (ALR IN CAMERA SPACE!) otherwise.
  std::optional<CameraSpaceGeometry> clippedInstance =
      clipInstance(instance, clippingPlanes, cameraModelMatrix);
  if (clippedInstance == std::nullopt) {
    // instance is completely outside frustum, reject instance entirely
    return;
  }

  std::vector<Vec2> projected;
  projected.reserve(clippedInstance->vertices.size());

  // store list of transformed vertices projected (order of tranformation =
  // scale, rotate, translate)
  for (const Vec3 &v : clippedInstance->vertices) {
    // v is already in camera space, i.e. premultiplied by
    // C_R^-1C_T^-1•It•Ir•Is. project to canvas, simply premultiply by M•P
    Vec4 vProjected = canvasMatrix * Vec4(v, 1.0f);

    // (x, y, z, w).toVec3().toVec2() -> (x/w, y/w, z/w).toVec2() -> (x/w, y/w)
    projected.push_back(vProjected.toVec3().toVec2());
  }

  for (const IndexedTri &t : clippedInstance->tris) {
    Tri2D projectedTri = Tri2D(Vertex2D(projected.at(t.v0), t.color),
                               Vertex2D(projected.at(t.v1), t.color),
                               Vertex2D(projected.at(t.v2), t.color));
    drawFilledTriangle(canvas, projectedTri, t.color);
  }
}

void renderScene(Canvas &canvas, const Camera &camera,
                 const RasterizerScene &rasterizerScene) {
  // M•P
  Mat4 canvasMatrix = camera.getCanvasMatrix(canvas);
  // C_R^-1 • C_T^-1
  Mat4 cameraMatrix = camera.getCameraMatrix();

  // get clipping planes to pass to renderInstance()
  std::vector<ClippingPlane> clippingPlanes = camera.getClippingPlanes();

  for (const Instance &i : rasterizerScene.instances) {
    renderInstance(canvas, canvasMatrix, cameraMatrix, i, clippingPlanes);
  }
}