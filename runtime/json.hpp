#pragma once
#include <fstream>
#include <runtime/runtime.hpp>

#ifdef USE_JSON

#include <json.hpp>

namespace timeline {

using json = nlohmann::json;

class AnimationJsonHelper {

  template <typename T>
  static T get_or(const json &j, const char *ptr, const T &fallback) {
    auto p = json::json_pointer(ptr);
    return (j.contains(p) && !j[p].is_null()) ? j[p].get<T>() : fallback;
  }

  static AnimationLibrary from_json(const json &j) {
    AnimationLibrary data{};
    data.version = get_or<std::string>(j, "/version", "0.0.0");

    json animations = get_or(j, "/animations", json::array({}));
    for (const auto &anim : animations) {
      if (anim.is_object()) {
        auto name = get_or<std::string>(anim, "/name", "null");
        auto loop = get_or(anim, "/loop", false);
        auto duration = get_or(anim, "/duration", 0.1f);

        json tracks = get_or(anim, "/tracks", json::array({}));
        std::vector<Track> track_data;

        for (const auto &track : tracks) {
          auto target = get_or<std::string>(track, "/target", "null");
          auto kind = get_or<std::string>(track, "/kind", "null");
          auto keys = get_or(track, "/keys", json::array({}));

          std::vector<Key> key_data;
          for (const auto &key : keys) {

            auto t = get_or<float>(key, "/t", 0.0f);
            auto value_array = get_or(key, "/value", json::array({}));
            auto transition =
                get_or<std::string>(key, "/transition", "CONSTANT");
            std::array<float, 4> value;
            value.fill(0.0f);
            std::println("size of value array: {}", value_array.size());
            for (size_t i = 0; i < value_array.size() && i < 4; i++) {
              value[i] = value_array[i].get<float>();
            }

            key_data.emplace_back(t, Value{value},
                                  transition_map.at(transition));
          }

          track_data.emplace_back(target, kind_map.at(kind), key_data);
        }

        data.animations.emplace_back(name, loop, duration, track_data);
      }
    }

    // rebuild the name to index
    data.rebuild_index();

    return data;
  }

  static json to_json(const AnimationLibrary &data) {

    json j{};
    j["version"] = data.version;
    j["animations"] = json::array({});
    for (auto const &animation_data : data.animations) {
      json anim{};
      anim["name"] = animation_data.name;
      anim["loop"] = animation_data.loop;
      anim["duration"] = animation_data.duration;

      anim["tracks"] = json::array({});

      for (auto const &track : animation_data.tracks) {

        json track_json{};
        track_json["target"] = track.target;
        track_json["kind"] = kind_to_string(track.kind);
        track_json["keys"] = json::array({});

        for (const auto &key : track.keys) {
          json key_json{};

          key_json = {{"t", key.t},
                      {"value", key.value.v},
                      {"transition", transition_to_string(key.transition)}};

          track_json["keys"].push_back(key_json);
        }

        anim["tracks"].push_back(track_json);
      }

      j["animations"].push_back(anim);
    }

    return j;
  }

public:
  static std::optional<AnimationLibrary>
  from_json_file(std::string path = "save.json") {
    std::ifstream file(path);
    if (!file) {
      return std::nullopt;
    }
    json j = json::parse(file);
    return from_json(j);
  }

  static void to_json_file(AnimationLibrary data,
                           std::string path = "save.json") {

    std::ofstream file(path);

    if (!file) {
      return;
    }
    json j = to_json(data);
    auto result = j.dump(2);
    file.write(result.c_str(), result.size());
    file.close();
  }
};

} // namespace timeline

#endif
