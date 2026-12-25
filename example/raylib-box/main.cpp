// Not working yet implemented in the repo total but if you know raylib. You can get this working on your machine. Lol
#include "core/core.hpp"
#include "runtime/binding.hpp"
#include "runtime/runtime.hpp"
#include <print>
#include <raylib.h>
#include <timeline.hpp>
#include <unordered_map>

struct AnimationComponent;

struct Player {

  Vector2 position{0, 0};
  Vector2 size = {100, 100};
  float rotation = 0;
  AnimationComponent *animation_component;

  void update(float dt);

  void draw() { DrawRectangleV(position, size, RED); }
};

// Just for example. Could be World or some other Global context
struct LocatePlayerContext {
  Player *player;
};

void *find_player(void *raw_ctx) {
  auto *ctx = static_cast<LocatePlayerContext *>(raw_ctx);
  return ctx->player;
}

class AnimationComponent {
  timeline::AnimationInstance m_instance;
  std::unordered_map<std::string, timeline::PropertyBinding> bindings;

public:
  AnimationComponent(Player &player) {

    // apply chain strucutre (Owner object, First level property, Second Level,
    // Third..., ) binding tells the runtime how to find the variable
    // essentially
    bindings["position/x"] = timeline::PropertyBinding{
        new LocatePlayerContext{&player}, find_player,
        timeline::apply_chain<Player, &Player::position, &Vector2::x>};

    bindings["position/y"] = timeline::PropertyBinding{
        new LocatePlayerContext{&player}, find_player,
        timeline::apply_chain<Player, &Player::position, &Vector2::y>};
  }

  void play() { m_instance.playing = true; }

  void set_instance(timeline::AnimationInstance instance) {
    m_instance = instance;
  }

  void update(float dt) {
    if (m_instance.playing) {
      timeline::progress(m_instance, dt);
      auto &tracks = m_instance.get_animation().tracks;

      // Here we can manually sample the value and write to properties we
      // binded. Using a for loop on all the animation tracks plays the entire
      // animation

      for (auto &track : tracks) {
        // std::println("t: {}, {}", m_instance.play_time,
        //              timeline::sample(m_instance, track.target).v);
        bindings[track.target].write(
            timeline::sample(m_instance, track.target));
      }
    }
  }
};

void Player::update(float dt) { animation_component->update(dt); }

int main(int argc, char **argv) {
  Player player;

  // it is possible to do up to to vec 2, vec 3 and vec 4 but this is the most
  // practical example
  timeline::Track t1{

      .target = "position/y",
      .kind = timeline::TrackKind::FLOAT,
      .keys = {
          timeline::Key{0.0f, {0.0f}, timeline::LINEAR},
          timeline::Key{1.0f, {0.0f}, timeline::LINEAR},
          timeline::Key{2.0f, {700.0f}, timeline::LINEAR},
          timeline::Key{3.0f, {700.0f}, timeline::LINEAR},
          timeline::Key{4.0f, {0.0f}, timeline::CONSTANT},
      }};

  timeline::Track t2{

      .target = "position/x",
      .kind = timeline::TrackKind::FLOAT,
      .keys = {
          timeline::Key{0.0f, {0.0f}, timeline::LINEAR},
          timeline::Key{1.0f, {700.0f}, timeline::LINEAR},
          timeline::Key{2.0f, {700.0f}, timeline::LINEAR},
          timeline::Key{3.0f, {000.0f}, timeline::LINEAR},
          timeline::Key{4.0f, {000.0f}, timeline::CONSTANT},
      }};

  timeline::AnimationLibrary lib{
      .animations = {timeline::Animation{
          .name = "down", .loop = true, .duration = 4.0f, .tracks = {t1, t2}}

      }

  };
  // This is very important as we use this update the internal name index
  // allowing us to find the animation by name. Ideally we shouldn't be building
  // the animation manually by hand'
  lib.rebuild_index();

  player.animation_component = new AnimationComponent(player); // Not so pretty

  auto instance = timeline::create_instance(lib, "down");
  if (!instance) {
    std::println("Failed to get instance");
    return -1;
  }
  player.animation_component->set_instance(instance.value());
  player.animation_component->play();

  InitWindow(800, 800, "Anim Test");

  while (!WindowShouldClose()) {
    player.update(GetFrameTime());
    BeginDrawing();
    ClearBackground(RAYWHITE);
    player.draw();
    EndDrawing();
  }

  return 0;
}
