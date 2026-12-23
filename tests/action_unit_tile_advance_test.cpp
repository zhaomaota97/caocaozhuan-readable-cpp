#include <caocao/native/action_unit_tile_advance.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <vector>

using namespace caocao::native;

namespace {

std::array<std::uint8_t, 0x24> unit{};
std::uint32_t camera_x = 0U;
std::uint32_t camera_y = 0U;
std::uint8_t neighbor_x = 6U;
std::uint8_t neighbor_y = 5U;
std::uint8_t source_occupant = 3U;
std::uint8_t destination_occupant = 0xFFU;
std::uint32_t pose = 0U;
bool physical_steps = false;
std::uint8_t step_selector = 0U;
std::vector<std::uint32_t> images{};
std::vector<std::array<std::int32_t, 5>> camera_moves{};
std::vector<std::array<std::int32_t, 2>> tiles{};
std::vector<std::array<std::int32_t, 3>> units{};
std::vector<std::array<std::int32_t, 4>> captures{};
std::vector<std::array<std::int32_t, 6>> transitions{};
std::uint32_t retain_calls = 0U;
std::uint32_t release_calls = 0U;
std::uint32_t wait_calls = 0U;
std::vector<std::array<std::uint32_t, 2>> sounds{};

void check(bool value) {
  if (!value) std::exit(1);
}

void reset_state() {
  unit.fill(0U);
  unit[4] = 1U;
  unit[6] = 5U;
  unit[7] = 5U;
  camera_x = 0U;
  camera_y = 0U;
  neighbor_x = 6U;
  neighbor_y = 5U;
  source_occupant = 3U;
  destination_occupant = 0xFFU;
  pose = 0U;
  physical_steps = false;
  step_selector = 0U;
  images.clear();
  camera_moves.clear();
  tiles.clear();
  units.clear();
  captures.clear();
  transitions.clear();
  retain_calls = 0U;
  release_calls = 0U;
  wait_calls = 0U;
  sounds.clear();
}

std::uint32_t __fastcall camera_x_field(const void*, void*) noexcept {
  return camera_x;
}
std::uint32_t __fastcall camera_y_field(const void*, void*) noexcept {
  return camera_y;
}
std::uint32_t __fastcall viewport_width(const void*, void*) noexcept {
  return 20U * 0x30U;
}
std::uint32_t __fastcall viewport_height(const void*, void*) noexcept {
  return 20U * 0x30U;
}
const std::uint8_t* __cdecl neighbor(
    const std::uint8_t*, std::uint32_t) noexcept {
  static std::array<std::uint8_t, 2> next{};
  next = {neighbor_x, neighbor_y};
  return next.data();
}
std::uint8_t __cdecl occupant(const std::uint8_t* coordinates) noexcept {
  return coordinates[0] == 5U && coordinates[1] == 5U
             ? source_occupant
             : destination_occupant;
}
std::uint32_t __cdecl unit_pose(std::uint32_t) noexcept { return pose; }
void __fastcall refresh_image(
    void*, void*, std::uint32_t requested_state) noexcept {
  images.push_back(requested_state);
}
std::uint32_t __fastcall container(
    void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept {
  return 0x00100000U;
}
void __cdecl capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t*) noexcept {
  captures.push_back({x, y, static_cast<std::int32_t>(width), height});
}
void __fastcall move_camera(
    void*, void*, std::int32_t x, std::int32_t y,
    std::uint8_t mode) noexcept {
  camera_moves.push_back({x, y, static_cast<std::int32_t>(mode), 0, 0});
}
void __fastcall set_deadline(void*, void*, std::uint32_t amount) noexcept {
  check(amount == 1U);
}
void __cdecl retain_frame() noexcept { ++retain_calls; }
void __cdecl draw_tile(std::int32_t x, std::int32_t y) noexcept {
  tiles.push_back({x, y});
}
void __cdecl draw_unit(
    std::int32_t x, std::int32_t y, std::uint32_t index) noexcept {
  units.push_back({x, y, static_cast<std::int32_t>(index)});
}
void __cdecl draw_transition(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t state) noexcept {
  transitions.push_back(
      {x, y, static_cast<std::int32_t>(width), height,
       static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(bitmap) &
                                 0x7FFFFFFFU),
       static_cast<std::int32_t>(state)});
}
void __cdecl release_frame() noexcept { ++release_calls; }
void __cdecl wait() noexcept { ++wait_calls; }
std::uint8_t __cdecl map_width() noexcept { return 30U; }
std::uint8_t __cdecl map_height() noexcept { return 30U; }
std::uint8_t __cdecl frame_step_selector() noexcept { return step_selector; }
std::uint32_t __fastcall uses_physical_steps(const void*, void*) noexcept {
  return physical_steps ? 1U : 0U;
}
std::uint32_t __fastcall action_class(const void*, void*) noexcept {
  return 4U;
}
void __cdecl play_sound(
    std::uint32_t selector, std::uint32_t packed) noexcept {
  sounds.push_back({selector, packed});
}

void install() {
  action_unit_tile_advance_dependencies() = {
      &camera_x_field,
      &camera_y_field,
      &viewport_width,
      &viewport_height,
      &neighbor,
      &occupant,
      &unit_pose,
      &refresh_image,
      &container,
      &capture,
      &move_camera,
      &set_deadline,
      &retain_frame,
      &draw_tile,
      &draw_unit,
      &draw_transition,
      &release_frame,
      &wait,
      &map_width,
      &map_height,
      &frame_step_selector,
      &uses_physical_steps,
      &action_class,
      &play_sound,
  };
}

void right_step_transition() {
  reset_state();
  advance_action_unit_tile(unit.data(), nullptr, 1U);
  check(images.size() == 1U && images[0] == 1U);
  check(camera_moves.empty());
  check(unit[0x0F] == 1U);
  check(tiles.size() == 1U && tiles[0][0] == 6 && tiles[0][1] == 5);
  check(units.size() == 1U && units[0][0] == 240 && units[0][1] == 296);
  check(captures.size() == 1U && captures[0][0] == 288 && captures[0][1] == 296);
  check(transitions.size() == 1U && transitions[0][0] == 288 &&
        transitions[0][1] == 296 && transitions[0][4] != 0);
  check(retain_calls == 1U && release_calls == 1U && wait_calls == 1U);
  check(sounds.size() == 1U && sounds[0][0] == 4U && sounds[0][1] == 0x0506U);
}

void top_edge_camera_step() {
  reset_state();
  camera_y = 10U * 0x30U;
  neighbor_x = 5U;
  neighbor_y = 4U;
  advance_action_unit_tile(unit.data(), nullptr, 0U);
  check(unit[0x0F] == 0U);
  check(camera_moves.size() == 1U && camera_moves[0][0] == 0 &&
        camera_moves[0][1] == 9 && camera_moves[0][2] == 0);
  check(tiles.size() == 1U && tiles[0][0] == 5 && tiles[0][1] == 251);
  check(sounds.size() == 1U && sounds[0][1] == 0x0405U);
}

void physical_frame_table() {
  reset_state();
  physical_steps = true;
  step_selector = 1U;
  advance_action_unit_tile(unit.data(), nullptr, 1U);
  check(retain_calls == 2U && release_calls == 2U && wait_calls == 2U);
}

}  // namespace

int main() {
  install();
  right_step_transition();
  top_edge_camera_step();
  physical_frame_table();
  reset_action_unit_tile_advance_dependencies();
}
