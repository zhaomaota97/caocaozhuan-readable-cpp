#include <caocao/native/dialog_pause_transition.hpp>

#include <caocao/native/dialog_surface_blits.hpp>
#include <caocao/native/dialog_window.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kPauseDialogContainer = 0x004AAB68U;
constexpr std::uint32_t kPauseLowerContainer = 0x004AE4C8U;
constexpr std::uint32_t kCdAudioState = 0x004B69B8U;
constexpr std::array<char, 8> kLogoResourcePath{{
    'L', 'O', 'G', 'O', '.', 'E', '5', '\0'}};

std::uint32_t load_value(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_byte(void* object, std::size_t offset,
                std::uint8_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::int32_t as_signed(std::uint32_t value) noexcept {
  std::int32_t result = 0;
  std::memcpy(&result, &value, sizeof(result));
  return result;
}

std::uint32_t wrapping_add(std::uint32_t first,
                           std::uint32_t second) noexcept {
  return first + second;
}

void* __fastcall default_construct_resource(void* resource, void*) noexcept {
  return clear_first_u32_and_return_4032b0(resource);
}

std::uint32_t __fastcall default_destroy_resource(void* resource) noexcept {
  return destroy_action_record_4032d0(
      static_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_close_resource(void* resource) noexcept {
  return close_owned_handle_4192c5(
      static_cast<std::uint32_t*>(resource));
}

void __cdecl default_retain_frame() noexcept {
  retain_render_frame_41e5db();
}

void __cdecl default_release_frame() noexcept {
  release_render_frame_41e5f6();
}

void __fastcall default_draw_background(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height, std::uint32_t style,
    std::uint32_t mode) noexcept {
  draw_dialog_window_background_473202(
      object, nullptr, x, y, width, height, style, mode);
}

void __cdecl default_configure_primary_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface_47d1f1(state, color, tail_color);
}

void __cdecl default_draw_line(
    std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2,
    std::uint32_t pattern_bits) noexcept {
  draw_surface_clipped_line_47d4be(x1, y1, x2, y2, pattern_bits);
}

std::uint32_t __fastcall default_forward_audio(
    void* receiver, void*, std::uint32_t track) noexcept {
  return forward_4745fe(receiver, nullptr, track);
}

void __fastcall default_set_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_403340(timing, nullptr, amount);
}

void __cdecl default_wait_for_deadline() noexcept {
  wait_for_timing_42c4e0();
}

void __fastcall default_draw_record(
    void* receiver, void*, std::uint32_t side,
    std::uint32_t shade) noexcept {
  draw_dialog_record_surface(receiver, nullptr, side, shade);
}

void __fastcall default_draw_panel(
    void* receiver, void*, std::uint32_t side,
    std::uint32_t state) noexcept {
  using RawEntry = void(__fastcall*)(void*, void*, std::uint32_t,
                                     std::uint32_t);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x00443773U))(
      receiver, nullptr, side, state);
}

void __fastcall default_draw_centered_label(void* receiver, void*) noexcept {
  using RawEntry = void(__fastcall*)(void*, void*);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x00443534U))(
      receiver, nullptr);
}

bool __fastcall default_load_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource_41fb35(resource, path);
}

std::uint32_t __fastcall default_lookup_container(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      container, offset, first_index, count);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index,
    std::uint8_t* output) noexcept {
  return decompress_lzss_resource_41fc89(resource, index, output);
}

void __cdecl default_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap_47e09b(x, y, width, height, bitmap);
}

void __cdecl default_capture_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  capture_surface_bitmap_47e251(
      x, y, width, height,
      const_cast<std::uint8_t*>(bitmap));
}

constexpr DialogPauseTransitionDependencies kDefaultDependencies = {
    &default_construct_resource,
    &default_close_resource,
    &default_destroy_resource,
    &default_retain_frame,
    &default_release_frame,
    &default_draw_background,
    &default_configure_primary_surface,
    &default_draw_line,
    &default_forward_audio,
    &default_set_deadline,
    &default_wait_for_deadline,
    &default_draw_record,
    &default_draw_panel,
    &default_draw_centered_label,
    &default_load_resource,
    &default_lookup_container,
    &default_decode_resource,
    &default_draw_bitmap,
    &default_capture_bitmap,
};

DialogPauseTransitionDependencies transition_dependencies =
    kDefaultDependencies;

