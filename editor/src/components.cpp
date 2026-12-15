#include "editor/components/timeline.hpp"
#include <imgui.h>

using namespace timeline;

const Color BG = {25, 25, 35, 255};
const Color FG = {247, 247, 247, 255};
const Color ACC1 = {247, 0, 0, 255};
const Color ACC2 = {0, 247, 0, 255};
const Color ACC3 = {0, 0, 247, 255};
const float PIXEL_TO_SECONDS = 128.0f;

void timeline::draw_center_lines() {
  DrawLine(-750, 0, 800, 0, ACC1);
  DrawLine(0, -600, 0, 600, ACC2);
}

Color alpha(Color c, unsigned char alpha) { return {c.r, c.g, c.b, alpha}; }

// void timeline::draw_grid() {}

void draw_duration_box(Rectangle bounds, float duration,
                       float pixel_to_seconds) {
  // bounds.width = duration * pixel_to_seconds;
  // DrawRectangleRec(bounds, alpha(FG, 50));
}

void draw_cursor(Rectangle bounds) { DrawRectangleRec(bounds, BG); }

void bg(Rectangle bounds) {

  float height = 220.0f;
  float w = (float)GetScreenWidth();
  float h = (float)GetScreenHeight();

  ImGui::SetNextWindowPos(ImVec2(0.0f, h - height), ImGuiCond_Always);
  ImGui::SetNextWindowSize(ImVec2(w, height), ImGuiCond_Always);

  ImGuiWindowFlags flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                           ImGuiWindowFlags_NoCollapse |
                           ImGuiWindowFlags_NoTitleBar;

  if (ImGui::Begin("BottomPanel", nullptr, flags)) {
    ImGui::Text("Timeline");
  }
  ImGui::End();
}

void timeline::draw_timeline(const TimelineState state, Vector2 offset) {
  auto offset_bounds = state.bounds;
  offset_bounds.x += offset.x;
  offset_bounds.y += offset.y;

  bg(offset_bounds);
  draw_duration_box(offset_bounds, state.max_extent, PIXEL_TO_SECONDS);
}

void timeline::refresh_state(const AnimationLibrary, std::string anim_name,
                             TimelineState &) {}
