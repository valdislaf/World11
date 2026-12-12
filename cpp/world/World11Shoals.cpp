#include "world/World11Shoals.hpp"
#include "world/World11Seabed.hpp"
#include "world/World11WaterSurface.hpp"

#include <algorithm>
#include <cmath>

namespace hg::world {
namespace {

using V = World11FishVec3;
constexpr double kHz = 60.0;
constexpr float kDt = 1.0f / kHz;

V operator+(V a, V b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
V operator*(V a, float k) { return {a.x * k, a.y * k, a.z * k}; }
float squared(V a) { return a.x * a.x + a.y * a.y + a.z * a.z; }

V limit(V v, float maximum) {
  const float n = squared(v);
  return n > maximum * maximum ? v * (maximum / std::sqrt(n)) : v;
}

// A loose spindle follows each patrol. Individual slots keep the school
// from collapsing to one point after a disturbance.
V slot(std::size_t index, double time) {
  const bool entry = index < World11Shoals::kGroupSize;
  const float i = static_cast<float>(index % World11Shoals::kGroupSize);
  const float angle = static_cast<float>((time - 8.0) * (entry ? 0.19 : -0.16));
  const float s = std::sin(angle), c = std::cos(angle);
  const V centre = entry ? V{7.0f * s, 3.0f + 0.8f * s, -45.0f + 5.0f * c}
                         : V{-16.0f + 6.0f * s, -0.6f + s, -53.0f - 4.0f * c};
  const float fraction = (2.0f * i + 1.0f) / World11Shoals::kGroupSize - 1.0f;
  const float radius = std::sqrt(1.0f - fraction * fraction);
  const float phase = i * 2.399963f + 0.24f * std::sin(3.0f * angle + i);
  const float along = 3.1f * fraction;
  const float across = 1.35f * radius * std::cos(phase);
  const float vertical = 0.94f * radius * std::sin(phase);
  const float turn = entry ? -s : s;
  return centre + V{along * c - across * turn, vertical, along * turn + across * c};
}

V flow(std::size_t index, double time) {
  return (slot(index, time + 0.05) - slot(index, time - 0.05)) * 10.0f;
}

}  // namespace

void World11Shoals::reset(double time) {
  for (std::size_t i = 0; i < kCount; ++i) {
    fish_[i].position = slot(i, time);
    fish_[i].velocity = flow(i, time);
    fish_[i].tailPhase = static_cast<float>(i * 2.4 + time * 12.0);
  }
}

void World11Shoals::step(double time, V swimmer) {
  const auto previous = fish_;
  for (std::size_t i = 0; i < kCount; ++i) {
    auto& fish = fish_[i];
    V separation{}, alignment{};
    int neighbours = 0;
    const auto first = i / kGroupSize * kGroupSize;
    for (std::size_t j = first; j < first + kGroupSize; ++j) {
      if (j == i) continue;
      const V offset = fish.position - previous[j].position;
      const float d2 = squared(offset);
      if (d2 > 4.0f) continue;
      alignment = alignment + (previous[j].velocity - fish.velocity);
      ++neighbours;
      if (d2 < 0.81f) {
        separation = separation + offset * (0.9f / std::sqrt(std::max(d2, 1e-6f)) - 1.0f);
      }
    }

    const V away = fish.position - swimmer;
    const float distance = std::sqrt(squared(away));
    const float alarm = std::clamp((4.0f - distance) / 3.0f, 0.0f, 1.0f);
    const V escape = distance > 0.001f ? away * (1.0f / distance) : V{0, 1, 0};
    const V target = flow(i, time) + (slot(i, time) - fish.position) * 1.25f;
    V acceleration = (target - fish.velocity) * 2.8f + separation * 12.0f;
    acceleration = acceleration + alignment * (0.85f / std::max(1, neighbours));
    acceleration = acceleration + escape * (24.0f * alarm * alarm);
    fish.velocity = limit(fish.velocity + limit(acceleration, 12.0f) * kDt, 3.8f);
    fish.position = fish.position + fish.velocity * kDt;
    auto& p = fish.position;
    const float bottom = world11SeabedHeight(p.x, p.z) + 0.65f;
    const float top = world11WaterSurfaceHeight(p.x, p.z, static_cast<float>(time)) - 0.65f;
    if (p.y < bottom || p.y > top) {
      p.y = std::clamp(p.y, bottom, top);
      fish.velocity.y = 0.0f;
    }
    fish.tailPhase += (8.0f + 4.8f * std::sqrt(squared(fish.velocity))) * kDt;
  }
}

const World11Shoals::Population& World11Shoals::sample(double time, V swimmer) {
  time = std::max(0.0, time);
  if (time == lastTime_) return visible_;
  const auto tick = static_cast<std::int64_t>(std::floor(time * kHz + 1e-6));
  // Bound catch-up after a pause or a replay seek.
  if (lastTime_ < 0.0 || time < lastTime_ || time - lastTime_ > 1.0) {
    tick_ = tick;
    reset(tick / kHz);
  }
  while (tick_ < tick) {
    const double t = ++tick_ / kHz;
    const float fraction = static_cast<float>((t - lastTime_) / (time - lastTime_));
    step(t, lastSwimmer_ + (swimmer - lastSwimmer_) * fraction);
  }
  lastTime_ = time;
  lastSwimmer_ = swimmer;
  // Render fractional ticks smoothly without feeding prediction back into steering.
  const float remainder = static_cast<float>(std::max(0.0, time - tick_ / kHz));
  visible_ = fish_;
  for (auto& fish : visible_) {
    fish.position = fish.position + fish.velocity * remainder;
    fish.tailPhase += (8.0f + 4.8f * std::sqrt(squared(fish.velocity))) * remainder;
  }
  return visible_;
}

}  // namespace hg::world
