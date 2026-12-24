#pragma once

#include "core/core.hpp"
#include <array>
#include <optional>
#include <span>
#include <string>
#include <unordered_map>

namespace timeline {

const std::unordered_map<std::string, Transtion> transition_map{
    {"CONSTANT", CONSTANT}, {"LINEAR", LINEAR}};

const std::unordered_map<std::string, TrackKind> kind_map{{"INT", INT},
                                                          {"FLOAT", FLOAT},
                                                          {"VEC2", VEC2},
                                                          {"VEC3", VEC3},
                                                          {"VEC4", VEC4}};
struct AnimationInstance {
  std::string_view name;
  bool loop = true;
  float duration = 0.0f;
  std::span<const Track> tracks;
};

std::optional<AnimationInstance> create_instance(const AnimationLibrary &lib,
                                                 std::string animation_name);

Value sample(AnimationInstance anim, std::string track_name, float time);

struct KeyData {
  float t;
  std::array<float, 4> value;
  std::string transition;
};

struct TrackData {
  std::string target;
  std::string kind;
  std::vector<KeyData> keys;
};

struct AnimationData {
  std::string name;
  bool loop;
  float duration = 0.0f;
  std::vector<TrackData> tracks;
};

struct AnimationLibraryData {
  std::string version;
  std::vector<AnimationData> animations;

  AnimationLibrary use() {
    AnimationLibrary lib{};
    for (const auto &anim : animations) {
      std::vector<Track> tracks;
      for (const auto &track : anim.tracks) {
        std::vector<Key> keys;
        for (const auto &key : track.keys) {

          keys.emplace_back(key.t, Value{key.value},
                            transition_map.at(key.transition));
        }

        tracks.emplace_back(track.target, kind_map.at(track.kind), keys);
      }

      lib.animations.emplace_back(anim.name, anim.loop, anim.duration, tracks);
    }

    return lib;
  }

  static AnimationLibraryData extract(const AnimationLibrary &lib) {
    AnimationLibraryData data{};

    for (const auto &anim : lib.animations) {
      std::vector<TrackData> tracks;
      for (const auto &track : anim.tracks) {
        std::vector<KeyData> keys;
        for (const Key &key : track.keys) {

          auto it = std::find_if(transition_map.begin(), transition_map.end(),
                                 [target = key.trans](const auto &pair) {
                                   return pair.second == target;
                                 });
          if (it != transition_map.end()) {
            continue;
          }

          keys.emplace_back(key.t, key.value.v, it->first);
        }

        auto it = std::find_if(kind_map.begin(), kind_map.end(),
                               [target = track.kind](const auto &pair) {
                                 return pair.second == target;
                               });
        if (it != kind_map.end()) {
          continue;
        }

        tracks.emplace_back(track.target, it->first, keys);
      }

      data.animations.emplace_back(anim.name, anim.loop, anim.duration, tracks);
    }

    return data;
  }
};

} // namespace timeline
