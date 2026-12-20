#include <caocao/native/rich_edit_navigation.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kControlWindowOffset = 0x08U;
constexpr std::uint32_t kTransformPointMessage = 0x1206U;
constexpr std::uint32_t kGetLineCountMessage = 0x1200U;
constexpr std::uint32_t kGetLineMessage = 0x1203U;
constexpr std::uint32_t kSetLineMessage = 0x1204U;

template <typename T>
T read_field(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return static_cast<std::intptr_t>(::SendMessageA(
      static_cast<HWND>(window), message, static_cast<WPARAM>(wparam),
      static_cast<LPARAM>(lparam)));
}

void __fastcall system_play_forced_sound(
    void* fixed_sound_state, void* unused_edx,
    std::int32_t sound) noexcept {
  play_direct_sound_forced_4746ad(
      static_cast<DirectSoundState*>(fixed_sound_state), unused_edx, sound);
}

void* fixed_sound_state() noexcept {
  return fixed_global_sound_state_4b69b0();
}

constexpr RichEditNavigationDependencies kDefaultDependencies = {
    &system_send_message,
    &system_play_forced_sound,
};

RichEditNavigationDependencies dependencies = kDefaultDependencies;

std::uint32_t add_wrapping(std::uint32_t first,
                           std::uint32_t second) noexcept {
  return first + second;
}

}  // namespace

RichEditNavigationDependencies& rich_edit_navigation_dependencies() noexcept {
  return dependencies;
}

void reset_rich_edit_navigation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall format_rich_edit_lines_4639d7(void* object) noexcept {
  auto& hooks = rich_edit_navigation_dependencies();
  const auto window_word = read_field<std::uintptr_t>(
      object, kControlWindowOffset);
  void* const window = reinterpret_cast<void*>(window_word);
  const auto count = static_cast<std::int32_t>(hooks.send_message(
      window, kGetLineCountMessage, 0U, 0));

  std::array<std::uint32_t, 6> line_data{};
  line_data[0] = 4U;
  for (std::int32_t index = 0; index < count; ++index) {
    const auto line_index =
        static_cast<std::uintptr_t>(static_cast<std::uint32_t>(index));
    (void)hooks.send_message(
        window, kGetLineMessage, line_index,
        static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(
            line_data.data())));
    line_data[5] = (line_data[5] & 0xffffbfffU) | 0x8000U;
    (void)hooks.send_message(
        window, kSetLineMessage, line_index,
        static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(
            line_data.data())));
  }
}

std::int32_t __fastcall select_rich_edit_line_4638f9(
    void* object, void*, RichEditLinePoint* point) noexcept {
  auto& hooks = rich_edit_navigation_dependencies();
  const auto window_word = read_field<std::uintptr_t>(
      object, kControlWindowOffset);
  void* const window = reinterpret_cast<void*>(window_word);

  RichEditLinePoint transformed{point->first, point->second, 0U};
  (void)hooks.send_message(
      window, kTransformPointMessage, 0U,
      static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(
          &transformed)));
  if ((transformed.flags & 1U) == 1U) return -1;

  std::array<std::uint32_t, 8> line_data{};
  line_data[0] = 1U;
  const auto count = static_cast<std::int32_t>(hooks.send_message(
      window, kGetLineCountMessage, 0U, 0));
  std::uint32_t cumulative = 0U;
  for (std::int32_t index = 0; index < count; ++index) {
    (void)hooks.send_message(
        window, kGetLineMessage,
        static_cast<std::uintptr_t>(static_cast<std::uint32_t>(index)),
        static_cast<std::intptr_t>(
            reinterpret_cast<std::uintptr_t>(line_data.data())));

    const auto height = std::bit_cast<std::int32_t>(line_data[1]);
    const auto coordinate =
        std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(point->first));
    const auto start = std::bit_cast<std::int32_t>(cumulative);
    const auto end = std::bit_cast<std::int32_t>(
        add_wrapping(cumulative, std::bit_cast<std::uint32_t>(height)));
    if (start <= coordinate && coordinate < end) {
      point->first = std::bit_cast<std::int32_t>(
          add_wrapping(cumulative,
                       std::bit_cast<std::uint32_t>(height / 2)));
      return index;
    }
    cumulative = add_wrapping(cumulative,
                              std::bit_cast<std::uint32_t>(height));
  }
  return -1;
}

std::int32_t __fastcall dispatch_rich_edit_mouse_message_463811(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  std::int32_t result = 0;
  if (message <= 0x20U) {
    if (message == 0x20U) return 0;
    if (message == 0x14U) {
      result = std::bit_cast<std::int32_t>(
          dispatch_vtable_u32_return_at(object, 0x08U, wparam));
    }
  } else if (message >= 0x200U && message <= 0x203U) {
    RichEditLinePoint point{
        std::bit_cast<std::int32_t>(lparam & 0xffffU),
        std::bit_cast<std::int32_t>((lparam >> 16U) & 0xffffU), 0U};
    const auto line = select_rich_edit_line_4638f9(object, nullptr, &point);
    if (line >= 0) {
      if (message == 0x201U) {
        rich_edit_navigation_dependencies().play_forced_sound(
            fixed_sound_state(), nullptr, 0);
      }
      lparam = (static_cast<std::uint32_t>(point.first) & 0xffffU) |
               ((static_cast<std::uint32_t>(point.second) & 0xffffU)
                << 16U);
    }
  }

  if (result == 0) {
    result = std::bit_cast<std::int32_t>(dispatch_vtable_u32x3_return_at(
        object, 0x04U, message, wparam, lparam));
  }
  return result;
}

}  // namespace caocao::native
