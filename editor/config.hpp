#pragma once
#include <imgui.h>
#include <raylib.h>

namespace timeline::color {

inline constexpr Color BG = {25, 25, 35, 255};
inline constexpr Color FG = {247, 247, 247, 255};
inline constexpr Color ACC1 = {247, 0, 0, 255};
inline constexpr Color ACC2 = {0, 247, 0, 255};
inline constexpr Color ACC3 = {0, 0, 247, 255};

inline constexpr Color alpha(Color c, unsigned char alpha) {
  return {c.r, c.g, c.b, alpha};
}
inline constexpr ImU32 gui_color(Color c) {
  return IM_COL32(c.r, c.g, c.b, c.a);
}
inline constexpr ImU32 gui_color(Color c, unsigned char a) {
  return IM_COL32(c.r, c.g, c.b, a);
}

} // namespace timeline::color

namespace timeline::layout {
inline constexpr float panelHeight = 220.0f;
inline constexpr float rowHeight = 24.0f;
inline constexpr float headerWidth = 160.0f;
inline constexpr float keySize = 7.0f;
inline constexpr float playheadWidth = 2.0f;
inline constexpr float pixelsPerSecond = 256.0f; // was PIXEL_TO_SECONDS

inline float x_at(float t, float originX, float pps = pixelsPerSecond) {
  return originX + t * pps;
}
} // namespace timeline::layout
