#pragma once

#include "world/World11FishTrajectory.hpp"

#include <cmath>

namespace hg::world {

/// <summary>Blacktip patrol in ocean coordinates, sampled by both render passes at absolute seconds.</summary>
inline World11FishState world11Shark(double time) {
  // Cross the approach to the reef broadside at 8 s, then dive on the far arc.
  constexpr double omega = 0.115;
  const double a = (time - 8.0) * omega;
  const double s = std::sin(a);
  const double c = std::cos(a);
  World11FishState state;
  state.position = {static_cast<float>(12.0 * s),
                    static_cast<float>(1.0 + 1.25 * c + 0.6 * std::sin(2.0 * a)),
                    static_cast<float>(-47.0 + 10.0 * c)};
  state.velocity = {static_cast<float>(12.0 * omega * c),
                    static_cast<float>(omega * (-1.25 * s + 1.2 * std::cos(2.0 * a))),
                    static_cast<float>(-10.0 * omega * s)};
  state.tailPhase = static_cast<float>(std::fmod(4.35 * time + 0.35 * s, 6.283185307179586));
  return state;
}

}  // namespace hg::world
