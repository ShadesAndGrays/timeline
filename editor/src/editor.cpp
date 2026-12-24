#include "core/core.hpp"
#include "editor/components/timeline.hpp"
#include <imgui.h>
#include <rlImGui.h>
// #include "runtime/runtime.hpp"

#include <print>
#include <raylib.h>

const timeline::AnimationLibrary lib = {"0.0.0",
                                        {{"test",
                                          true,
                                          4.5f,
                                          {{"position::x",
                                            timeline::TrackKind::FLOAT,
                                            {
                                                {0.1, {0.1}},
                                                {1.0, {1.1}},
                                                {2.0, {2.0}},
                                                {3.0, {0.5}},
                                            }}}}}

};

void run() {

  SetConfigFlags(ConfigFlags::FLAG_WINDOW_RESIZABLE);
  InitWindow(1280, 720, "Timeline");
  SetTargetFPS(60);
  auto cam = Camera2D{{0}, {0}, 0, 1};

  timeline::TimelineState t_state{};
  timeline::refresh_state(lib, "test", t_state);
  // t_state.playing = true;
  rlImGuiSetup(true);

  ImGuiStyle &style = ImGui::GetStyle();
  style.WindowPadding = ImVec2(0.0f, 0.0f);

  while (!WindowShouldClose()) {
    timeline::update_timeline(t_state, GetFrameTime());

    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();

    cam.offset = {w / 2, h / 2};

    BeginDrawing();
    ClearBackground(RAYWHITE);

    BeginMode2D(cam);
    timeline::draw_center_lines();

    EndMode2D();

    rlImGuiBegin();

    timeline::draw_timeline(t_state);

    rlImGuiEnd();

    EndDrawing();
  }

  rlImGuiShutdown();
  CloseWindow();
}

int main() {
  std::println("Timeline version: {}", timeline::version());
  run();
}
