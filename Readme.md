# Timeline

A small C++23 keyframe animation library with a raylib + Dear ImGui editor.

## Features

- Animation library built from animations, tracks, and keyframes
- Track kinds: `INT`, `FLOAT`, `VEC2`, `VEC3`, `VEC4`
- Transitions: `CONSTANT`, `LINEAR`
- Runtime sampling and playback progression
- JSON load/save with `nlohmann/json` (`USE_JSON`)
- Property binding helpers for writing sampled values into game structs
- Minimal timeline editor with play/pause controls

## Layout

- `core/` — animation data model and lookup index
- `runtime/` — sampling, playback, JSON serialization, property bindings
- `editor/` — raylib/ImGui timeline editor
- `tests/` — doctest test suite
- `vendor/` — bundled raylib, Dear ImGui, rlImGui, nlohmann/json, doctest (via CMake FetchContent)

## Build

Requires CMake 3.28+ and a C++23 compiler.

```sh
cmake -S . -B build
cmake --build build
```

Targets:

- `editor` — timeline editor application
- `tests` — unit tests
- `TimelineLib` — core + runtime library

Run tests:

```sh
ctest --test-dir build --output-on-failure
```

## JSON format

```json
{
  "version": "0.0.0",
  "animations": [
    {
      "name": "test",
      "loop": true,
      "duration": 4.5,
      "tracks": [
        {
          "target": "position::x",
          "kind": "FLOAT",
          "keys": [
            { "t": 0.1, "value": [0.1, 0, 0, 0], "transition": "LINEAR" }
          ]
        }
      ]
    }
  ]
}
```

## Usage

```cpp
timeline::AnimationLibrary lib;
timeline::AnimationJsonHelper::from_json_file("save.json")
    .transform([&](auto loaded) { lib = std::move(loaded); });

auto anim = timeline::create_instance(lib, "test");
if (anim) {
  timeline::progress(*anim, delta_time);
  timeline::Value x = timeline::sample(*anim, "position::x");
}
```

## Properties

Track targets use `object::property`, for example `position::x` and `position::y`.

## License

MIT
