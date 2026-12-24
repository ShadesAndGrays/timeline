#include "core/core.hpp"
#include <format>

using namespace timeline;

void timeline::AnimationLibrary::rebuild_index() {
  name_to_index.clear();
  name_to_index.reserve(animations.size());
  for (size_t i = 0; i < animations.size(); i++) {
    name_to_index[animations[i].name] = i;
  }
}
std::string timeline::AnimationLibrary::debug_view() {

  std::string result = std::format("Version: {}\n", version);
  for (auto &anim : animations) {
    result += std::format("{}:\n", anim.name);
    for (auto &track : anim.tracks) {
      result += std::format("\t Kind: {}\n", kind_to_string(track.kind));
      result += std::format("\t Target: {}\n", track.target);
      for (auto &key : track.keys) {
        result += std::format("\t\t ({} {},{})\n", key.t, key.value.v,
                              transition_to_string(key.transition));
      }
    }
  }
  return result;
}
