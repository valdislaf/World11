#pragma once

#include "world/World11FishTrajectory.hpp"

#include <array>
#include <cstddef>

namespace hg::world {

/// <summary>Two coordinated groups of juvenile jacks with fixed-step swimmer avoidance.</summary>
class World11Shoals final {
public:
  static constexpr std::size_t kGroupSize = 24;
  static constexpr std::size_t kCount = 2 * kGroupSize;
  using Population = std::array<World11FishState, kCount>;

  /// <summary>Advances to absolute seconds. Repeated colour and depth calls share one state.</summary>
  const Population& sample(double time, World11FishVec3 swimmer);

private:
  void reset(double time);
  void step(double time, World11FishVec3 swimmer);

  Population fish_{};
  Population visible_{};
  double lastTime_ = -1.0;
  World11FishVec3 lastSwimmer_{};
  std::int64_t tick_ = 0;
};

}  // namespace hg::world
