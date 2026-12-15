#include "core/core.hpp"
#include "editor/components/timeline.hpp"
#include <imgui.h>
#include <rlImGui.h>
// #include "runtime/runtime.hpp"

#include <print>
#include <raylib.h>

void run() {

  SetConfigFlags(ConfigFlags::FLAG_WINDOW_MAXIMIZED |
                 ConfigFlags::FLAG_WINDOW_RESIZABLE);
  InitWindow(800, 600, "Timeline");
  SetTargetFPS(60);
  auto cam = Camera2D{{0}, {0}, 0, 1};
  cam.offset = {400, 300};

  bool showMessageBox = false;
  timeline::TimelineState t_state{};
  rlImGuiSetup(true);

  while (!WindowShouldClose()) {

    BeginDrawing();
    ClearBackground(RAYWHITE);

    BeginMode2D(cam);
    timeline::draw_center_lines();

    EndMode2D();

    rlImGuiBegin();

    timeline::draw_timeline(t_state, {0, 600});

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
