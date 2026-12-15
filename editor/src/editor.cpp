#include "core/core.hpp"
#include "editor/components/timeline.hpp"
#include <imgui.h>
#include <rlImGui.h>
// #include "runtime/runtime.hpp"

#include <print>
#include <raylib.h>

void run() {

  SetConfigFlags(ConfigFlags::FLAG_WINDOW_RESIZABLE);
  InitWindow(1280, 720, "Timeline");
  SetTargetFPS(60);
  auto cam = Camera2D{{0}, {0}, 0, 1};

  timeline::TimelineState t_state{};
  t_state.playing = true;
  t_state.max_extent = 4.0f;
  t_state.looping = true;
  rlImGuiSetup(true);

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
