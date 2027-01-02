#include "rasterizer/clipping.h"
#include "core/mat4.h"
#include "core/vec3.h"
#include "core/vec4.h"
#include "rasterizer/instance.h"
#include "rasterizer/mesh.h"

#include <optional>
#include <vector>

BSCPInfo sphereIsWithinClippingPlane(const ClippingPlane &plane,
                                     const Vec3 &centre, float radius) {
  float d = plane.signedDistance(centre);
  if (d >= 0) {
    if (d >= radius) {
      return INSIDE;
    } else {
      return PARTIAL;
    }
  } else {
    if (d <= -radius) {
      return OUTSIDE;
    } else {
      return PARTIAL;
    }
  }
}

CameraSpaceGeometry
clipInstanceAgainstPlane(const ClippingPlane &plane,
                         const CameraSpaceGeometry &cameraSpaceGeometry) {
  // build new CameraSpaceGeometry from scratch
  CameraSpaceGeometry result;

  // test each tri against this plane
  for (const IndexedTri &t : cameraSpaceGeometry.tris) {
    // test all 3 vertices
    Vec3 v0 = cameraSpaceGeometry.vertices.at(t.v0);
    Vec3 v1 = cameraSpaceGeometry.vertices.at(t.v1);
    Vec3 v2 = cameraSpaceGeometry.vertices.at(t.v2);
    float d0 = plane.signedDistance(v0);
    float d1 = plane.signedDistance(v1);
    float d2 = plane.signedDistance(v2);

    // CASE 1: all 3 vertices inside, add this tri
    if (d0 >= 0 && d1 >= 0 && d2 >= 0) {
      result.vertices.insert(result.vertices.end(), {v0, v1, v2});
      int n = result.vertices.size();
      result.tris.push_back({n - 3, n - 2, n - 1, t.color});

      // CASE 2: all 3 vertices outside, don't add this tri
    } else if (d0 < 0 && d1 < 0 && d2 < 0) {

      // CASE 3: 1 inside, 2 outside (3 choose 1 = 3 subcases)
    } else if (d0 >= 0 && d1 < 0 && d2 < 0) {
      // only v0 inside, find the 2 new intersection points
      Vec3 v1_new = plane.intersectionWithLine(v0, v1);
      Vec3 v2_new = plane.intersectionWithLine(v0, v2);
      result.vertices.insert(result.vertices.end(), {v0, v1_new, v2_new});
      int n = result.vertices.size();
      // tri v0,v1_new,v2_new
      result.tris.push_back({n - 3, n - 2, n - 1, t.color});
    } else if (d0 < 0 && d1 >= 0 && d2 < 0) {
      // only v1 inside, find the 2 new intersection points
      Vec3 v0_new = plane.intersectionWithLine(v1, v0);
      Vec3 v2_new = plane.intersectionWithLine(v1, v2);
      result.vertices.insert(result.vertices.end(), {v0_new, v1, v2_new});
      int n = result.vertices.size();
      // tri v0_new,v1,v2_new
      result.tris.push_back({n - 3, n - 2, n - 1, t.color});
    } else if (d0 < 0 && d1 < 0 && d2 >= 0) {
      // only v2 inside, find the 2 new intersection points
      Vec3 v0_new = plane.intersectionWithLine(v2, v0);
      Vec3 v1_new = plane.intersectionWithLine(v2, v1);
      result.vertices.insert(result.vertices.end(), {v0_new, v1_new, v2});
      int n = result.vertices.size();
      // tri v1_new,v2,v0_new
      result.tris.push_back({n - 2, n - 1, n - 3, t.color});

      // CASE 4: 2 inside, 1 outside (3 choose 2 = 3 subcases)
    } else if (d0 >= 0 && d1 >= 0 && d2 < 0) {
      // only v0 and v1 inside, tri -> 2 new tris
      Vec3 v0_new = plane.intersectionWithLine(v0, v2);
      Vec3 v1_new = plane.intersectionWithLine(v1, v2);
      result.vertices.insert(result.vertices.end(), {v0, v0_new, v1, v1_new});
      int n = result.vertices.size();
      // tri v0,v1,v0_new,
      result.tris.push_back({n - 4, n - 2, n - 3, t.color});
      // tri v0_new,v1,v1_new
      result.tris.push_back({n - 3, n - 2, n - 1, t.color});
    } else if (d0 >= 0 && d1 < 0 && d2 >= 0) {
      // only v0 and v2 inside, tri -> 2 new tris
      Vec3 v2_new = plane.intersectionWithLine(v2, v1);
      Vec3 v0_new = plane.intersectionWithLine(v0, v1);
      result.vertices.insert(result.vertices.end(), {v2, v2_new, v0, v0_new});
      int n = result.vertices.size();
      // tri v2,v0,v2_new
      result.tris.push_back({n - 4, n - 2, n - 3, t.color});
      // tri v2_new,v0,v0_new
      result.tris.push_back({n - 3, n - 2, n - 1, t.color});
    } else {
      // only v1 and v2 inside, tri -> 2 new tris
      Vec3 v1_new = plane.intersectionWithLine(v1, v0);
      Vec3 v2_new = plane.intersectionWithLine(v2, v0);
      result.vertices.insert(result.vertices.end(), {v1, v1_new, v2, v2_new});
      int n = result.vertices.size();
      // tri v1,v2,v1_new,
      result.tris.push_back({n - 4, n - 2, n - 3, t.color});
      // tri v1_new,v2,v2_new
      result.tris.push_back({n - 3, n - 2, n - 1, t.color});
    }
  }

  return result;
}

std::optional<CameraSpaceGeometry>
clipInstance(const Instance &instance, const std::vector<ClippingPlane> &planes,
             const Mat4 &cameraModelMatrix) {
  // convert bs to camera space
  const BoundingSphere &bs = instance.mesh->boundingSphere;
  Vec3 centre = (cameraModelMatrix * Vec4(bs.centre, 1.0f)).toVec3();
  float radius = instance.getMaxScaleFactor() * bs.radius;

  // test against all planes at the bs level first
  // collect only the clipping planes which the BS intersects
  std::vector<ClippingPlane> intersectingPlanes;
  for (const ClippingPlane &plane : planes) {
    BSCPInfo BSCPstatus = sphereIsWithinClippingPlane(plane, centre, radius);
    if (BSCPstatus == OUTSIDE) {
      // if outside any of the planes, it is fully outside the frustum
      return std::nullopt;
    }
    if (BSCPstatus == PARTIAL) {
      intersectingPlanes.push_back(plane);
    }
  }

  // convert instance vertices to camera space (instance indexed tris remain the
  // same)
  std::vector<Vec3> cameraSpaceVertices;
  cameraSpaceVertices.reserve(instance.mesh->vertices.size());
  for (const Vec3 &v : instance.mesh->vertices) {
    cameraSpaceVertices.push_back((cameraModelMatrix * Vec4(v, 1.0f)).toVec3());
  }

  CameraSpaceGeometry cameraSpaceGeometry{cameraSpaceVertices,
                                          instance.mesh->tris};

  // BS is fully inside frustum (0 intersecting planes and not fully outside
  // any of the planes)
  if (intersectingPlanes.size() == 0) {
    // return entire unclipped camera space geometry
    return cameraSpaceGeometry;
  }

  // test against all intersecting planes at the tri level
  for (const ClippingPlane &plane : intersectingPlanes) {
    cameraSpaceGeometry = clipInstanceAgainstPlane(plane, cameraSpaceGeometry);
  }
  return cameraSpaceGeometry;
}