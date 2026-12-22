#include <caocao/native/action_dialog_sizing.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kDialogOffset = 0x04U;
constexpr std::size_t kWidthOffset = 0x0cU;
constexpr std::size_t kHeightOffset = 0x10U;
constexpr std::int32_t kListControl = 0x44a;
constexpr std::int32_t kLogicalPixels = 0x5a;
constexpr std::int32_t kLogicalHeight = 0x48;

std::uintptr_t load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void* __stdcall system_get_dialog_item(
    void* dialog, std::int32_t identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), identifier);
}

std::int32_t __stdcall system_get_client_rect(
    void* window, ActionDialogNativeRect* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

void* __stdcall system_get_dc(void* window) noexcept {
  return ::GetDC(static_cast<HWND>(window));
}

std::int32_t __stdcall system_get_device_caps(
    void* dc, std::int32_t index) noexcept {
  return ::GetDeviceCaps(static_cast<HDC>(dc), index);
}

std::int32_t __stdcall system_mul_div(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept {
  return ::MulDiv(number, numerator, denominator);
}

std::int32_t __stdcall system_release_dc(void* window, void* dc) noexcept {
  return ::ReleaseDC(static_cast<HWND>(window), static_cast<HDC>(dc));
}

constexpr ActionDialogSizingDependencies kDefaultDependencies = {
    &system_get_dialog_item,
    &system_get_client_rect,
    &system_get_dc,
    &system_get_device_caps,
    &system_mul_div,
    &system_release_dc,
};

ActionDialogSizingDependencies dependencies = kDefaultDependencies;

void store_wrapped_u32(void* object, std::size_t offset,
                       std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

ActionDialogSizingDependencies& action_dialog_sizing_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_sizing_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall size_action_dialog_list_46a118(
    void* receiver, void*, std::uint32_t selector,
    std::uint32_t output) noexcept {
  if (selector != static_cast<std::uint32_t>(kListControl)) return 0U;
  auto& hooks = dependencies;
  auto* const dialog = reinterpret_cast<void*>(
      load_pointer(receiver, kDialogOffset));
  void* const list = hooks.get_dialog_item(dialog, kListControl);
  ActionDialogNativeRect rectangle{};
  (void)hooks.get_client_rect(list, &rectangle);
  auto* const target = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(output));
  store_wrapped_u32(
      target, kWidthOffset,
      static_cast<std::uint32_t>(rectangle.right) -
          static_cast<std::uint32_t>(rectangle.left));
  void* const dc = hooks.get_dc(dialog);
  const auto pixels = static_cast<std::uint32_t>(hooks.get_device_caps(
      dc, kLogicalPixels));
  const auto scaled = static_cast<std::uint32_t>(hooks.mul_div(
      9, static_cast<std::int32_t>(pixels), kLogicalHeight));
  store_wrapped_u32(target, kHeightOffset, scaled + 2U);
  (void)hooks.release_dc(dialog, dc);
  return 1U;
}

}  // namespace caocao::native
