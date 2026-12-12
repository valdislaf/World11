#pragma once
#include "world/World11Seabed.hpp"
#include <array>

namespace hg::world {

/// <summary>Authored points of interest, independent of procedural decor seeds.</summary>
struct World11Landmark {
  float x;
  float z;
};
inline constexpr World11Landmark kWorld11Arch{-16.0f, -64.0f};

/// <summary>Stone centre relative to the arch floor, reef mesh scales, Z rotation in radians and tint.</summary>
struct World11ArchStone {
  float x, y, z;
  float scaleX, scaleY, scaleZ;
  float roll, tone;
};

/// <summary>Load-bearing stones shared by the colour, shadow and collision passes.</summary>
inline constexpr std::array<World11ArchStone, 13> kWorld11ArchStones{{
    // The left footing reaches down into the slope. A broken ledge projects seaward.
    {-4.48f, 0.06f, -0.08f, 2.02f, 1.01f, 1.81f,  0.08f, 0.84f},
    {-4.06f, 1.40f,  0.06f, 1.55f, 0.98f, 1.38f, -0.05f, 1.05f},
    {-3.84f, 2.56f,  0.16f, 1.36f, 0.67f, 1.52f,  0.08f, 0.92f},
    {-3.46f, 3.53f, -0.03f, 1.09f, 0.82f, 1.16f,  0.24f, 1.09f},
    // Shorter courses on the uphill side.
    { 4.38f, 0.70f,  0.12f, 1.90f, 0.87f, 1.66f, -0.02f, 0.94f},
    { 3.98f, 1.97f, -0.04f, 1.22f, 1.03f, 1.18f, -0.13f, 0.89f},
    { 3.63f, 3.12f, -0.10f, 1.40f, 0.72f, 1.40f, -0.15f, 1.13f},
    { 3.26f, 3.93f,  0.04f, 1.04f, 0.66f, 1.10f, -0.37f, 0.97f},
    // Follow the tangent of the span, with a proud central keystone.
    {-2.87f, 4.60f,  0.04f, 1.06f, 1.18f, 1.19f,  0.83f, 0.94f},
    {-1.58f, 5.57f, -0.08f, 1.17f, 1.10f, 1.12f,  0.44f, 1.12f},
    { 0.08f, 5.99f,  0.06f, 0.86f, 1.48f, 1.43f, -0.04f, 1.33f},
    { 1.67f, 5.57f,  0.10f, 1.15f, 1.06f, 1.15f, -0.41f, 1.04f},
    { 2.79f, 4.76f, -0.02f, 0.93f, 1.12f, 1.19f, -0.81f, 1.16f},
}};

inline constexpr World11Landmark kWorld11Seep{-35.0f, -62.0f};
inline constexpr World11Landmark kWorld11Colony{34.0f, -82.0f};
inline const float kWorld11ReturnPortalY = world11SeabedHeight(0.0f, -20.0f) + 2.1f;

}  // namespace hg::world
