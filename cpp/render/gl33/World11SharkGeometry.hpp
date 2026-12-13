#pragma once

#include "render/gl33/World11ReefFishGeometry.hpp"

namespace hg::render::gl33 {

/// <summary>Half the length in metres of the full 0x1E texture plane.</summary>
inline constexpr float kSharkHalfLength = 1.25f;

/// <summary>Lofts the blacktip body and maps the original profile onto paired and median fins.</summary>
ReefFishMeshData buildWorld11Shark();

}  // namespace hg::render::gl33
