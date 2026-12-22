#include <caocao/native/action_resource_grid.hpp>

#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kStatusMessage = 0x1019U;
constexpr std::uint32_t kWidthMessage = 0x101DU;
constexpr std::uint32_t kBaseFlags = 0x8024U;

template <typename T>
T read_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
void write_value(void* object, std::size_t offset, T value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void* pointer_from_offset(
    const void* object, std::ptrdiff_t offset) noexcept {
  return const_cast<std::uint8_t*>(
      static_cast<const std::uint8_t*>(object) + offset);
}

void __fastcall default_prepare(
    void* object, void*, void* action_row) noexcept {
  dispatch_vtable_18_pointer(object, action_row);
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message,
                        static_cast<WPARAM>(wparam),
                        static_cast<LPARAM>(lparam));
}

int __cdecl default_format(
    char* output, const char* format, ...) noexcept {
  va_list arguments;
  va_start(arguments, format);
  const auto result = ::wvsprintfA(output, format, arguments);
  va_end(arguments);
  return result;
}

void __fastcall default_draw(
    void* object, void*, void* action_row, char* text,
    NativeTextRectangle* rectangle, std::uint32_t flags) noexcept {
  draw_action_text_464d62(object, nullptr, action_row, text, rectangle, flags);
}

constexpr ActionResourceGridDependencies kDefaultDependencies = {
    &default_prepare,
    &default_send_message,
    &default_format,
    &default_draw,
};

ActionResourceGridDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionResourceGridDependencies& action_resource_grid_dependencies() noexcept {
  return dependencies;
}

void reset_action_resource_grid_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall render_action_resource_grid_41aa4d(
    void* object, void*, void* action_row) noexcept {
  auto& hooks = dependencies;
  NativeTextRectangle rectangle{
      read_value<std::int32_t>(action_row, 0x1CU),
      read_value<std::int32_t>(action_row, 0x20U),
      read_value<std::int32_t>(action_row, 0x24U),
      read_value<std::int32_t>(action_row, 0x28U),
  };
  hooks.prepare(object, nullptr, action_row);

  std::array<std::int32_t, 2> status_state = {1, 0};
  const auto count = static_cast<std::uint32_t>(
      read_value<std::uint8_t>(object, 0x14U));
  void* const window = read_value<void*>(object, 0x10U);
  const auto row_index = read_value<std::int32_t>(action_row, 0x08U);
  const auto* const kinds = read_value<const std::int32_t*>(object, 0x18U);
  std::array<char, 204> text{};

  for (std::uint32_t index = 0; index < count; ++index) {
    std::intptr_t status_result = hooks.send_message(
        window, kStatusMessage, index,
        reinterpret_cast<std::intptr_t>(status_state.data()));
    (void)status_result;

    std::uint32_t flags = kBaseFlags;
    const auto status_kind =
        static_cast<std::uint32_t>(status_state[1]) & 3U;
    if (status_kind == 1U) flags |= 2U;
    else if (status_kind == 2U) flags |= 1U;

    const auto width = static_cast<std::int32_t>(hooks.send_message(
        window, kWidthMessage, index, 0));
    rectangle.right = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(rectangle.left) - 5U +
        static_cast<std::uint32_t>(width));
    rectangle.left = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(rectangle.left) + 5U);

    const auto kind_offset = static_cast<std::ptrdiff_t>(index) * 4;
    const auto item_kind = *reinterpret_cast<const std::int32_t*>(
        reinterpret_cast<const std::uint8_t*>(kinds) + kind_offset);
    if (item_kind == 0) {
      (void)hooks.format(text.data(), "No.%2d", row_index + 1);
    } else if (item_kind == 1) {
      const auto level = read_value<std::int32_t>(
          object, 0x50U + static_cast<std::ptrdiff_t>(row_index) * 4);
      if (level < 1) {
        (void)hooks.format(text.data(), "--");
      } else {
        (void)hooks.format(text.data(), "Lv.%2d", level);
      }
    } else if (item_kind == 2) {
      const auto* const source = static_cast<const char*>(pointer_from_offset(
          object, 0x78U + static_cast<std::ptrdiff_t>(row_index) * 0x32));
      (void)hooks.format(text.data(), "%s", source);
    }

    hooks.draw(object, nullptr, action_row, text.data(), &rectangle, flags);
    rectangle.left = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(rectangle.right) + 5U);
  }
}

}  // namespace caocao::native
