#pragma once

// IWYU pragma: begin_exports
#include "runtime/binding.hpp"
#include "runtime/json.hpp"
// IWYU pragma: end_exports

#include "core/core.hpp"
#include <optional>
#include <string>

namespace timeline {

struct AnimationInstance {
  const AnimationLibrary *lib;

  std::string name;
  float duration = 0.0f;
  bool loop = true;

  float playing = false;
  float play_time = 0.0;

  const Animation &get_animation();
};

std::optional<AnimationInstance> create_instance(const AnimationLibrary &lib,
                                                 std::string animation_name);

Value sample(AnimationInstance anim, std::string track_name);
void progress(AnimationInstance &anim, float dt);

} // namespace timeline
