#pragma once

#include <array>
#include <unordered_map>
#include <vector>

namespace timeline {

inline const char *version() { return "0.0.0"; }

enum Transtion {
  CONSTANT,
  LINEAR,
};

enum TrackKind { INT, FLOAT, VEC2, VEC3, VEC4 };

const std::unordered_map<std::string, Transtion> transition_map{
    {"CONSTANT", CONSTANT}, {"LINEAR", LINEAR}};

constexpr std::string transition_to_string(Transtion t) {

  auto it = std::find_if(
      transition_map.begin(), transition_map.end(),
      [target = t](const auto &pair) { return pair.second == target; });

  return it->first;
}

const std::unordered_map<std::string, TrackKind> kind_map{{"INT", INT},
                                                          {"FLOAT", FLOAT},
                                                          {"VEC2", VEC2},
                                                          {"VEC3", VEC3},
                                                          {"VEC4", VEC4}};

constexpr std::string kind_to_string(TrackKind t) {
  auto it = std::find_if(
      kind_map.begin(), kind_map.end(),
      [target = t](const auto &pair) { return pair.second == target; });

  return it->first;
}

struct Value {
  std::array<float, 4> v = {0, 0, 0, 0};

  static Value from(float x) { return {{x, 0, 0, 0}}; }
  static Value from(float x, float y) { return {{x, y, 0, 0}}; }
  static Value from(float x, float y, float z) { return {{x, y, z, 0}}; }
  static Value from(float r, float g, float b, float a) {
    return {{r, g, b, a}};
  }

  float &operator[](int i) { return v[i]; }
  float operator[](int i) const { return v[i]; }
};

struct Key {
  float t = 0.0f;
  Value value;
  Transtion transition = Transtion::LINEAR;
};

struct Track {
  std::string target;
  TrackKind kind;
  std::vector<Key> keys;
};

struct Animation {
  std::string name;
  bool loop = true;
  float duration = 0.0f;

  std::vector<Track> tracks;
};

// Just a big book for reusing animation and creating instances
struct AnimationLibrary {
  std::string version;
  std::vector<Animation> animations;
  std::unordered_map<std::string,size_t> name_to_index;
  void rebuild_index();
  std::string debug_view();
};

} // namespace timeline
