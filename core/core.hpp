#pragma once

#include <array>
#include <vector>

namespace timeline {

inline const char *version() { return "0.0.0"; }



enum Transtion {
  CONSTANT,
  LINEAR,
};

enum TrackKind { INT, FLOAT, VEC2, VEC3, VEC4 };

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
  Transtion trans = Transtion::LINEAR;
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
  std::vector<Animation> animations;
};

} // namespace timeline
