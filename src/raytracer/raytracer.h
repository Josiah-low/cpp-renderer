#pragma once

#include "core/color.h"
#include "core/vec3.h"
#include "raytracer/sphere.h"
#include "scene.h"
#include <utility>

// max number of ray bounces after initial hit with object
inline constexpr int RECURSION_MAX_DEPTH = 3;

// tMin value to use in traceRay() for camera rays. Multiplied by
// camera-to-pixel vector. The ray reaches z = viewportD at t = 1, which is the
// plane the pixel sits on. Not a world-unit distance, unlike the shadow and
// reflection rays' tMins. Only correct when D = camera-to-pixel direction
// vector unnormalized.
inline constexpr float CAMERA_RAY_T_MIN = 1.0f;

/**
 * Solves a quadratic equation in the form of ax^2 + bx + c = 0.
 *
 * Returns pair<float, float> containing the roots. [INF, INF] if no real roots,
 * [root, root] if 1 real root, and [smaller root, larger root]  if 2 real
 * roots.
 */
std::pair<float, float> solveQuadratic(float a, float b, float c);

// returns the color of the closest point seen along the ray (with start = O and
// direction vector = D), within [tMin, tMax]. recursionDepth decreases until 0
// means no more bounces. tMin and tMax are only in world-units when D is a unit
// vector,
Color traceRay(const Scene &scene, const Vec3 &O, const Vec3 &D, float tMin,
               float tMax, int recursionDepth);

// Finds the closest sphere hit by the ray O + t * D with t in [tMin, tMax).
// Returns {pointer to that sphere, t}, or {nullptr, INFINITY} if nothing is
// hit.
//
// tMin and tMax are distances in world units ONLY if D is a unit vector, as for
// shadow rays and reflected rays. Camera rays are not unit length, so for them
// t = 1 is the viewport plane instead.
std::pair<const Sphere *, float> closestIntersection(const Scene &scene,
                                                     const Vec3 &O,
                                                     const Vec3 &D, float tMin,
                                                     float tMax);

// does basically the same thing as closestIntersection() but returns bool which
// is true if the ray intersects ANY surface and false otherwise. Similar
// computation as closestIntersection() but returns immediately upon finding an
// intersection that's within range.
bool hasIntersection(const Scene &scene, const Vec3 &O, const Vec3 &D,
                     float tMin, float tMax);