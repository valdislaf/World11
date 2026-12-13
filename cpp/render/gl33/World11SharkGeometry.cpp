#include "render/gl33/World11SharkGeometry.hpp"

#include <cmath>

namespace hg::render::gl33 {
namespace {

// Pixel coordinates in the 0x1E profile. Exclude the fins from the volume.
struct Section {
  float x, top, bottom, halfBreadth;
};
constexpr Section sections[] = {
    {15, 409, 425, 9}, {20, 401, 433, 20}, {40, 388, 446, 34},
    {80, 371, 462, 48}, {120, 357, 474, 59}, {180, 338, 499, 69},
    {240, 321, 512, 76}, {300, 302, 522, 84}, {360, 285, 529, 92},
    {440, 267, 534, 103}, {520, 252, 537, 112}, {600, 240, 539, 117},
    {680, 229, 539, 120}, {740, 228, 538, 120}, {800, 230, 535, 117},
    {900, 238, 534, 112}, {1000, 249, 527, 105}, {1100, 261, 518, 95},
    {1200, 277, 505, 82}, {1300, 295, 488, 69}, {1400, 313, 479, 58},
    {1450, 320, 473, 54}, {1500, 330, 466, 48}, {1550, 338, 460, 41},
    {1600, 345, 454, 36}, {1650, 350, 443, 30}, {1700, 355, 440, 25},
    {1740, 355, 441, 19}, {1780, 355, 441, 9}, {1820, 355, 441, 2},
};

constexpr float scale = 2.0f * kSharkHalfLength / 2172.0f;
using Index = std::uint32_t;

Index vertex(ReefFishMeshData& mesh, float x, float y, float z,
             float nx, float ny, float nz, float surface) {
  const float inv = 1.0f / std::sqrt(nx * nx + ny * ny + nz * nz);
  mesh.vertices.push_back({{(1086.0f - x) * scale, (398.0f - y) * scale, z * scale},
                           {nx * inv, ny * inv, nz * inv},
                           {x / 2172.0f, y / 724.0f}, surface});
  return static_cast<Index>(mesh.vertices.size() - 1);
}

void body(ReefFishMeshData& mesh) {
  constexpr Index sides = 36;
  constexpr Index rings = sizeof(sections) / sizeof(Section);
  for (Index i = 0; i < rings; ++i) {
    const auto& q = sections[i];
    const auto& prev = sections[i == 0 ? 0 : i - 1];
    const auto& next = sections[i + 1 < rings ? i + 1 : i];
    const float radius = (q.bottom - q.top) * 0.5f;
    for (Index j = 0; j < sides; ++j) {
      const float angle = 6.2831853f * j / sides;
      const float c = std::cos(angle), s = std::sin(angle);
      const float y = q.top + radius * (1.0f - c);
      const float dy = 0.5f * ((next.top - prev.top) * (1.0f + c) +
                               (next.bottom - prev.bottom) * (1.0f - c));
      const float ny = c * q.halfBreadth, nz = s * radius;
      const float nx = (nz * s * (next.halfBreadth - prev.halfBreadth) - ny * dy) /
                       (next.x - prev.x);
      const Index a = vertex(mesh, q.x, y, q.halfBreadth * s, nx, ny, nz, 0);
      if (i == 0) continue;
      const Index b = i * sides + (j + 1) % sides;
      mesh.indices.insert(mesh.indices.end(), {a - sides, a, b, a - sides, b, b - sides});
    }
  }
  const Index nose = vertex(mesh, 11, 417, 0, 1, 0, 0, 0);
  const Index tail = vertex(mesh, 1822, 398, 0, -1, 0, 0, 0);
  constexpr Index last = (rings - 1) * sides;
  for (Index j = 0; j < sides; ++j) {
    const Index k = (j + 1) % sides;
    mesh.indices.insert(mesh.indices.end(), {nose, j, k, tail, last + k, last + j});
  }
}

// Clip each double-sided ribbon against the original PNG alpha. Subdivide
// the caudal fin so it follows the same tail joints as the narrow peduncle.
void medianFin(ReefFishMeshData& mesh, float left, float right, float top, float bottom) {
  for (float side : {-1.0f, 1.0f}) {
    for (int i = 0; i <= 16; ++i) {
      const float x = left + (right - left) * i / 16.0f;
      const Index a = vertex(mesh, x, top, 0, 0, 0, side, 1);
      vertex(mesh, x, bottom, 0, 0, 0, side, 1);
      if (i == 0) continue;
      if (side > 0) {
        mesh.indices.insert(mesh.indices.end(), {a-2, a, a+1, a-2, a+1, a-1});
      } else {
        mesh.indices.insert(mesh.indices.end(), {a-2, a+1, a, a-2, a-1, a+1});
      }
    }
  }
}

void pectorals(ReefFishMeshData& mesh) {
  // Spread the painted fin laterally from its attachment behind the gills.
  constexpr float rows[][3] = {
      {470, 526, 645}, {501, 539, 751}, {545, 571, 749}, {598, 620, 757},
      {651, 675, 780}, {690, 734, 801}, {711, 783, 799}};
  for (float side : {-1.0f, 1.0f}) {
    for (float face : {-1.0f, 1.0f}) {
      const Index start = static_cast<Index>(mesh.vertices.size());
      for (const auto& row : rows) {
        const float z = side * (83.0f + (row[0] - 470.0f) * 1.43f);
        const Index a = vertex(mesh, row[1], row[0], z, 0, face, face * side * 0.32f, 1);
        vertex(mesh, row[2], row[0], z, 0, face, face * side * 0.32f, 1);
        for (Index j : {a, a+1}) {
          mesh.vertices[j].position[1] = (-72.0f - (row[0] - 470.0f) * 0.46f) * scale;
        }
        if (a == start) continue;
        if (face * side > 0) {
          mesh.indices.insert(mesh.indices.end(), {a-2, a-1, a, a-1, a+1, a});
        } else {
          mesh.indices.insert(mesh.indices.end(), {a-2, a, a-1, a-1, a, a+1});
        }
      }
    }
  }
}

}  // namespace

ReefFishMeshData buildWorld11Shark() {
  ReefFishMeshData mesh;
  body(mesh);
  medianFin(mesh, 660, 1090, 0, 275);
  medianFin(mesh, 1450, 1640, 250, 360);
  medianFin(mesh, 1100, 1310, 470, 600);
  medianFin(mesh, 1400, 1610, 435, 545);
  medianFin(mesh, 1710, 2172, 90, 615);
  pectorals(mesh);
  return mesh;
}

}  // namespace hg::render::gl33
