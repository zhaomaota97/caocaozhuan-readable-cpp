#include <caocao/native/list_control_message_pump.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kCursorTable = 0x00497FF0U;
constexpr std::uint32_t kNormalCursor = 0x00498018U;
constexpr std::uint32_t kPressedCursor = 0x0049801CU;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uintptr_t __stdcall default_set_timer(
    std::uint32_t window, std::uintptr_t identifier,
    std::uint32_t milliseconds, void* procedure) noexcept {
  return ::SetTimer(reinterpret_cast<HWND>(
                        static_cast<std::uintptr_t>(window)),
                    identifier, milliseconds,
                    reinterpret_cast<TIMERPROC>(procedure));
}

std::uintptr_t __stdcall default_set_cursor(
    std::uintptr_t cursor) noexcept {
  return reinterpret_cast<std::uintptr_t>(
      ::SetCursor(reinterpret_cast<HCURSOR>(cursor)));
}

std::int32_t __stdcall default_get_message(
    NativeMessage32* message, std::uint32_t window, std::uint32_t first,
    std::uint32_t last) noexcept {
  static_assert(sizeof(NativeMessage32) == sizeof(MSG));
  return ::GetMessageA(reinterpret_cast<MSG*>(message),
                       reinterpret_cast<HWND>(
                           static_cast<std::uintptr_t>(window)),
                       first, last);
}

std::int32_t __stdcall default_kill_timer(
    std::uint32_t window, std::uintptr_t identifier) noexcept {
  return ::KillTimer(reinterpret_cast<HWND>(
                         static_cast<std::uintptr_t>(window)),
                     identifier);
}

std::int32_t __stdcall default_translate(
    const NativeMessage32* message) noexcept {
  static_assert(sizeof(NativeMessage32) == sizeof(MSG));
  return ::TranslateMessage(reinterpret_cast<const MSG*>(message));
}

std::intptr_t __stdcall default_dispatch(
    const NativeMessage32* message) noexcept {
  static_assert(sizeof(NativeMessage32) == sizeof(MSG));
  return ::DispatchMessageA(reinterpret_cast<const MSG*>(message));
}

std::uint32_t __cdecl default_cursor_value(std::uint32_t address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(address)), sizeof(value));
  return value;
}

constexpr ListControlMessagePumpDependencies kDefaultDependencies = {
    &default_set_timer,
    &default_set_cursor,
    &default_get_message,
    &default_kill_timer,
    &default_translate,
    &default_dispatch,
    &default_cursor_value,
};

ListControlMessagePumpDependencies dependencies = kDefaultDependencies;

}  // namespace

ListControlMessagePumpDependencies&
list_control_message_pump_dependencies() noexcept {
  return dependencies;
}

void reset_list_control_message_pump_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall pump_list_control_messages_46d4d7(
    void* object) noexcept {
  auto& hooks = dependencies;
  const auto window = load_u32(object, 0x04U);
  const auto timer = hooks.set_timer(window, 0U, 300U, nullptr);
  store_u32(object, 0x28U, 1U);
  std::uint32_t dragged = 0U;
  std::int32_t cursor_index = 10;
  const auto old_cursor = hooks.set_cursor(hooks.cursor_value(
      kCursorTable + static_cast<std::uint32_t>(cursor_index) * 4U));

  while (true) {
    if (load_u32(object, 0x28U) == 0U) break;
    NativeMessage32 message{};
    if (hooks.get_message(&message, 0U, 0U, 0U) == 0) break;

    switch (message.message) {
      case 0x0200U:
        if ((message.wparam & 1U) == 1U) {
          dragged = 1U;
          cursor_index = 11;
        } else if ((message.wparam & 2U) == 2U) {
          dragged = 1U;
          cursor_index = 10;
        } else {
          dragged = 0U;
        }
        (void)hooks.set_cursor(hooks.cursor_value(
            kCursorTable + static_cast<std::uint32_t>(cursor_index) * 4U));
        continue;
      case 0x0201U:
        if (dragged == 0U) {
          dragged = 1U;
          cursor_index = 11;
          (void)hooks.set_cursor(hooks.cursor_value(kPressedCursor));
        }
        continue;
      case 0x0204U:
        if (dragged == 0U) {
          dragged = 1U;
          cursor_index = 10;
          (void)hooks.set_cursor(hooks.cursor_value(kNormalCursor));
        }
        continue;
      case 0x0113U:
        if (message.window == window && dragged == 0U) {
          cursor_index = cursor_index == 10 ? 11 : 10;
          (void)hooks.set_cursor(hooks.cursor_value(
              kCursorTable + static_cast<std::uint32_t>(cursor_index) * 4U));
        }
        break;
      case 0x0020U: {
        const auto high = (message.lparam >> 16U) & 0xFFFFU;
        if (high == 0x0205U || high == 0x0202U) {
          store_u32(object, 0x28U, 0U);
        }
        (void)hooks.set_cursor(hooks.cursor_value(
            kCursorTable + static_cast<std::uint32_t>(cursor_index) * 4U));
        continue;
      }
      case 0x00A2U:
      case 0x00A5U:
      case 0x0202U:
      case 0x0205U:
        store_u32(object, 0x28U, 0U);
        break;
      default:
        break;
    }

    if (load_u32(object, 0x28U) != 0U) {
      (void)hooks.translate(&message);
      (void)hooks.dispatch(&message);
    }
  }

  (void)hooks.set_cursor(old_cursor);
  return static_cast<std::uint32_t>(hooks.kill_timer(window, timer));
}

}  // namespace caocao::native
