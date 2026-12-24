#pragma once

#include "core/core.hpp"
#include <optional>
#include <span>
#include <string>

namespace timeline {


struct AnimationInstance {
  std::string_view name;
  bool loop = true;
  float duration = 0.0f;
  std::span<const Track> tracks;
};

std::optional<AnimationInstance> create_instance(const AnimationLibrary &lib,
                                                 std::string animation_name);

Value sample(AnimationInstance anim, std::string track_name, float time);

} // namespace timeline
