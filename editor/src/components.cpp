#include "editor/components/timeline.hpp"
#include <algorithm>
#include <imgui.h>

using namespace timeline;

const Color BG = {25, 25, 35, 255};
const Color FG = {247, 247, 247, 255};
const Color ACC1 = {247, 0, 0, 255};
const Color ACC2 = {0, 247, 0, 255};
const Color ACC3 = {0, 0, 247, 255};
const float PIXEL_TO_SECONDS = 256.0f;

void timeline::draw_center_lines() {

  float w = (float)GetScreenWidth();
  float h = (float)GetScreenHeight();

  DrawLine(-w, 0, w, 0, ACC1);
  DrawLine(0, -h, 0, h, ACC2);
}

Color alpha(Color c, unsigned char alpha) { return {c.r, c.g, c.b, alpha}; }

void anim_block(ImDrawList *draw, ImVec2 origin, float duration,
                float pixel_to_seconds) {
  draw->AddRectFilled(
      ImVec2(origin.x, origin.y),
      ImVec2(origin.x + (duration * pixel_to_seconds), origin.y + 220),
      IM_COL32(FG.r, FG.g, FG.b, 20), 0.0f);
}

void cursor(ImDrawList *draw, ImVec2 origin, float time,
            float pixel_to_seconds) {
  draw->AddLine(ImVec2(origin.x + time * pixel_to_seconds, origin.y),
                ImVec2(origin.x + time * pixel_to_seconds, origin.y + 220.0f),
                IM_COL32(255, 80, 80, 255),
                4.0f // thickness
  );
}

void bg(const TimelineState state) {

  float height = 220.0f;
  float w = (float)GetScreenWidth();
  float h = (float)GetScreenHeight();

  ImGui::SetNextWindowPos(ImVec2(0.0f, h - height), ImGuiCond_Always);
  ImGui::SetNextWindowSize(ImVec2(w, height), ImGuiCond_Always);

  ImGuiWindowFlags flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                           ImGuiWindowFlags_NoCollapse |
                           ImGuiWindowFlags_NoTitleBar;

  if (ImGui::Begin("BottomPanel", nullptr, flags)) {
    ImDrawList *draw = ImGui::GetWindowDrawList();
    ImVec2 origin = ImGui::GetCursorScreenPos();

    anim_block(draw, origin, state.max_extent, PIXEL_TO_SECONDS);
    cursor(draw, origin, state.time, PIXEL_TO_SECONDS);
  }
  ImGui::End();
}

void timeline::draw_timeline(const TimelineState state) { bg(state); }

void timeline::update_timeline(TimelineState &state, float delta) {
  if (state.playing) {
    state.time = std::clamp(state.time + delta, 0.0f, float(state.max_extent + 0.1) );
    if (state.looping && state.time >= state.max_extent) {
        state.time = 0;
    }
  }
}

void timeline::refresh_state(const AnimationLibrary, std::string anim_name,
                             TimelineState &) {}
