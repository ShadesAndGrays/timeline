#include "runtime/runtime.hpp"
#include "core/core.hpp"
#include <algorithm>
#include <cmath>
#include <optional>
#include <print>

using namespace timeline;

float safe_div_float(float numerator, float denominator,
                     float fallback = 0.0f) {
  if (denominator == 0.0f || !std::isfinite(denominator)) {
    return fallback;
  }
  return numerator / denominator;
}

Value fn_linear_sample(Value a, Value b, float dt) {
  Value c{};
  for (auto i = 0; i < c.v.size(); i++) {
    c[i] = a[i] * (1.0f - dt) + b[i] * dt;
  }

  return c;
}

Value fn_constant(Value a, Value b, float dt) {
  if (dt <= 1.0f) {
    return a;
  } else {
    return b;
  }
}

Value fn(Value a, Value b, float dt, Transtion trans) {
  switch (trans) {
  case CONSTANT:
    return fn_constant(a, b, dt);
  case LINEAR:
    return fn_linear_sample(a, b, dt);
  }
}

Value timeline::sample(AnimationInstance anim, std::string track_name) {
  auto &track = anim.get_animation().tracks;

  for (auto &t : track) {
    if (t.target == track_name) {

      std::optional<Key> a = std::nullopt;
      std::optional<Key> b = std::nullopt;

      for (auto i = 0; i < t.keys.size(); i++) {
        auto now = t.keys[i];
        if (now.t < anim.play_time) {
          a = now;
        } else {
          b = now;
          break;
        }
      }

      if (!a && b) {
        a = b;
      } else if (a && !b) {
        b = a;
      } else if (!a && !b) {
        std::println("Failed to sample from {}", track_name);
        return Value{};
      }

      // std::println("Found key frame at a: {} b: {}", a->t, b->t);
      return fn(a->value, b->value,
                safe_div_float(anim.play_time - a->t, b->t - a->t),
                a->transition);
    }
  }

  std::println("Couldn't find track name: {}", track_name);
  return Value{};
}

std::optional<AnimationInstance>
timeline::create_instance(const AnimationLibrary &lib,
                          std::string animation_name) {

  if (lib.name_to_index.contains(animation_name)) {
    auto anim = lib.animations[lib.name_to_index.at(animation_name)];

    return AnimationInstance{
        &lib, anim.name, anim.duration, anim.loop, 0.0f,
    };
  }

  return std::nullopt;
}
const timeline::Animation &timeline::AnimationInstance::get_animation() {

  return lib->animations[lib->name_to_index.at(name)];
}
void timeline::progress(AnimationInstance &anim, float dt) {
  anim.play_time += dt;

  if (anim.loop) {
    while (anim.play_time >= anim.duration) {
      anim.play_time -= anim.duration;
    }
  }
  anim.play_time = std::clamp(anim.play_time, 0.0f, anim.duration);
}
