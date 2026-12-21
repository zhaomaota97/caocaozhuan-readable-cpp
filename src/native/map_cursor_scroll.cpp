#include <caocao/native/map_cursor_scroll.hpp>

#include <caocao/native/cursor_field_refresh.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/timing_wait.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kScrollDeadline = 0x004B1B18U;
constexpr std::uintptr_t kCursorRecord = 0x004B3D08U;

void __cdecl default_select_cursor(std::int32_t value) noexcept {
  update_game_window_cursor_42b81b(value);
}

void __fastcall default_store_state(
    void* object, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  store_u32_453e81(object, value);
}

void __cdecl default_start_delay(std::int32_t value) noexcept {
  start_global_timing_delay_42c4cb(value);
}

std::uint32_t __cdecl default_interaction_code() noexcept {
  return cursor_interaction_code_42c56b();
}

std::uint32_t __fastcall default_timing_ready(
    const void* timing, void* unused_edx) noexcept {
  return wait_timing_ready_42f7f0(timing, unused_edx) ? 1U : 0U;
}

void __fastcall default_refresh_cursor(
    void* object, void* unused_edx) noexcept {
  refresh_cursor_fields_453ea8(object, unused_edx);
}

void __fastcall default_increment_record(std::uint8_t* record) noexcept {
  increment_record_byte_05_mod8(record);
}

void __fastcall default_refresh_map(
    void* object, void* unused_edx) noexcept {
  refresh_map_region_453b13(object, unused_edx);
}

constexpr MapCursorScrollDependencies kDefaultDependencies = {
    &default_select_cursor,
    &default_store_state,
    &default_start_delay,
    &default_interaction_code,
    &default_timing_ready,
    &default_refresh_cursor,
    &default_increment_record,
    &default_refresh_map,
};

MapCursorScrollDependencies dependencies = kDefaultDependencies;

}  // namespace

MapCursorScrollDependencies& map_cursor_scroll_dependencies() noexcept {
  return dependencies;
}

void reset_map_cursor_scroll_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall scroll_map_cursor_455cb2(
    void* object, void* unused_edx) noexcept {
  auto& hooks = map_cursor_scroll_dependencies();
  auto cursor = std::uint8_t{10};
  hooks.select_cursor_42b81b(cursor);
  hooks.store_state_453e81(object, nullptr, 1U);
  hooks.start_delay_42c4cb(4);

  for (;;) {
    if (hooks.interaction_code_42c56b() != 0U) break;
    if (hooks.timing_ready_42f7f0(
            reinterpret_cast<const void*>(kScrollDeadline), nullptr) == 0U) {
      continue;
    }

    cursor = static_cast<std::uint8_t>(cursor ^ 1U);
    hooks.select_cursor_42b81b(cursor);
    hooks.refresh_cursor_453ea8(object, nullptr);
    hooks.increment_record_05_406730(
        reinterpret_cast<std::uint8_t*>(kCursorRecord));
    hooks.refresh_map_453b13(object, unused_edx);
    hooks.start_delay_42c4cb(4);
  }

  hooks.store_state_453e81(object, nullptr, 0U);
  hooks.select_cursor_42b81b(0);
}

}  // namespace caocao::native
