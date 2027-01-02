#pragma once

#include "core/mat4.h"
#include "core/vec3.h"
#include "rasterizer/instance.h"
#include "rasterizer/mesh.h"

#include <memory>
#include <vector>

struct RasterizerScene {
  std::vector<Instance> instances;

  RasterizerScene(const std::vector<Instance> &instances)
      : instances(instances) {}
};

inline RasterizerScene buildDemoRasterizerScene() {
  std::vector<Instance> instances;

  Vec3 red(0.86f, 0.20f, 0.20f);
  Vec3 green(0.20f, 0.71f, 0.31f);
  Vec3 blue(0.24f, 0.35f, 0.86f);
  Vec3 orange(0.95f, 0.55f, 0.10f);

  // unit cube with centre at origin
  std::shared_ptr<const Mesh> cube =
      std::make_shared<const Mesh>(Mesh{{{-1, -1, -1},
                                         {1, -1, -1},
                                         {1, -1, 1},
                                         {-1, -1, 1},
                                         {-1, 1, -1},
                                         {1, 1, -1},
                                         {1, 1, 1},
                                         {-1, 1, 1}},
                                        {{0, 1, 2, blue},
                                         {2, 3, 0, blue},
                                         {0, 1, 5, green},
                                         {5, 4, 0, green},
                                         {1, 2, 6, red},
                                         {6, 5, 1, red},
                                         {2, 3, 7, green},
                                         {7, 6, 2, green},
                                         {3, 0, 4, red},
                                         {4, 7, 3, red},
                                         {4, 5, 6, blue},
                                         {6, 7, 4, blue}}});

  // square pyramid with base at y = -1 and tip at y = 1
  std::shared_ptr<const Mesh> pyramid = std::make_shared<const Mesh>(
      Mesh{{{-1, -1, -1}, {1, -1, -1}, {1, -1, 1}, {-1, -1, 1}, {0, 1, 0}},
           {{0, 1, 2, orange},
            {2, 3, 0, orange},
            {0, 1, 4, red},
            {1, 2, 4, green},
            {2, 3, 4, red},
            {3, 0, 4, green}}});

  // icosphere with centre at origin with radius approx 1 unit
  std::shared_ptr<const Mesh> icosphere = std::make_shared<const Mesh>(
      Mesh{{{0, 1, 0},
            {-0.5, 0.5, -1},
            {-1, 0.5, 0.2},
            {0, 0.5, 1},
            {1, 0.5, 0.2},
            {0.5, 0.5, -1},
            {0, -0.5, -1},
            {-1, -0.5, 0.2},
            {-0.5, -0.5, 1},
            {0.5, -0.5, 1},
            {1, -0.5, 0.2},
            {0, -1, 0}},
           {{0, 1, 2, blue},    {0, 3, 2, blue},   {0, 4, 3, blue},
            {0, 5, 4, blue},    {5, 0, 1, blue},   {6, 5, 1, red},
            {6, 10, 5, red},    {10, 4, 5, red},   {4, 10, 9, red},
            {4, 9, 3, red},     {3, 9, 8, red},    {3, 8, 2, red},
            {2, 8, 7, red},     {1, 2, 7, red},    {1, 7, 6, red},
            {6, 7, 11, green},  {7, 8, 11, green}, {8, 9, 11, green},
            {9, 10, 11, green}, {10, 6, 11, green}}});

  // tall cuboid in middle
  instances.emplace_back(cube, getScalingMat4(1.0f, 2.0f, 1.0f),
                         getRotationMat4(0, 1, 0, 30),
                         getTranslationMat4(0, 0, 12));

  // pyramid on left
  instances.emplace_back(pyramid, getScalingMat4(1.2f, 1.2f, 1.2f),
                         getRotationMat4(0, 1, 0, 20),
                         getTranslationMat4(-2.8f, -0.5f, 10));

  // smaller pyramid on right
  instances.emplace_back(pyramid, getScalingMat4(0.8f, 0.8f, 0.8f),
                         getRotationMat4(0, 1, 0, -25),
                         getTranslationMat4(4.5f, 2.5f, 16));

  // small rotated cube on right
  instances.emplace_back(cube, getScalingMat4(0.8f, 0.8f, 0.8f),
                         getRotationMat4(1, 1, 0, 35),
                         getTranslationMat4(2.6f, 0.8f, 10));

  // low flat slab
  instances.emplace_back(cube, getScalingMat4(2.5f, 0.15f, 1.5f),
                         IDENTITY_MAT_4, getTranslationMat4(0, -2.2f, 8));

  // small cube at high back left
  instances.emplace_back(cube, getScalingMat4(0.8f, 0.8f, 0.8f),
                         getRotationMat4(0, 1, 0, 45),
                         getTranslationMat4(-4.5f, 2.5f, 16));

  // icosphere at middle top
  instances.emplace_back(icosphere, getScalingMat4(0.75, 0.75, 0.75),
                         getRotationMat4(0, 0, 1, 10),
                         getTranslationMat4(0, 2, 6));

  return RasterizerScene(instances);
}

inline RasterizerScene buildEdgeClippingScene() {
  // reuse demo meshes
  const RasterizerScene demo = buildDemoRasterizerScene();
  const auto cube = demo.instances.at(0).mesh;
  const auto pyramid = demo.instances.at(1).mesh;
  const auto icosphere = demo.instances.at(6).mesh;

  std::vector<Instance> instances;
  // left
  instances.emplace_back(cube, getScalingMat4(1.5f, 1.5f, 1.5f),
                         getRotationMat4(0, 1, 0, 30),
                         getTranslationMat4(-5, 0, 10));
  // right
  instances.emplace_back(pyramid, getScalingMat4(1.8f, 1.8f, 1.8f),
                         getRotationMat4(0, 1, 0, 25),
                         getTranslationMat4(5, 0, 10));
  // top
  instances.emplace_back(icosphere, getScalingMat4(1.8f, 1.8f, 1.8f),
                         getRotationMat4(0, 0, 1, 10),
                         getTranslationMat4(0, 5, 10));
  // bottom
  instances.emplace_back(cube, getScalingMat4(1.5f, 1.5f, 1.5f),
                         getRotationMat4(1, 1, 0, 35),
                         getTranslationMat4(0, -5, 10));
  // fully inside
  instances.emplace_back(icosphere, getScalingMat4(1.2f, 1.2f, 1.2f),
                         IDENTITY_MAT_4, getTranslationMat4(0, 0, 10));
  // fully outside
  instances.emplace_back(cube, IDENTITY_MAT_4, IDENTITY_MAT_4,
                         getTranslationMat4(20, 0, 10));

  return RasterizerScene(instances);
}

inline RasterizerScene buildNearClippingScene() {
  const auto cube = buildDemoRasterizerScene().instances.at(0).mesh;

  std::vector<Instance> instances;
  instances.emplace_back(cube, getScalingMat4(0.3f, 0.3f, 0.3f), IDENTITY_MAT_4,
                         getTranslationMat4(0, 0, 1.2f));

  return RasterizerScene(instances);
}