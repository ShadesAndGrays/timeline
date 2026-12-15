#include "core/core.hpp"
#include "runtime/runtime.hpp"

#include <print>
#include <raygui.h>
#include <raylib.h>


void run() {

  InitWindow(800, 600, "Timeline");
  SetTargetFPS(60);

  bool showMessageBox = false;

  while (!WindowShouldClose()) {

    BeginDrawing();
    ClearBackground(RAYWHITE);
    EndDrawing();
  }

  CloseWindow();
}

int main() {
  std::println("Timeline version: {}", timeline::version());
}
