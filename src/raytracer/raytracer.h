#pragma once
#include <utility>
#include "../core/color.h"
#include "scene.h"

/**
 * Solves a quadratic equation in the form of ax^2 + bx + c = 0.
 *
 * Returns pair<float, float> containing the roots. [INF, INF] if no real roots,
 * [root, root] if 1 real root, and [smaller root, larger root]  if 2 real
 * roots.
 */
std::pair<float, float> solveQuadratic(float a, float b, float c);

Color traceRay(const Scene &, const Vec3 &, const Vec3 &, float, float, int);

// returns pointer to closest intersecting sphere and the corresponding t value,
// given a ray and its t range. tMin and tMax are distances in world units ONLY
// if D is a unit vector
std::pair<const Sphere *, float>
closestIntersection(const Scene &, const Vec3 &, const Vec3 &, float, float);