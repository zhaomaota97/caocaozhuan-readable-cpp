#include <caocao/native/palette_transition.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/palette_blend.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_transition.hpp>
#include <caocao/native/window_state.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstddef>

namespace caocao::native {
namespace {

constexpr std::int32_t kFirstPaletteIndex = 10;
constexpr std::uint32_t kPaletteIndexCount = 0xecU;

std::uint32_t __cdecl default_device_depth() noexcept {
  void* const window =
      reinterpret_cast<void*>(game_window_handle_4b6a68());
  auto* const device_context = ::GetDC(static_cast<HWND>(window));
  const auto depth = static_cast<std::uint32_t>(
      ::GetDeviceCaps(device_context, 12));
  (void)::ReleaseDC(static_cast<HWND>(window), device_context);
  return depth;
}

void __cdecl default_pump_message() noexcept {
  pump_window_message_47eac4();
}

void __cdecl default_set_surface_mode(std::uint32_t mode) noexcept {
  set_selected_surface_mode_47d1ca(mode);
}

void __cdecl default_animate_palette(
    std::int32_t first, std::uint32_t count,
    const std::uint8_t* source) noexcept {
  update_animated_palette_47e867(first, count, source);
}

void __cdecl default_set_deadline(std::uint32_t amount) noexcept {
  set_timing_deadline_4b1b18(get_timing_tick_entry()() + amount);
}

void __cdecl default_wait_for_deadline() noexcept {
  wait_for_timing_42c4e0();
}

void __cdecl default_release_fixed_window_objects_475efa() noexcept {
  release_transition_object_475efa(transition_window_object_4b6a98());
}

void __cdecl default_flush_fixed_window_objects_475f45() noexcept {
  flush_transition_object_475f45(transition_window_object_4b6a98());
}

PaletteTransitionDependencies dependencies{
    &default_device_depth,
    &default_pump_message,
    &default_set_surface_mode,
    &default_animate_palette,
    &default_set_deadline,
    &default_wait_for_deadline,
    &default_release_fixed_window_objects_475efa,
    &default_flush_fixed_window_objects_475f45,
};

std::array<std::uint8_t, 0x300> build_scaled_palette(
    std::uint8_t level) noexcept {
  std::array<std::uint8_t, 0x300> scaled{};
  const auto& palette = palette_blend_state().palette_497770;
  for (std::size_t index = kFirstPaletteIndex;
       index < static_cast<std::size_t>(
                   kFirstPaletteIndex + kPaletteIndexCount);
       ++index) {
    for (std::size_t channel = 0; channel < 3U; ++channel) {
      const auto offset = index * 3U + channel;
      const auto source = static_cast<std::int32_t>(palette[offset]);
      scaled[offset] = static_cast<std::uint8_t>(
          source * static_cast<std::int32_t>(level) * 10 / 100);
    }
  }
  return scaled;
}

void animate_scaled_entries(
    const std::array<std::uint8_t, 0x300>& palette) noexcept {
  dependencies.animate_palette(
      kFirstPaletteIndex, kPaletteIndexCount,
      palette.data() + static_cast<std::size_t>(kFirstPaletteIndex) * 3U);
}

}  // namespace

PaletteTransitionDependencies& palette_transition_dependencies() noexcept {
  return dependencies;
}

void reset_palette_transition_dependencies() noexcept {
  dependencies = {
      &default_device_depth,
      &default_pump_message,
      &default_set_surface_mode,
      &default_animate_palette,
      &default_set_deadline,
      &default_wait_for_deadline,
      &default_release_fixed_window_objects_475efa,
      &default_flush_fixed_window_objects_475f45,
  };
}

void fade_loaded_palette_41e231(std::int32_t mode) noexcept {
  if (mode == 0) {
    animate_scaled_entries({});
    return;
  }

  const auto device_depth = dependencies.get_device_depth();
  std::int8_t level = 10;
  while (level >= 0) {
    dependencies.pump_message();
    animate_scaled_entries(build_scaled_palette(
        static_cast<std::uint8_t>(level)));
    if (device_depth == 8U) {
      dependencies.set_deadline(1U);
      dependencies.wait_for_deadline();
    }
    --level;
  }
}

void fade_palette_to_black_41e222() noexcept {
  fade_loaded_palette_41e231(0);
}

void restore_loaded_palette_41e405() noexcept {
  const auto device_depth = dependencies.get_device_depth();
  dependencies.set_surface_mode(7U);

  std::uint8_t level = 0;
  while (static_cast<std::uint32_t>(level) < 10U) {
    dependencies.pump_message();
    animate_scaled_entries(build_scaled_palette(level));
    if (device_depth == 8U) {
      dependencies.set_deadline(1U);
      dependencies.wait_for_deadline();
    }
    level = static_cast<std::uint8_t>(level + 1U);
  }

  dependencies.animate_palette(
      kFirstPaletteIndex, kPaletteIndexCount,
      palette_blend_state().palette_497770.data() +
          static_cast<std::size_t>(kFirstPaletteIndex) * 3U);
  dependencies.set_deadline(3U);
  dependencies.wait_for_deadline();
  dependencies.flush_fixed_window_objects_475f45();
}

void release_and_fade_loaded_palette_41e5c2() noexcept {
  dependencies.release_fixed_window_objects_475efa();
  fade_loaded_palette_41e231(1);
}

std::uint32_t release_and_fade_and_return_one_413ee2() noexcept {
  release_and_fade_loaded_palette_41e5c2();
  return 1U;
}

}  // namespace caocao::native
