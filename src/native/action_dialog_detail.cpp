#include <caocao/native/action_dialog_detail.hpp>

#include <caocao/native/styled_text_renderer.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kDialogOffset = 0x04U;
constexpr std::size_t kDetailOffset = 0x30U;
constexpr std::size_t kDetailStride = 0x20U;
constexpr std::uint32_t kRenderMode = 5U;
constexpr std::array<std::int32_t, 2> kDetailControls{0x58E, 0x58F};

void* __stdcall default_get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  return static_cast<void*>(::GetDlgItem(
      static_cast<HWND>(dialog), control));
}

std::int32_t __stdcall default_is_window_enabled(void* window) noexcept {
  return ::IsWindowEnabled(static_cast<HWND>(window));
}

std::int32_t __stdcall default_get_client_rectangle(
    void* window, NativeClientRectangle* rectangle) noexcept {
  return ::GetClientRect(
      static_cast<HWND>(window), reinterpret_cast<RECT*>(rectangle));
}

void __fastcall default_render_styled_text_46146f(
    void* render_block, void*, void* device_context,
    NativeClientRectangle* rectangle, const char* text,
    std::uint32_t mode) noexcept {
  render_styled_text_46146f(
      render_block, nullptr, device_context,
      reinterpret_cast<StyledTextRectangle*>(rectangle), text, mode);
}

constexpr ActionDialogDetailDependencies kDefaultDependencies{
    &default_get_dialog_item,
    &default_is_window_enabled,
    &default_get_client_rectangle,
    &default_render_styled_text_46146f,
};

ActionDialogDetailDependencies dependencies = kDefaultDependencies;

template <typename Value>
Value load_value(const void* object, std::size_t offset) noexcept {
  Value value{};
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  for (std::size_t index = 0; index < sizeof(Value); ++index) {
    reinterpret_cast<std::uint8_t*>(&value)[index] = bytes[offset + index];
  }
  return value;
}

}  // namespace

ActionDialogDetailDependencies&
action_dialog_detail_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_detail_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall draw_action_dialog_detail_46a6ae(
    void* receiver, void*, void* device_context, void* window) noexcept {
  auto& hooks = dependencies;
  const auto dialog = load_value<void*>(receiver, kDialogOffset);
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  for (std::size_t index = 0; index < kDetailControls.size(); ++index) {
    const auto item = hooks.get_dialog_item(dialog, kDetailControls[index]);
    if (window != item || hooks.is_window_enabled(window) == 0) continue;
    NativeClientRectangle rectangle{};
    (void)hooks.get_client_rectangle(window, &rectangle);
    hooks.render_styled_text_46146f(
        bytes + kDetailOffset + index * kDetailStride, nullptr,
        device_context, &rectangle, nullptr, kRenderMode);
  }
}

}  // namespace caocao::native
