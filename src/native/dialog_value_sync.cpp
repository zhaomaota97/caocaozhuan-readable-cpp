#include <caocao/native/dialog_value_sync.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t __stdcall system_get_dialog_item_int(
    void* dialog, std::int32_t control, std::int32_t* translated,
    std::int32_t signed_value) noexcept {
  return ::GetDlgItemInt(static_cast<HWND>(dialog), control,
                         reinterpret_cast<BOOL*>(translated), signed_value);
}

std::int32_t __stdcall system_set_dialog_item_int(
    void* dialog, std::int32_t control, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  return ::SetDlgItemInt(static_cast<HWND>(dialog), control, value,
                         signed_value);
}

std::int32_t __stdcall system_get_window_text(
    void* window, char* text, std::int32_t capacity) noexcept {
  return ::GetWindowTextA(static_cast<HWND>(window), text, capacity);
}

std::int32_t __stdcall system_set_window_text(
    void* window, const char* text) noexcept {
  return ::SetWindowTextA(static_cast<HWND>(window), text);
}

void* __stdcall system_get_capture() noexcept {
  return ::GetCapture();
}

std::int32_t __stdcall system_release_capture() noexcept {
  return ::ReleaseCapture();
}

constexpr DialogValueSyncDependencies kDefaultDependencies = {
    &system_get_dialog_item_int,
    &system_set_dialog_item_int,
    &system_get_window_text,
    &system_set_window_text,
    &system_get_capture,
    &system_release_capture,
};

DialogValueSyncDependencies dependencies = kDefaultDependencies;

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

}  // namespace

DialogValueSyncDependencies& dialog_value_sync_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_value_sync_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __cdecl sync_dialog_uint_468e1a(
    void* dialog, std::int32_t control, std::uint32_t expected,
    std::int32_t signed_value) noexcept {
  auto& hooks = dialog_value_sync_dependencies();
  std::int32_t translated = 0;
  const auto current = hooks.get_dialog_item_int(
      dialog, control, &translated, signed_value);
  if (current == expected && translated != 0) return 1;
  return hooks.set_dialog_item_int(dialog, control, expected, signed_value);
}

std::int32_t __cdecl sync_window_text_468e67(
    void* window, const std::uint8_t* text) noexcept {
  auto& hooks = dialog_value_sync_dependencies();
  const auto expected_length = static_cast<std::int32_t>(
      string_length_47fc5a(reinterpret_cast<const char*>(text)));
  std::array<char, 0x40> current{};
  const auto current_length = hooks.get_window_text(
      window, current.data(), static_cast<std::int32_t>(current.size()));
  if (current_length == expected_length &&
      compare_zero_strings_47fcc3(
          text, reinterpret_cast<const std::uint8_t*>(current.data())) == 0) {
    return 1;
  }
  return hooks.set_window_text(
      window, reinterpret_cast<const char*>(text));
}

void __fastcall increment_and_release_capture_46a72e(void* object) noexcept {
  store_u32(object, 0x2c, load_u32(object, 0x2c) + 1U);
  auto& hooks = dialog_value_sync_dependencies();
  if (hooks.get_capture() ==
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_u32(object, 4)))) {
    (void)hooks.release_capture();
  }
}

}  // namespace caocao::native
