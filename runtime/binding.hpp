#pragma once
#include <array>
#include <cstdint>
#include <string_view>
#include <unordered_map>

namespace timeline {

using Value = std::array<float, 4>;
using ApplyFn = void (*)(void *owner, const Value);

struct TypedSchema {
  std::unordered_map<std::string_view, ApplyFn> properties;
};

template <typename Owner, typename Member0>
decltype(auto) follow_members(Owner &owner, Member0 m0) {
  return std::invoke(m0, owner);
}

template <typename Owner, typename Member0, typename... Rest>
decltype(auto) follow_members(Owner &owner, Member0 m0, Rest... rest) {
  return follow_members(std::invoke(m0, owner), rest...);
}

template <typename T> void store_value(float &dst, const Value &value);

template <> inline void store_value<float>(float &dst, const Value &value) {
  dst = value[0];
}

template <> inline void store_value<int32_t>(float &dst, const Value &value) {
  dst = int32_t(value[0]);
}

template <typename Root, auto... Chain>
void apply_chain(void *raw, const Value &v) {
  auto &root = *static_cast<Root *>(raw);
  auto &leaf = follow_members(root, Chain...);
  store_value(leaf, v);
}

struct PropertyBinding {
  void *ctx = nullptr;
  void *(*find)(void *ctx) = nullptr;
  void (*apply)(void *target, const Value &value) = nullptr;

  void write(const Value &value) const {
    if (!find || !apply)
      return;

    auto target = find(ctx);
    if (target && apply) {
      apply(target, value);
    }
  }
};

} // namespace timeline
