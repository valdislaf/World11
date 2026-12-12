#include "world/World11Shoals.hpp"
#include "world/World11Seabed.hpp"
#include "world/World11WaterSurface.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
using namespace hg::world;
using V = World11FishVec3;

void check(bool ok, const char* message) {
  if (!ok) throw std::runtime_error(message);
}

float distance(V a, V b) {
  return std::hypot(a.x - b.x, a.y - b.y, a.z - b.z);
}

float deviation(const World11Shoals::Population& a, const World11Shoals::Population& b) {
  float largest = 0.0f;
  for (std::size_t i = 0; i < a.size(); ++i) {
    largest = std::max(largest, distance(a[i].position, b[i].position));
  }
  return largest;
}

V swimmer(double time) {
  return {0.0f, 3.0f, static_cast<float>(-40.0 - (time - 8.0) * 3.0)};
}

void testShoals() {
  World11Shoals slow, fast, control;
  constexpr V farAway{100, 0, 100};
  float closest = 100.0f;
  float minimumSpacing = 100.0f;
  for (int frame = 0; frame <= 30 * 40; ++frame) {
    const double time = frame / 30.0;
    if (frame > 0) {
      for (int sub = 1; sub < 4; ++sub) {
        const double t = (frame * 4 - 4 + sub) / 120.0;
        fast.sample(t, swimmer(t));
      }
    }
    const auto& a = slow.sample(time, swimmer(time));
    const auto& b = fast.sample(time, swimmer(time));
    const auto& undisturbed = control.sample(time, farAway);
    check(deviation(a, b) < 0.001f, "Frame rate changed a path");
    check(deviation(slow.sample(time, farAway), b) < 0.001f, "Repeated draw changed state");
    if (frame == 240) check(deviation(a, undisturbed) > 1.0f, "No avoidance");
    if (frame >= 450) check(deviation(a, undisturbed) < 0.10f, "Failed to regroup");
    for (std::size_t i = 0; i < a.size(); ++i) {
      const V p = a[i].position;
      check(p.y > world11SeabedHeight(p.x, p.z) + 0.5f &&
            p.y < world11WaterSurfaceHeight(p.x, p.z, static_cast<float>(time)) - 0.5f,
            "Fish left water column");
      check(distance(a[i].velocity, {}) <= 3.801f, "Speed limit exceeded");
      closest = std::min(closest, distance(p, swimmer(time)));
      for (std::size_t j = 0; j < i; ++j) {
        minimumSpacing = std::min(minimumSpacing, distance(p, a[j].position));
      }
    }
  }
  std::cout << "Swimmer clearance " << closest << ", spacing " << minimumSpacing << '\n';
  check(closest > 0.8f, "School did not clear swimmer");
  check(minimumSpacing > 0.35f, "School collapsed");
  World11Shoals fresh;
  const auto initial = fresh.sample(0, farAway);
  const auto halfway = fresh.sample(1.0 / 120.0, farAway);
  check(deviation(initial, halfway) > 0.005f, "Substep motion froze");
  check(deviation(slow.sample(0, farAway), fresh.sample(0, farAway)) == 0, "Rewind failed");
}
}  // namespace

int main() {
  try {
    testShoals();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
