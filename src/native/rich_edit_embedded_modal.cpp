#include <caocao/native/rich_edit_embedded_modal.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kOuterWindowOffset = 0x04U;
constexpr std::size_t kEmbeddedEditorOffset = 0x0cU;
constexpr std::int32_t kEditorControl = 0x5cf;
constexpr std::int32_t kActionControl = 2;
constexpr std::int32_t kPanelRows = 10;
constexpr std::uint32_t kEditorInitMessage = 0x110U;
constexpr std::uint32_t kControlPositionFlags = 0xdU;
constexpr std::uint32_t kWindowPositionFlags = 0xeU;

void* __stdcall get_dlg_item(void* window, std::int32_t identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(window), identifier);
}

std::int32_t __fastcall resize_panel(
    void* object, void* unused_edx, std::int32_t rows) noexcept {
  return resize_action_panel_4643df(object, unused_edx, rows);
}

std::int32_t __stdcall get_window_rect(
    void* window, void* rectangle) noexcept {
  return ::GetWindowRect(static_cast<HWND>(window),
                         static_cast<RECT*>(rectangle));
}

std::int32_t __stdcall screen_to_client(
    void* window, void* point) noexcept {
  return ::ScreenToClient(static_cast<HWND>(window),
                          static_cast<POINT*>(point));
}

std::int32_t __stdcall set_window_pos(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  return ::SetWindowPos(static_cast<HWND>(window),
                        static_cast<HWND>(insert_after), x, y, width, height,
                        flags);
}

void __cdecl center_window(void* window, void* anchor) noexcept {
  center_action_window_4623a6(window, anchor);
}

constexpr EmbeddedModalDependencies kDefaultDependencies = {
    &get_dlg_item,
    &resize_panel,
    &get_window_rect,
    &screen_to_client,
    &set_window_pos,
    &center_window,
};

EmbeddedModalDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t pointer_value(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

std::int32_t wrapping_add(
    std::int32_t value, std::int32_t delta) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(value) +
      static_cast<std::uint32_t>(delta));
}

std::int32_t wrapping_subtract(
    std::int32_t first, std::int32_t second) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(first) -
      static_cast<std::uint32_t>(second));
}

}  // namespace

EmbeddedModalDependencies& embedded_modal_dependencies() noexcept {
  return dependencies;
}

void reset_embedded_modal_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_embedded_rich_edit_modal_46eee5(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  const auto window_value = load_u32(receiver, kOuterWindowOffset);
  void* const window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(window_value));

  void* const editor_control = hooks.get_dlg_item(window, kEditorControl);
  auto* const editor =
      static_cast<std::uint8_t*>(receiver) + kEmbeddedEditorOffset;
  (void)dispatch_vtable_u32x4_return_at(
      editor, 0x24U, window_value, kEditorInitMessage,
      pointer_value(editor_control),
      static_cast<std::uint32_t>(kEditorControl));

  const auto delta = hooks.resize_panel(editor, nullptr, kPanelRows);
  void* const action_control = hooks.get_dlg_item(window, kActionControl);

  EmbeddedModalRectangle rectangle{};
  (void)hooks.get_window_rect(action_control, &rectangle);
  EmbeddedModalPoint point{rectangle.left, rectangle.top};
  (void)hooks.screen_to_client(window, &point);
  (void)hooks.set_window_pos(
      action_control, nullptr, point.x, wrapping_add(point.y, delta), 0, 0,
      kControlPositionFlags);

  (void)hooks.get_window_rect(window, &rectangle);
  const auto width = wrapping_subtract(rectangle.right, rectangle.left);
  const auto height = wrapping_add(
      wrapping_subtract(rectangle.bottom, rectangle.top), delta);
  (void)hooks.set_window_pos(
      window, nullptr, 0, 0, width, height, kWindowPositionFlags);
  hooks.center_window(
      window, reinterpret_cast<void*>(game_window_handle_4b6a68()));
}

}  // namespace caocao::native
