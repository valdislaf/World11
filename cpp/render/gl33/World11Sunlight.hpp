#pragma once

namespace hg::render::gl33 {

// Integrate a moving field of light sheets along the visible underwater ray.
// Each harmonic has a closed form, so there is no step jitter or ray marching.
inline constexpr char kWorld11ShaftsFragment[] = R"glsl(#version 330 core
in vec2 vUv;
out vec4 fragmentColor;
uniform sampler2D uSceneDepth;
uniform sampler2D uSurfaceDepth;
uniform mat4 uView;
uniform mat4 uProjection;
uniform vec3 uCameraPosition;
uniform vec3 uLightDirection;
uniform float uTime;
uniform float uImmersion;

void main() {
  float depth = min(texture(uSceneDepth, vUv).r, texture(uSurfaceDepth, vUv).r);
  vec2 screen = (2.0 * vUv - 1.0) / vec2(uProjection[0][0], uProjection[1][1]);
  vec3 ray = transpose(mat3(uView)) * vec3(screen, -1.0);
  float viewZ = uProjection[3][2] / (2.0 * depth - 1.0 + uProjection[2][2]);
  float d = min(80.0, viewZ * length(ray));
  ray = normalize(ray);

  // Project onto a fixed horizontal plane along the same sun as the shadow map.
  vec2 slope = uLightDirection.xz / uLightDirection.y;
  vec2 origin = uCameraPosition.xz - slope * uCameraPosition.y;
  vec2 delta = ray.xz - slope * ray.y;
  const vec4 kx = vec4(0.83, 1.91, 3.67, -0.42);
  const vec4 kz = vec4(0.13, -0.28, 0.37, 0.82);
  vec4 phase = origin.x * kx + origin.y * kz +
               uTime * vec4(0.13, -0.23, 0.31, 0.09);
  vec4 rate = delta.x * kx + delta.y * kz;
  vec4 endPhase = phase + rate * d;
  const float extinction = 0.065;
  float transmission = exp(-extinction * d);
  // Integral of exp(-extinction * t) * cos(phase + rate * t), from 0 to d.
  vec4 bands = (extinction * (cos(phase) - transmission * cos(endPhase)) +
                rate * (transmission * sin(endPhase) - sin(phase))) /
               (extinction * extinction + rate * rate);
  float scatter = (1.0 - transmission) / extinction +
                  dot(bands, vec4(0.38, 0.28, 0.19, 0.15));
  float alignment = max(0.0, dot(ray, normalize(-uLightDirection)));
  // Emphasize concentrated light while leaving clear water between shafts.
  scatter *= scatter * extinction;
  float strength = uImmersion * (0.0045 + 0.006 * alignment * alignment);
  fragmentColor = vec4(vec3(0.48, 0.90, 1.0) * scatter * strength, 0.0);
}
)glsl";

inline constexpr char kWorld11PlanktonVertex[] = R"glsl(#version 330 core
layout(location = 0) in vec3 aPosition;
uniform mat4 uView;
uniform mat4 uProjection;
uniform vec3 uCameraPosition;
uniform float uTime;
uniform float uImmersion;
uniform float uWaterSurfaceY;
out vec2 vLocal;
out float vBrightness;

void main() {
  // One stable, jittered site per 2 m cell. Wrap only outside the fade radius.
  int id = gl_InstanceID;
  vec3 cell = vec3(id % 16, (id / 16) % 16, id / 256);
  vec3 seed = fract((float(id) + 1.0) * vec3(0.1031, 0.11369, 0.13787));
  seed += dot(seed, seed.yzx + 19.19);
  seed = fract((seed.xxy + seed.yzz) * seed.zyx);
  vec3 site = 2.0 * (cell + seed);
  site += vec3(0.35, 0.21, 0.26) * sin(site.zxy + vec3(0.31, 0.42, 0.23) * uTime);
  vec3 relative = mod(site - uCameraPosition + 16.0, 32.0) - 16.0;
  float d = length(relative);
  float fade = smoothstep(0.55, 2.0, d) * (1.0 - smoothstep(8.0, 15.8, d));
  fade *= smoothstep(0.0, 1.5, uWaterSurfaceY - uCameraPosition.y - relative.y);
  vBrightness = fade * uImmersion * (0.13 + 0.37 * seed.y);
  vLocal = aPosition.xy;
  vec3 eye = mat3(uView) * relative;
  eye.xy += vLocal * (0.009 + 0.021 * seed.x);
  gl_Position = uProjection * vec4(eye, 1.0);
}
)glsl";

inline constexpr char kWorld11PlanktonFragment[] = R"glsl(#version 330 core
in vec2 vLocal;
in float vBrightness;
out vec4 fragmentColor;
void main() {
  float glow = max(0.0, 1.0 - dot(vLocal, vLocal));
  fragmentColor = vec4(vec3(0.73, 1.0, 0.91) * glow * glow * vBrightness, 0.0);
}
)glsl";

}  // namespace hg::render::gl33
