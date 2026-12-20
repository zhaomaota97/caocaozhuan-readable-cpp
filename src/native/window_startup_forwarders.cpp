#include <caocao/native/window_startup_forwarders.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_object_state.hpp>

namespace caocao::native {
namespace {

void __fastcall default_play_sound_reset(
    void* state, void*, std::int32_t sound, std::int32_t restart) noexcept {
  play_sound_reset_47467a(static_cast<DirectSoundState*>(state), sound, restart);
}

void __fastcall default_copy_indexed(
    void* object, void*, std::uint32_t index, const void* source,
    std::uint32_t count) noexcept {
  copy_to_indexed_table_value_410077(object, nullptr, index, source, count);
}

void __cdecl default_capture_surface(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  capture_surface_bitmap_47e251(x, y, width, height, bitmap);
}

void __fastcall default_reset_distance(void* object, void*) noexcept {
  initialize_window_object_distance_461c20(object, nullptr);
}

constexpr WindowStartupForwarderDependencies kDefaultDependencies = {
    &default_play_sound_reset,
    &default_copy_indexed,
    &default_capture_surface,
    &default_reset_distance,
};

WindowStartupForwarderDependencies dependencies = kDefaultDependencies;

}  // namespace

WindowStartupForwarderDependencies&
window_startup_forwarder_dependencies() noexcept {
  return dependencies;
}

void reset_window_startup_forwarder_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall restart_unit_sound_403147(void* unit) noexcept {
  const auto sound = static_cast<std::int32_t>(
      static_cast<std::uint8_t*>(unit)[0x2c]) + 100;
  auto* const state = fixed_global_sound_state_4b69b0();
  window_startup_forwarder_dependencies().play_sound_reset(
      state, nullptr, sound, 1);
}

void __fastcall copy_indexed_mode5_44f840(
    void* object, void*, std::uint32_t value) noexcept {
  window_startup_forwarder_dependencies().copy_indexed(
      object, nullptr, 5U, &value, 4U);
}

void __fastcall copy_indexed_mode6_44f880(
    void* object, void*, std::uint32_t value) noexcept {
  window_startup_forwarder_dependencies().copy_indexed(
      object, nullptr, 6U, &value, 4U);
}

void __cdecl capture_surface_forward_4519e6(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  window_startup_forwarder_dependencies().capture_surface(
      x, y, width, height, bitmap);
}

void __cdecl reset_fixed_window_object_45f85f() noexcept {
  auto& hooks = window_startup_forwarder_dependencies();
  void* const object = window_object_state_dependencies().global_object(
      0x004b5f80U);
  hooks.reset_distance(object, nullptr);
}

void __cdecl reset_window_object_and_register_exit_45f850() noexcept {
  reset_fixed_window_object_45f85f();
  (void)register_exit_callback_0045F86E();
}

}  // namespace caocao::native
