#pragma once
#include "core/core.hpp"
#include <cstdint>
#include <optional>
#include <raylib.h>

namespace timeline {

enum ViewState : std::uint8_t {
  NONE,
  TRACK,
  KEY,
  TRACK_CURVE,
  CURVE,
};

struct TimelineState {

  std::vector<Track> tracks;
  std::optional<std::string> selected_property;
  bool playing = false;
  bool looping = false;
  float time = 0;
  float fps = 30;
  float max_extent = 1.0f; // default is 1
  bool show_inspector;
};

void draw_center_lines();
void draw_grid();
void draw_timeline(TimelineState& state);
void update_timeline(TimelineState& state, float delta);
void refresh_state(const AnimationLibrary&, std::string anim_name,
                   TimelineState &);

} // namespace timeline
