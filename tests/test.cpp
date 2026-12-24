#include "core/core.hpp"
#include "runtime/json.hpp"
#include "runtime/runtime.hpp"

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

using namespace timeline;

AnimationLibrary get_library_intance() {

  std::vector<Key> keys = {
      {0.0, Value::from(1.0)},
      {1.0, Value::from(0.0)},
      {2.0, Value::from(1.0)},
  };

  std::vector<Track> tracks = {{"position::y", TrackKind::FLOAT, keys}};

  std::vector<Animation> animations = {{"click", false, 3.0f, tracks}};

  AnimationLibrary lib{animations};

  return lib;
}

TEST_CASE("Create Animation Instance") {
  auto lib = get_library_intance();
  auto instance = create_instance(lib, "click");
  CHECK(instance);
  CHECK(instance->name == "click");
}

TEST_CASE("Sampling animation") {

  auto lib = get_library_intance();
  auto instance = create_instance(lib, "click");
  CHECK(instance);
  CHECK(instance->name == "click");
  CHECK(instance->tracks.size() == 1);
  CHECK(instance->tracks[0].keys.size() == 3);
  CHECK(instance->tracks[0].target == "position::y");
  INFO(std::format("0: {}", instance->tracks[0].keys[0].value.v));
  INFO(std::format("1: {}", instance->tracks[0].keys[1].value.v));
  INFO(std::format("2: {}", instance->tracks[0].keys[2].value.v));

  auto sampled = timeline::sample(instance.value(), "position::y", 0)[0];
  CHECK(1.0f == doctest::Approx(sampled));
}

TEST_CASE("JSON LIB") {
  // AnimationJsonHelper::to_json({});
  auto data = AnimationJsonHelper::from_json_file("animation.json").value();

  std::println("Version: {}", data.version);
  for (auto &anim : data.animations) {
    std::println("{}:", anim.name);
    for (auto &track : anim.tracks) {
      std::println("\t Kind: {}", track.kind);
      std::println("\t Target: {}", track.target);
      for (auto &key : track.keys) {
        std::println("\t\t ({} {},{})", key.t, key.value, key.transition);
      }
    }
  }
  auto result = data.use();

  AnimationLibraryData jumping{};

  jumping.version = "1.0.0";
  TrackData td = {.target = "position:y",
                  .kind = "INT",
                  .keys =
                      {
                          KeyData{0.0f, Value::from(0).v, "CONSTANT"},
                          KeyData{0.5f, Value::from(10).v, "CONSTANT"},
                          KeyData{1.0f, Value::from(0).v, "CONSTANT"},
                      }

  };
  jumping.animations.push_back(AnimationData{
      .name = "Jumping", .loop = false, .duration = 1.0f, .tracks = {td}});

  AnimationJsonHelper::to_json_file(jumping, "jumping.json");

}