void draw_outline_pass(
    DialogPauseTransitionDependencies& hooks, std::uint32_t left,
    std::uint32_t right, std::uint32_t top, std::uint32_t bottom,
    bool final_pass) noexcept {
  for (std::uint32_t index = 0U; index < 0x0CU; ++index) {
    const auto color = final_pass ? 0x1FU - index
                                  : 0x19U - (index >> 1U);
    hooks.configure_primary_surface(4U, color, 0U);

    const auto y = wrapping_add(
        wrapping_add(bottom, 0xFFFFFFF4U), index);
    hooks.draw_line(
        as_signed(left), as_signed(y),
        as_signed(wrapping_add(right, 0xFFFFFFFFU)), as_signed(y),
        0xFFFFU);

    const auto x = wrapping_add(
        wrapping_add(right, 0xFFFFFFF4U), index);
    hooks.draw_line(
        as_signed(x), as_signed(top), as_signed(x),
        as_signed(wrapping_add(bottom, 0xFFFFFFFFU)), 0xFFFFU);
  }

  for (std::uint32_t index = 0U; index < 8U; ++index) {
    const auto color = index < 3U
        ? 0x13U
        : ((final_pass && index >= 5U)
               ? 0x16U + (index - 5U) * 3U
               : index + 0x11U);
    hooks.configure_primary_surface(4U, color, 0U);

    const auto x = wrapping_add(left, index);
    const auto y = wrapping_add(top, index);
    auto horizontal_end = wrapping_add(right, 0xFFFFFFFFU);
    auto vertical_end = wrapping_add(bottom, 0xFFFFFFFFU);
    if (index >= 5U) {
      const auto inset = wrapping_add(index, 0xFFFFFFFCU) * 3U;
      horizontal_end = wrapping_add(horizontal_end, 0U - inset);
      vertical_end = wrapping_add(vertical_end, 0U - inset);
    }

    hooks.draw_line(
        as_signed(x), as_signed(y), as_signed(horizontal_end),
        as_signed(y), 0xFFFFU);
    hooks.draw_line(
        as_signed(x), as_signed(y), as_signed(x),
        as_signed(vertical_end), 0xFFFFU);
  }
}

}  // namespace

DialogPauseTransitionDependencies&
dialog_pause_transition_dependencies() noexcept {
  return transition_dependencies;
}

void reset_dialog_pause_transition_dependencies() noexcept {
  transition_dependencies = kDefaultDependencies;
}

void __fastcall run_dialog_pause_transition(
    void* receiver, void*) noexcept {
  auto& hooks = transition_dependencies;
  alignas(4) std::array<std::uint8_t, 0x104> resource{};
  (void)hooks.construct_resource(resource.data(), nullptr);

  const auto left = load_value(receiver, 0x68U);
  const auto right = load_value(receiver, 0x6CU);
  const auto top = load_value(receiver, 0x70U);
  const auto bottom = load_value(receiver, 0x74U);
  const auto secondary_left = load_value(receiver, 0x78U);
  const auto secondary_top = load_value(receiver, 0x80U);

  hooks.retain_frame();
  hooks.draw_background(
      nullptr, nullptr, left, top, 0x270U, 0x180U, 1U, 0U);
  draw_outline_pass(
      hooks, left, right, top, bottom, false);
  hooks.release_frame();

  store_byte(receiver, 0x64U, global_state_4b0770()[4]);
  (void)hooks.forward_audio(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(kCdAudioState)),
      nullptr, 10U);
  hooks.set_deadline(timing_deadline_object_4b1b18(), nullptr, 10U);
  hooks.wait_for_deadline();

  hooks.retain_frame();
  hooks.draw_record(receiver, nullptr, 0U, 0U);
  hooks.draw_panel(receiver, nullptr, 0U, 0U);
  hooks.release_frame();
  hooks.set_deadline(timing_deadline_object_4b1b18(), nullptr, 0x14U);
  hooks.wait_for_deadline();

  hooks.draw_centered_label(receiver, nullptr);
  hooks.set_deadline(timing_deadline_object_4b1b18(), nullptr, 0x14U);
  hooks.wait_for_deadline();

  hooks.retain_frame();
  hooks.draw_record(receiver, nullptr, 1U, 0U);
  hooks.draw_panel(receiver, nullptr, 1U, 0U);
  hooks.release_frame();
  hooks.set_deadline(timing_deadline_object_4b1b18(), nullptr, 0x4BU);
  hooks.wait_for_deadline();

  hooks.retain_frame();
  (void)hooks.load_resource(
      resource.data(), nullptr, kLogoResourcePath.data());
  auto* const decoded = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(hooks.lookup_container(
          reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(kPauseDialogContainer)),
          nullptr, 0U, 0U, 4U)));
  (void)hooks.decode_resource(resource.data(), nullptr, 5, decoded);
  (void)hooks.close_resource(resource.data());

  const auto logo = hooks.lookup_container(
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(kPauseDialogContainer)),
      nullptr, 0U, 0U, 4U);
  hooks.draw_bitmap(
      as_signed(left), as_signed(top), 0x270U, 0x180,
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(logo)));
  draw_outline_pass(
      hooks, left, right, top, bottom, true);
  hooks.draw_record(receiver, nullptr, 0U, 0U);
  hooks.draw_record(receiver, nullptr, 1U, 0U);
  hooks.draw_panel(receiver, nullptr, 0U, 1U);
  hooks.draw_panel(receiver, nullptr, 1U, 1U);
  hooks.release_frame();

  const auto captured = hooks.lookup_container(
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(kPauseDialogContainer)),
      nullptr, 0U, 0U, 4U);
  hooks.capture_bitmap(
      as_signed(left), as_signed(top), 0x270U, 0x180,
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(captured)));
  const auto strip = hooks.lookup_container(
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(kPauseLowerContainer)),
      nullptr, 0x24000U, 0U, 4U);
  hooks.capture_bitmap(
      as_signed(secondary_left),
      as_signed(wrapping_add(secondary_top, 0xFFFFFFF0U)),
      0x270U, 0x80,
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(strip)));

  (void)hooks.destroy_resource(resource.data());
}

}  // namespace caocao::native
