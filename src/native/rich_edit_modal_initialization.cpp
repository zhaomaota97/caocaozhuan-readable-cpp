#include <caocao/native/rich_edit_modal_initialization.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/window_dialog_content.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kWindowOffset = 0x04U;
constexpr std::size_t kActionRecordOffset = 0x0cU;
constexpr std::size_t kEmbeddedEditorOffset = 0x14U;
constexpr std::size_t kTrackerOffset = 0x6a8U;
constexpr std::int32_t kLevelControl = 0x475;
constexpr std::int32_t kListControl = 0x56e;
constexpr std::int32_t kShownControl = 0x5b1;
constexpr std::int32_t kHiddenControl = 0x3eb;
constexpr std::int32_t kActionControl = 2;
constexpr std::uint32_t kCloseCommand = 0xf060U;
constexpr std::uintptr_t kColumnLabels = 0x00486c78U;

std::uint32_t __fastcall read_field(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return read_available_action_value(object);
}

std::int32_t __stdcall set_dlg_item_int(
    void* window, std::int32_t identifier, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  return ::SetDlgItemInt(static_cast<HWND>(window), identifier, value,
                         signed_value);
}

void* __stdcall get_dlg_item(void* window, std::int32_t identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(window), identifier);
}

void __fastcall install_tracker(
    void* holder, void* unused_edx, std::uint32_t window) noexcept {
  install_window_tracker_46280a(holder, unused_edx, window);
}

void __cdecl layout_columns(
    void* window, const char* const* texts,
    const void* const* child_windows) noexcept {
  layout_window_columns_472281(window, texts, child_windows);
}

std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

std::int32_t __stdcall enable_window(
    void* window, std::int32_t enable) noexcept {
  return ::EnableWindow(static_cast<HWND>(window), enable);
}

std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

bool __fastcall insert_action(
    void* object, void* unused_edx, std::uint32_t action_index,
    const void* action_record) noexcept {
  return insert_action_request_463d83(object, unused_edx, action_index,
                                      action_record);
}

void* __stdcall get_system_menu(void* window, std::int32_t revert) noexcept {
  return ::GetSystemMenu(static_cast<HWND>(window), revert);
}

std::int32_t __stdcall enable_menu_item(
    void* menu, std::uint32_t item, std::uint32_t enable) noexcept {
  return ::EnableMenuItem(static_cast<HMENU>(menu), item, enable);
}

void* __stdcall get_parent(void* window) noexcept {
  return ::GetParent(static_cast<HWND>(window));
}

void __cdecl center_window(void* window, void* anchor) noexcept {
  center_action_window_4623a6(window, anchor);
}

constexpr RichEditModalInitializationDependencies kDefaultDependencies = {
    &read_field,
    &set_dlg_item_int,
    &get_dlg_item,
    &install_tracker,
    &layout_columns,
    &send_message,
    &enable_window,
    &show_window,
    &insert_action,
    &get_system_menu,
    &enable_menu_item,
    &get_parent,
    &center_window,
};

RichEditModalInitializationDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

}  // namespace

RichEditModalInitializationDependencies&
rich_edit_modal_initialization_dependencies() noexcept {
  return dependencies;
}

void reset_rich_edit_modal_initialization_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_rich_edit_modal_46f161(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  const auto window_value = load_u32(receiver, kWindowOffset);
  void* const window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(window_value));

  const auto level = hooks.read_field(global_state_4b0770(), nullptr);
  (void)hooks.set_dlg_item_int(window, kLevelControl, level, 0);

  void* const list_control = hooks.get_dlg_item(window, kListControl);
  hooks.install_tracker(
      static_cast<std::uint8_t*>(receiver) + kTrackerOffset, nullptr,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(list_control)));

  std::array<void*, 2> children{};
  children[0] = hooks.get_dlg_item(window, kShownControl);
  children[1] = hooks.get_dlg_item(window, kHiddenControl);
  auto* const labels = reinterpret_cast<const char* const*>(kColumnLabels);
  hooks.layout_columns(list_control, labels, children.data());
  (void)hooks.send_message(list_control, 0x130cU, 0, 0);
  (void)hooks.enable_window(list_control, 0);

  void* const hidden_control = hooks.get_dlg_item(window, kHiddenControl);
  (void)hooks.show_window(hidden_control, 0);
  void* const shown_control = hooks.get_dlg_item(window, kShownControl);
  (void)hooks.show_window(shown_control, 5);

  void* const editor_control = hooks.get_dlg_item(window, kShownControl);
  (void)dispatch_vtable_u32x4_return_at(
      static_cast<std::uint8_t*>(receiver) + kEmbeddedEditorOffset, 0x24U,
      window_value, 0x110U,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(editor_control)),
      static_cast<std::uint32_t>(kShownControl));
  (void)hooks.insert_action(
      static_cast<std::uint8_t*>(receiver) + kEmbeddedEditorOffset, nullptr,
      0U, static_cast<std::uint8_t*>(receiver) + kActionRecordOffset);

  void* const action_control = hooks.get_dlg_item(window, kActionControl);
  (void)hooks.enable_window(action_control, 0);
  void* const menu = hooks.get_system_menu(window, 0);
  (void)hooks.enable_menu_item(menu, kCloseCommand, 1);
  void* const parent = hooks.get_parent(window);
  hooks.center_window(window, parent);
}

}  // namespace caocao::native
