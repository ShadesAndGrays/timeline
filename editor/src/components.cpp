#include "editor/components/timeline.hpp"
#include "editor/config.hpp"
#include "imgui_internal.h"
#include "runtime/runtime.hpp"
#include <algorithm>
#include <imgui.h>

using namespace timeline;

void timeline::draw_center_lines() {

  float w = (float)GetScreenWidth();
  float h = (float)GetScreenHeight();

  DrawLine(-w, 0, w, 0, color::ACC1);
  DrawLine(0, -h, 0, h, color::ACC2);
}

void anim_block(ImDrawList *draw, ImVec2 origin, float duration,
                float pixel_to_seconds) {
  draw->AddRectFilled(ImVec2(origin.x, origin.y),
                      ImVec2(origin.x + (duration * pixel_to_seconds),
                             origin.y + layout::panelHeight),
                      color::gui_color(color::FG, 20), 0.0f);
}

void cursor(ImDrawList *draw, ImVec2 origin, float time,
            float pixel_to_seconds) {
  draw->AddLine(ImVec2(origin.x + time * pixel_to_seconds, origin.y),
                ImVec2(origin.x + time * pixel_to_seconds,
                       origin.y + layout::panelHeight),
                color::gui_color(color::ACC1), layout::playheadWidth);
}

void control(TimelineState &state) {
  float height = layout::rowHeight;
  float w = (float)GetScreenWidth();
  float h = (float)GetScreenHeight() - layout::panelHeight;

  ImGui::SetNextWindowPos(ImVec2(0.0f, h - height), ImGuiCond_Always);
  ImGui::SetNextWindowSize(ImVec2(w, height), ImGuiCond_Always);
  ImGui::SetNextWindowBgAlpha(1.0f);

  ImGuiWindowFlags flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                           ImGuiWindowFlags_NoCollapse |
                           ImGuiWindowFlags_NoTitleBar;

  if (ImGui::Begin("BottomPanelControl", nullptr, flags)) {
    ImDrawList *draw = ImGui::GetWindowDrawList();
    ImVec2 origin = ImGui::GetCursorScreenPos();

    ImGui::Text("Controls");
    ImGui::SameLine();
    if (ImGui::Button((state.playing ? "Pause" : "Play"))) {
      state.playing = !state.playing;
    }
  }
  ImGui::End();
}
void bg(TimelineState &state) {

  float height = layout::panelHeight;
  float w = (float)GetScreenWidth();
  float h = (float)GetScreenHeight();

  ImGui::SetNextWindowPos(ImVec2(0.0f, h - height), ImGuiCond_Always);
  ImGui::SetNextWindowSize(ImVec2(w, height), ImGuiCond_Always);
  ImGui::SetNextWindowBgAlpha(1.0f);

  ImGuiWindowFlags flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                           ImGuiWindowFlags_NoCollapse |
                           ImGuiWindowFlags_NoTitleBar;

  if (ImGui::Begin("BottomPanel", nullptr, flags)) {
    ImDrawList *draw = ImGui::GetWindowDrawList();
    ImVec2 origin = ImGui::GetCursorScreenPos();

    anim_block(draw, origin, state.max_extent, layout::pixelsPerSecond);
    cursor(draw, origin, state.time, layout::pixelsPerSecond);
  }
  ImGui::End();
}

void timeline::draw_timeline(TimelineState &state) {

  control(state);
  bg(state);
}

void timeline::update_timeline(TimelineState &state, float delta) {
  if (state.playing) {
    state.time =
        std::clamp(state.time + delta, 0.0f, float(state.max_extent + 0.1));
    if (state.looping && state.time >= state.max_extent) {
      state.time = 0;
    }
  }
}

void timeline::refresh_state(const AnimationLibrary &lib, std::string anim_name,
                             TimelineState &state) {
  auto anim = create_instance(lib, anim_name);
  if (anim) {
    state.max_extent = anim->duration;
    state.looping = anim->loop;
  }
}
