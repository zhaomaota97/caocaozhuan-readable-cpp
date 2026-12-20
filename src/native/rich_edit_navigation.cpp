#include <caocao/native/rich_edit_navigation.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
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
constexpr std::size_t kDrawItemIdentifierOffset = 0x00U;
constexpr std::size_t kDrawItemDeviceContextOffset = 0x18U;
constexpr std::size_t kDrawItemRectangleOffset = 0x1cU;
constexpr std::size_t kDrawItemLineIndexOffset = 0x08U;
constexpr std::uint32_t kExpectedDrawIdentifier = 100U;
constexpr std::uint32_t kLineRequestSize = 6U;
constexpr std::uint32_t kTextCapacity = 0x20U;
constexpr std::uint32_t kBaseDrawFlags = 0x18124U;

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

void __cdecl system_draw_frame(
    void* device_context, void* window, void* rectangle,
    std::uint32_t flags, void* clip) noexcept {
  using Entry = void (__cdecl*)(void*, void*, void*, std::uint32_t,
                                void*) noexcept;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0047109EU))(
      device_context, window, rectangle, flags, clip);
}

std::uint32_t __cdecl system_alternate_mode() noexcept {
  const auto state = global_state_snapshot();
  return first_u32_equals_one_40b0b8(&state.value_492e20);
}

std::uint32_t __stdcall system_get_system_color(
    std::int32_t index) noexcept {
  return static_cast<std::uint32_t>(::GetSysColor(index));
}

std::uint32_t __cdecl system_draw_text(
    void* device_context, const char* text, std::int32_t count,
    std::uint32_t flags, std::uint32_t color, void* rectangle,
    void* parameters, std::int32_t shadow) noexcept {
  using Entry = std::uint32_t (__cdecl*)(
      void*, const char*, std::int32_t, std::uint32_t, std::uint32_t,
      void*, void*, std::int32_t) noexcept;
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00471411U))(
      device_context, text, count, flags, color, rectangle, parameters,
      shadow);
}

void* fixed_sound_state() noexcept {
  return fixed_global_sound_state_4b69b0();
}

constexpr RichEditNavigationDependencies kDefaultDependencies = {
    &system_send_message,
    &system_play_forced_sound,
    &system_draw_frame,
    &system_alternate_mode,
    &system_get_system_color,
    &system_draw_text,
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

std::int32_t __fastcall draw_rich_edit_control_line_463a66(
    void* object, void*, const void* draw_item) noexcept {
  const auto identifier = read_field<std::uint32_t>(
      draw_item, kDrawItemIdentifierOffset);
  if (identifier != kExpectedDrawIdentifier) return 0;

  auto& hooks = rich_edit_navigation_dependencies();
  const auto window_word = read_field<std::uintptr_t>(
      object, kControlWindowOffset);
  void* const window = reinterpret_cast<void*>(window_word);
  const auto line_index = read_field<std::uintptr_t>(
      draw_item, kDrawItemLineIndexOffset);

  std::array<std::uint32_t, 6> line_data{};
  line_data[0] = kLineRequestSize;
  line_data[2] = 0x55555555U;
  line_data[4] = kTextCapacity;
  (void)hooks.send_message(
      window, kGetLineMessage,
      static_cast<std::uintptr_t>(line_index),
      static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(
          line_data.data())));

  std::uint32_t draw_flags = kBaseDrawFlags;
  switch (line_data[5] & 3U) {
    case 1U: draw_flags |= 2U; break;
    case 2U: draw_flags |= 1U; break;
    default: break;
  }

  RichEditDrawTextParameters parameters{
      0x14U, 1, 5, 5, 0U};
  void* const device_context = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(read_field<std::uint32_t>(
          draw_item, kDrawItemDeviceContextOffset)));
  void* const rectangle = const_cast<std::uint8_t*>(
      static_cast<const std::uint8_t*>(draw_item)) + kDrawItemRectangleOffset;

  hooks.draw_frame(device_context, window, rectangle, 1U, nullptr);
  const auto alternate = hooks.alternate_mode();
  const auto color = hooks.get_system_color(8);
  (void)hooks.draw_text(
      device_context,
      reinterpret_cast<const char*>(
          static_cast<std::uintptr_t>(line_data[2])),
      -1, draw_flags, color, rectangle, &parameters,
      alternate == 0U ? 0 : 1);
  return 1;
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
