#include <caocao/native/action_panel_runtime.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/object_lifecycle.hpp>
#include <caocao/native/window_control_helpers.hpp>
#include <caocao/native/window_state.hpp>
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

constexpr std::size_t kDialogWindowOffset = 0x0cU;
constexpr std::size_t kControlWindowOffset = 0x10U;
constexpr std::size_t kActionRecordArrayOffset = 0x10U;
constexpr std::size_t kArrayLengthOffset = 0x14U;
constexpr std::size_t kArrayPointerOffset = 0x18U;
constexpr std::size_t kPreviousItemOffset = 0x1cU;
constexpr std::size_t kCaptureDepthOffset = 0x20U;
constexpr std::size_t kWindowUpdateDepthOffset = 0x24U;
constexpr std::size_t kSecondaryWindowOffset = 0x48U;
constexpr std::size_t kCachedHeightOffset = 0x4cU;

template <typename T>
T read_field(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
void write_field(void* object, std::size_t offset, T value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void* field_pointer(const void* object, std::size_t offset) noexcept {
  return reinterpret_cast<void*>(read_field<std::uintptr_t>(object, offset));
}

void __cdecl default_free_block(void* block) noexcept {
  using Entry = void (__cdecl*)(void*) noexcept;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00481020U))(block);
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

std::int32_t __stdcall default_update_window(void* window) noexcept {
  return ::UpdateWindow(static_cast<HWND>(window));
}

std::int32_t __stdcall default_get_cursor_position(void* point) noexcept {
  return ::GetCursorPos(static_cast<POINT*>(point));
}

void* __stdcall default_window_from_point(
    std::int32_t x, std::int32_t y) noexcept {
  const POINT point{x, y};
  return ::WindowFromPoint(point);
}

std::int32_t __stdcall default_screen_to_client(
    void* window, void* point) noexcept {
  return ::ScreenToClient(static_cast<HWND>(window),
                          static_cast<POINT*>(point));
}

std::uint32_t __fastcall default_panel_available(void* object, void*) noexcept {
  return action_panel_available_463ecd(object, nullptr);
}

std::uint32_t __fastcall default_current_item(void* object, void*) noexcept {
  return find_action_panel_selected_item_464535(object, nullptr);
}

std::uint32_t __fastcall default_item_count(void* object, void*) noexcept {
  return static_cast<std::uint32_t>(
      notify_window_control_1004_41c3c0(object));
}

void* __stdcall default_get_capture() noexcept {
  return ::GetCapture();
}

std::int32_t __stdcall default_release_capture() noexcept {
  return ::ReleaseCapture();
}

void* __stdcall default_set_capture(void* window) noexcept {
  return ::SetCapture(static_cast<HWND>(window));
}

std::uint32_t default_virtual_10(void* object) noexcept {
  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + 0x10U),
              sizeof(method_address));
  using Entry = std::uint32_t (__fastcall*)(void*, void*) noexcept;
  return reinterpret_cast<Entry>(method_address)(object, nullptr);
}

std::int32_t __stdcall default_get_window_long(void* window, int index) noexcept {
  return ::GetWindowLongA(static_cast<HWND>(window), index);
}

void* __stdcall default_get_active_window() noexcept {
  return ::GetActiveWindow();
}

void* __stdcall default_get_parent(void* window) noexcept {
  return ::GetParent(static_cast<HWND>(window));
}

void* __stdcall default_set_focus(void* window) noexcept {
  return ::SetFocus(static_cast<HWND>(window));
}

std::uint32_t default_virtual_04(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  return dispatch_vtable_u32x3_return_at(object, 0x04U, first, second, third);
}

std::uint32_t default_virtual_08(
    void* object, std::uint32_t argument) noexcept {
  return dispatch_vtable_u32_return_at(object, 0x08U, argument);
}

std::uint32_t default_virtual_20(void* object, std::uint32_t argument) noexcept {
  return dispatch_vtable_20_u32(object, argument);
}

void default_virtual_30(void* object, std::uint32_t argument) noexcept {
  dispatch_vtable_u32_at(object, 0x30U, argument);
}

void default_virtual_34(void* object, std::uint32_t argument) noexcept {
  dispatch_vtable_u32_at(object, 0x34U, argument);
}

void default_virtual_38(void* object, std::uint32_t argument) noexcept {
  dispatch_vtable_u32_at(object, 0x38U, argument);
}

void default_virtual_40(void* object) noexcept {
  dispatch_vtable_noargs_at(object, 0x40U);
}

std::uint32_t default_virtual_48(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  return dispatch_vtable_u32x3_return_at(object, 0x48U, first, second, third);
}

std::uint32_t default_virtual_4c(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  return dispatch_vtable_u32x3_return_at(object, 0x4cU, first, second, third);
}

void default_virtual_50(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  (void)dispatch_vtable_u32x3_return_at(object, 0x50U, first, second, third);
}

std::uint32_t default_secondary_10(
    void* object, std::uint32_t argument) noexcept {
  auto* const secondary =
      static_cast<std::uint8_t*>(object) + 0x40U;
  return dispatch_vtable_u32_return_at(secondary, 0x10U, argument);
}

void __fastcall default_apply_palette(
    void* palette_state, void*, void* device_context, int background) noexcept {
  using Entry = void (__fastcall*)(void*, void*, void*, int) noexcept;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0040B540U))(
      palette_state, nullptr, device_context, background);
}

void __fastcall default_draw_panel(
    void* object, void*, void* device_context) noexcept {
  draw_action_panel_rows_4649af(object, nullptr, device_context);
}

void* __cdecl default_find_child_at_origin(void* parent) noexcept {
  const POINT origin{0, 0};
  return ::ChildWindowFromPoint(static_cast<HWND>(parent), origin);
}

void __fastcall default_attach_child(
    void* secondary, void*, void* child) noexcept {
  install_window_tracker_46280a(
      secondary, nullptr, static_cast<std::uint32_t>(
                              reinterpret_cast<std::uintptr_t>(child)));
}

void __fastcall default_destroy_action_object(
    void* object, void*) noexcept {
  using Entry = void (__fastcall*)(void*, void*) noexcept;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0040ACBCU))(
      object, nullptr);
}

void __cdecl default_destroy_action_objects(
    void* base, std::uint32_t stride, std::int32_t count,
    ActionPanelRuntimeObjectDestroyEntry destroy) noexcept {
  destroy_object_range_reverse_4814e0(
      base, stride, count,
      reinterpret_cast<ObjectDestructor>(destroy));
}

void* __stdcall default_get_secondary_window(void* object) noexcept {
  return field_pointer(object, kSecondaryWindowOffset);
}

std::int32_t __stdcall default_is_window(void* window) noexcept {
  return ::IsWindow(static_cast<HWND>(window));
}

std::int32_t __stdcall default_get_client_rect(
    void* window, void* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         static_cast<RECT*>(rectangle));
}

void __fastcall default_begin_suppressed_layout(
    void* object, void*, std::uint32_t first, std::uint32_t second) noexcept {
  using Entry = void (__fastcall*)(void*, void*, std::uint32_t,
                                  std::uint32_t) noexcept;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00463D83U))(
      object, nullptr, first, second);
}

void __fastcall default_end_suppressed_layout(
    void* object, void*, std::uint32_t argument) noexcept {
  using Entry = void (__fastcall*)(void*, void*, std::uint32_t) noexcept;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00463DFAU))(
      object, nullptr, argument);
}

void __fastcall default_draw_action_row(
    void* object, void*, void* device_context, std::uint32_t row_index,
    std::uint32_t row_color) noexcept {
  using Entry = void (__fastcall*)(void*, void*, void*, std::uint32_t,
                                  std::uint32_t) noexcept;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x004646AFU))(
      object, nullptr, device_context, row_index, row_color);
}

std::uint32_t __stdcall default_set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  return ::SetTextColor(static_cast<HDC>(device_context), color);
}

std::int32_t __stdcall default_show_scroll_bar(
    void* window, int bar, std::int32_t show) noexcept {
  return ::ShowScrollBar(static_cast<HWND>(window), bar, show);
}

std::int32_t __stdcall default_get_window_rect(
    void* window, void* rectangle) noexcept {
  return ::GetWindowRect(static_cast<HWND>(window),
                         static_cast<RECT*>(rectangle));
}

std::int32_t __stdcall default_set_window_pos(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept {
  return ::SetWindowPos(static_cast<HWND>(window),
                        static_cast<HWND>(insert_after), x, y, width, height,
                        flags);
}

std::int32_t __stdcall default_lock_window_update(void* window) noexcept {
  return ::LockWindowUpdate(static_cast<HWND>(window));
}

void* __cdecl default_find_dialog_owner(void* window) noexcept {
  using Entry = void* (__cdecl*)(void*) noexcept;
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0046E7E6U))(
      window);
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

std::int32_t __stdcall default_destroy_window(void* window) noexcept {
  return ::DestroyWindow(static_cast<HWND>(window));
}

void __cdecl default_repaint_action_window(
    void* window, std::uint32_t context) noexcept {
  (void)context;
  repaint_window_47257e(window);
}

void __fastcall default_play_action_direct_sound(
    void* state, void*, std::uint32_t sound) noexcept {
  play_direct_sound_forced_4746ad(
      static_cast<DirectSoundState*>(state), nullptr,
      static_cast<std::int32_t>(sound));
}

constexpr ActionPanelRuntimeDependencies kDefaultDependencies = {
    &default_free_block,
    &default_send_message,
    &default_update_window,
    &default_get_cursor_position,
    &default_window_from_point,
    &default_screen_to_client,
    &default_panel_available,
    &default_current_item,
    &default_item_count,
    &default_get_capture,
    &default_release_capture,
    &default_set_capture,
    &default_get_window_long,
    &default_get_active_window,
    &default_get_parent,
    &default_set_focus,
    &default_virtual_04,
    &default_virtual_08,
    &default_virtual_10,
    &default_virtual_20,
    &default_virtual_30,
    &default_virtual_34,
    &default_virtual_38,
    &default_virtual_40,
    &default_virtual_48,
    &default_virtual_4c,
    &default_virtual_50,
    &default_secondary_10,
    &default_apply_palette,
    &default_draw_panel,
    &default_find_child_at_origin,
    &default_attach_child,
    &default_destroy_action_object,
    &default_destroy_action_objects,
    &default_get_secondary_window,
    &default_is_window,
    &default_get_client_rect,
    &default_begin_suppressed_layout,
    &default_end_suppressed_layout,
    &default_draw_action_row,
    &default_set_text_color,
    &default_show_scroll_bar,
    &default_get_window_rect,
    &default_set_window_pos,
    &default_lock_window_update,
    &default_find_dialog_owner,
    &default_show_window,
    &default_destroy_window,
    &default_repaint_action_window,
    &default_play_action_direct_sound,
};

ActionPanelRuntimeDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionPanelRuntimeDependencies& action_panel_runtime_dependencies() noexcept {
  return dependencies;
}

void reset_action_panel_runtime_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall find_action_item_by_value_463fda(
    void* object, void*, std::uint32_t value) noexcept {
  // The native frame leaves the middle dword uninitialized. Preserve that
  // shape without manufacturing a value the control never receives.
  std::array<std::uint32_t, 3> request;
  request[0] = 1U;
  request[2] = value;
  return static_cast<std::uint32_t>(dependencies.send_message(
      field_pointer(object, kControlWindowOffset), 0x100dU, 0xffffffffU,
      static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(
          request.data()))));
}

bool __fastcall redraw_action_item_by_value_464060(
    void* object, void*, std::uint32_t value) noexcept {
  auto& hooks = dependencies;
  const auto index = find_action_item_by_value_463fda(object, nullptr, value);
  if (index == 0xffffffffU) return false;
  void* const window = field_pointer(object, kControlWindowOffset);
  (void)hooks.send_message(window, 0x1015U, index, index);
  (void)hooks.update_window(window);
  return true;
}

bool __fastcall delete_action_item_by_value_463dfa(
    void* object, void*, std::uint32_t value) noexcept {
  auto& hooks = dependencies;
  const auto index = find_action_item_by_value_463fda(object, nullptr, value);
  if (index == 0xffffffffU) return false;
  begin_action_panel_update_463f36(object, nullptr);
  void* const window = field_pointer(object, kControlWindowOffset);
  (void)hooks.send_message(window, 0x1008U, index, 0);
  (void)hooks.send_message(window, 0x102aU, index, 0);
  end_action_panel_update_463f67(object, nullptr);
  return true;
}

std::uint32_t __fastcall handle_action_panel_cursor_4644a6(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  std::array<std::int32_t, 2> point{};
  (void)hooks.get_cursor_position(point.data());
  void* const window = field_pointer(object, kControlWindowOffset);
  if (hooks.window_from_point(point[0], point[1]) != window) {
    return 0xffffffffU;
  }
  if (hooks.screen_to_client(window, point.data()) == 0) {
    return 0xffffffffU;
  }
  std::array<std::int32_t, 4> rectangle{};
  (void)layout_action_panel_rectangle_464239(object, nullptr,
                                             rectangle.data());
  if (point[1] < rectangle[1]) return 0xffffffffU;
  const auto message_result = hooks.send_message(
      window, 0x1012U, 0,
      static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(
          point.data())));
  // The shipped function overwrites EAX from an uninitialized stack local on
  // this path. Keep the control result as a deterministic stand-in; callers
  // cannot observe a stable native success value.
  return static_cast<std::uint32_t>(message_result);
}

std::uint32_t __fastcall find_action_panel_selected_item_464535(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  std::uint32_t item = 0;
  while (static_cast<std::int32_t>(item) <
             static_cast<std::int32_t>(hooks.item_count(object, nullptr)) &&
         hooks.send_message(field_pointer(object, kControlWindowOffset),
                            0x102cU, static_cast<std::uintptr_t>(item), 2) !=
             2) {
    ++item;
  }
  if (item == hooks.item_count(object, nullptr)) item = 0xffffffffU;
  return item;
}

void __fastcall draw_action_panel_item_464599(
    void* object, void*, void* item) noexcept {
  auto& hooks = dependencies;
  const std::uint32_t item_index = read_field<std::uint32_t>(item, 0x08U);
  void* const device_context = field_pointer(item, 0x18U);
  const bool selected =
      hooks.send_message(field_pointer(object, kControlWindowOffset), 0x102cU,
                         item_index, 2) == 2;
  const bool has_value = hooks.virtual_20(object, item_index) != 0U;

  if (selected) {
    if (has_value) {
      (void)hooks.set_text_color(device_context, 0x00ffffffU);
      write_field<std::uint32_t>(
          object, 0x3cU, read_field<std::uint32_t>(object, 0x38U));
    } else {
      (void)hooks.set_text_color(device_context, 0x01000018U);
      write_field<std::uint32_t>(object, 0x3cU, 0x01000014U);
    }
  } else {
    const std::uint32_t parity = item_index % 2U;
    if (has_value) {
      (void)hooks.set_text_color(
          device_context,
          read_field<std::uint32_t>(object, 0x30U + parity * 4U));
    } else {
      (void)hooks.set_text_color(device_context, 0x01000018U);
    }
    write_field<std::uint32_t>(
        object, 0x3cU,
        read_field<std::uint32_t>(object, 0x28U + parity * 4U));
  }

  hooks.draw_action_row(object, nullptr, device_context, item_index,
                        read_field<std::uint32_t>(object, 0x3cU));
}

std::int32_t __fastcall resize_action_panel_4643df(
    void* object, void*, std::int32_t rows) noexcept {
  auto& hooks = dependencies;
  void* const control = field_pointer(object, kControlWindowOffset);
  (void)hooks.show_scroll_bar(control, 0, 0);

  std::array<std::uint8_t, 0x10> client{};
  (void)hooks.get_client_rect(control, client.data());
  std::int32_t delta = 0;

  std::array<std::uint8_t, 0x10> layout{};
  if (layout_action_panel_rectangle_464239(object, nullptr,
                                           layout.data()) == 0) {
    return delta;
  }

  const std::int32_t row_height =
      read_field<std::int32_t>(layout.data(), 0x0cU) -
      read_field<std::int32_t>(layout.data(), 0x04U);
  const std::int32_t client_height =
      read_field<std::int32_t>(client.data(), 0x0cU) -
      read_field<std::int32_t>(client.data(), 0x04U);
  const std::int32_t uncovered =
      client_height - read_field<std::int32_t>(layout.data(), 0x04U);

  if (rows < 1) {
    delta = (uncovered / row_height) * row_height - uncovered;
  } else {
    delta = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(rows) *
            static_cast<std::uint32_t>(row_height) -
        static_cast<std::uint32_t>(uncovered));
  }

  (void)hooks.get_window_rect(control, client.data());
  const std::int32_t width =
      read_field<std::int32_t>(client.data(), 0x08U) -
      read_field<std::int32_t>(client.data(), 0x00U);
  const std::int32_t height = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(
          read_field<std::int32_t>(client.data(), 0x0cU) -
          read_field<std::int32_t>(client.data(), 0x04U)) +
      static_cast<std::uint32_t>(delta));
  (void)hooks.set_window_pos(control, nullptr, 0, 0, width, height, 0x000eU);
  return delta;
}

void __fastcall notify_action_panel_changed(void* object, void*) noexcept {
  auto& hooks = dependencies;
  (void)hooks.send_message(field_pointer(object, kControlWindowOffset),
                           0x102aU, 0U, 0);
}

std::uint32_t __fastcall action_panel_available_463ecd(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  void* window = field_pointer(object, kDialogWindowOffset);
  while ((static_cast<std::uint32_t>(
              hooks.get_window_long(window, -0x10)) &
          0x40000000U) == 0x40000000U) {
    window = hooks.get_parent(window);
  }

  if (read_field<std::int32_t>(object, kCaptureDepthOffset) == 0 &&
      hooks.find_dialog_owner(window) == nullptr) {
    return 1U;
  }
  return 0U;
}

void __fastcall attach_action_window_child_463636(
    void* object, void*, void* child) noexcept {
  dependencies.attach_child(object, nullptr, child);
}

void __fastcall destroy_action_window_46364f(void* object, void*) noexcept {
  (void)dependencies.destroy_window(field_pointer(object, 0x08U));
  write_field<std::uint32_t>(object, kDialogWindowOffset, 0U);
  write_field<std::uint32_t>(object, kControlWindowOffset, 0U);
}

std::uint32_t __fastcall route_action_window_message_463691(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  auto& hooks = dependencies;
  void* const window = field_pointer(object, 0x08U);

  if (message == 5U) {
    const std::int32_t dialog_height =
        read_field<std::int32_t>(object, kDialogWindowOffset);
    if (dialog_height > 0) {
      std::array<std::uint8_t, 0x10> client{};
      (void)hooks.get_client_rect(hooks.get_parent(window), client.data());
      const auto width = static_cast<std::uint32_t>(
          read_field<std::int32_t>(client.data(), 0x08U)) -
          static_cast<std::uint32_t>(
              read_field<std::int32_t>(client.data(), 0x00U));
      const auto requested_width = lparam & 0xffffU;
      const auto requested_height = lparam >> 16U;
      const auto expected_height =
          static_cast<std::uint32_t>(dialog_height) - 2U;
      if (requested_width != width ||
          requested_height != expected_height) {
        (void)hooks.set_window_pos(
            window, nullptr, 0, 0, static_cast<std::int32_t>(width),
            dialog_height, 6U);
      }
      return 0U;
    }
  } else if (message == 0x201U) {
    const std::uint32_t result =
        hooks.virtual_04(object, message, wparam, lparam);
    const std::int32_t count = read_field<std::int32_t>(
        object, kArrayLengthOffset);
    const auto* records = static_cast<const std::uint8_t*>(
        field_pointer(object, kActionRecordArrayOffset));
    for (std::int32_t index = 0; index < count; ++index) {
      const std::uint32_t control = read_field<std::uint32_t>(
          records, static_cast<std::size_t>(index) * 0x14U + 4U);
      if (control != 0U &&
          hooks.send_message(window, 0x40bU, control, 0) != 0) {
        hooks.play_direct_sound(
            reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004b69b0U)),
            nullptr, 0U);
        break;
      }
    }
    return result;
  } else if (message == 0x311U) {
    hooks.repaint_window(window, wparam);
  }

  return hooks.virtual_04(object, message, wparam, lparam);
}

void __fastcall set_action_window_visible_46305a(
    void* object, void*, std::int32_t visible) noexcept {
  dependencies.show_window(
      field_pointer(object, 0x08U), visible == 0 ? 0 : 5);
}

void __fastcall begin_action_panel_capture_463e67(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  const auto depth = static_cast<std::uint32_t>(
      read_field<std::int32_t>(object, kCaptureDepthOffset) + 1);
  write_field<std::uint32_t>(object, kCaptureDepthOffset, depth);
  if (hooks.get_capture() ==
      field_pointer(object, kControlWindowOffset)) {
    (void)hooks.release_capture();
  }
}

void __fastcall begin_action_panel_update_463f36(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  const auto previous = read_field<std::int32_t>(
      object, kWindowUpdateDepthOffset);
  write_field<std::uint32_t>(
      object, kWindowUpdateDepthOffset,
      static_cast<std::uint32_t>(previous + 1));
  if (previous == 0) {
    (void)hooks.lock_window_update(
        field_pointer(object, kDialogWindowOffset));
  }
}

void __fastcall end_action_panel_update_463f67(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  const auto depth = static_cast<std::int32_t>(
      read_field<std::uint32_t>(object, kWindowUpdateDepthOffset) - 1U);
  write_field<std::uint32_t>(
      object, kWindowUpdateDepthOffset, static_cast<std::uint32_t>(depth));
  if (depth < 1) {
    write_field<std::uint32_t>(object, kWindowUpdateDepthOffset, 0U);
    (void)hooks.lock_window_update(nullptr);
  }
}

void __fastcall reset_action_panel_state_464fef(void* object, void*) noexcept {
  auto& hooks = dependencies;
  write_field<std::uintptr_t>(object, kDialogWindowOffset, 0U);
  write_field<std::uintptr_t>(object, kControlWindowOffset, 0U);
  write_field<std::uint8_t>(object, kArrayLengthOffset, 0U);
  void* const array = field_pointer(object, kArrayPointerOffset);
  if (array != nullptr) hooks.free_block(array);
  write_field<std::uintptr_t>(object, kArrayPointerOffset, 0U);
  write_field<std::uint32_t>(object, kPreviousItemOffset, 0xffffffffU);
  write_field<std::uint32_t>(object, kCaptureDepthOffset, 0U);
}

void __fastcall update_action_panel_item_464e1f(
    void* object, void*, std::int32_t item_index) noexcept {
  auto& hooks = dependencies;
  const auto previous_was_selected = static_cast<std::uint32_t>(
      read_field<std::int32_t>(object, kPreviousItemOffset) == item_index);
  const auto* const array = reinterpret_cast<const std::uint32_t*>(
      field_pointer(object, kArrayPointerOffset));
  const auto item_value = array[static_cast<std::uint32_t>(item_index)];

  struct Request {
    void* object;
    std::uint32_t selected;
    std::uint32_t item_value;
  } request{object, previous_was_selected, item_value};

  (void)hooks.send_message(field_pointer(object, kControlWindowOffset),
                           0x1030U,
                           reinterpret_cast<std::uintptr_t>(&request),
                           0x0046cfc3);
  write_field<std::uint32_t>(
      object, kPreviousItemOffset,
      previous_was_selected != 0U ? 0xffffffffU
                                  : static_cast<std::uint32_t>(item_index));
}

void __fastcall select_action_panel_current_item_464f8e(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  if (hooks.panel_available(object, nullptr) == 0U) return;
  const auto item = hooks.current_item(object, nullptr);
  if (static_cast<std::int32_t>(item) < 0) return;

  std::array<std::uint8_t, 0x14> request{};
  write_field<std::uint32_t>(request.data(), 0x0cU, 0U);
  write_field<std::uint32_t>(request.data(), 0x10U, 3U);
  (void)hooks.send_message(field_pointer(object, kControlWindowOffset),
                           0x102bU, static_cast<std::uintptr_t>(item),
                           reinterpret_cast<std::uintptr_t>(request.data()));
  hooks.virtual_30(object, 0xffffffffU);
}

std::uint32_t __fastcall validate_action_panel_capture_465225(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  void* const control = field_pointer(object, kControlWindowOffset);
  if (hooks.get_capture() != control) return 0U;

  const auto item = hooks.virtual_10(object);
  if (static_cast<std::int32_t>(item) < 0) {
    (void)hooks.release_capture();
    hooks.virtual_40(object);
    return 0U;
  }

  const auto state = hooks.send_message(
      control, 0x102cU, static_cast<std::uintptr_t>(item), 2);
  if (state != 2) {
    std::array<std::uint8_t, 0x14> request{};
    write_field<std::uint32_t>(request.data(), 0x0cU, 3U);
    write_field<std::uint32_t>(request.data(), 0x10U, 3U);
    (void)hooks.send_message(control, 0x102bU,
                             static_cast<std::uintptr_t>(item),
                             reinterpret_cast<std::uintptr_t>(request.data()));
  }
  return 1U;
}

std::uint32_t __fastcall handle_action_panel_pointer_464e90(
    void* object, void*, void* pointer_window, std::uint32_t key_flags,
    std::uint16_t area_code) noexcept {
  auto& hooks = dependencies;
  // The native sequence masks to 16 bits and then compares against the full
  // 32-bit -1 value, so this first guard is unreachable. Preserve that exact
  // comparison rather than the seemingly equivalent 0xffff comparison.
  const std::uint32_t masked_key_flags = key_flags & 0xffffU;
  if (masked_key_flags == 0xffffffffU ||
      hooks.panel_available(object, nullptr) == 0U) {
    return 0U;
  }

  const auto cleanup = [&]() noexcept {
    hooks.virtual_40(object);
    if (area_code == 0x205U) hooks.virtual_38(object, 0xffffffffU);
  };

  void* const control = field_pointer(object, kControlWindowOffset);
  if (pointer_window != control) {
    cleanup();
    return 0U;
  }

  const auto item = hooks.virtual_10(object);
  if (static_cast<std::int32_t>(item) < 0) {
    cleanup();
    return 0U;
  }

  const auto state = hooks.send_message(
      control, 0x102cU, static_cast<std::uintptr_t>(item), 2);
  if (state != 2) {
    std::array<std::uint8_t, 0x14> request{};
    write_field<std::uint32_t>(request.data(), 0x0cU, 3U);
    write_field<std::uint32_t>(request.data(), 0x10U, 3U);
    (void)hooks.send_message(control, 0x102bU,
                             static_cast<std::uintptr_t>(item),
                             reinterpret_cast<std::uintptr_t>(request.data()));
  }
  (void)hooks.set_capture(control);
  return 1U;
}

void __fastcall relay_action_panel_pointer_4652b9(
    void* object, void*, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  auto& hooks = dependencies;
  void* top_level = field_pointer(object, kDialogWindowOffset);
  while ((static_cast<std::uint32_t>(
              hooks.get_window_long(top_level, -0x10)) &
          0x40000000U) == 0x40000000U) {
    top_level = hooks.get_parent(top_level);
  }

  if (hooks.get_active_window() != top_level ||
      hooks.panel_available(object, nullptr) == 0U) {
    (void)hooks.send_message(top_level, message, wparam, lparam);
    return;
  }

  const auto item = hooks.virtual_10(object);
  write_field<std::uint32_t>(
      object, kCaptureDepthOffset,
      read_field<std::uint32_t>(object, kCaptureDepthOffset) + 1U);
  if (hooks.get_capture() == field_pointer(object, kControlWindowOffset)) {
    (void)hooks.release_capture();
  }

  if (message == 0x202U) {
    if (hooks.virtual_20(object, item) != 0U) {
      hooks.virtual_34(object, item);
    }
  } else if (message == 0x205U) {
    hooks.virtual_38(object, item);
  }

  std::uint32_t depth =
      read_field<std::uint32_t>(object, kCaptureDepthOffset) - 1U;
  write_field<std::uint32_t>(object, kCaptureDepthOffset, depth);
  if (static_cast<std::int32_t>(depth) < 1) {
    write_field<std::uint32_t>(object, kCaptureDepthOffset, 0U);
    hooks.virtual_40(object);
  }
}

std::uint32_t __fastcall dispatch_action_panel_input_465053(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  auto& hooks = dependencies;
  std::uint32_t result = 0;

  if (message <= 0x20U) {
    if (message == 0x20U) {
      result = hooks.virtual_48(object, wparam, lparam & 0xffffU,
                                lparam >> 16U);
    } else if (message == 0x14U) {
      result = hooks.virtual_08(object, wparam);
    }
  } else if (message <= 0x4eU) {
    if (message == 0x4eU) {
      const auto* const fields =
          reinterpret_cast<const std::uint32_t*>(
              static_cast<std::uintptr_t>(lparam));
      const auto value = fields[2];
      if (value == 0xfffffeccU ||
          (value > 0xfffffecdU && value <= 0xfffffecfU)) {
        return 1U;
      }
    } else if (message == 0x2bU) {
      const auto* const fields =
          reinterpret_cast<const std::uint32_t*>(
              static_cast<std::uintptr_t>(lparam));
      if (fields[0] == 100U) {
        result = hooks.secondary_10(object, lparam);
      }
    }
  } else {
    switch (message - 0x200U) {
      case 0:
        result = hooks.virtual_4c(object, wparam, lparam & 0xffffU,
                                  lparam >> 16U);
        break;
      case 1:
      case 4:
        if (hooks.panel_available(object, nullptr) != 0U) {
          (void)hooks.set_focus(field_pointer(object, kControlWindowOffset));
        }
        return 0U;
      case 2:
      case 5:
        hooks.virtual_50(object, message, wparam, lparam);
        break;
      default:
        break;
    }
  }

  if (result != 0U) return 1U;
  return hooks.virtual_04(object, message, wparam, lparam);
}

std::uint32_t __fastcall paint_action_panel_4651f7(
    void* object, void*, void* device_context) noexcept {
  auto& hooks = dependencies;
  hooks.apply_palette(reinterpret_cast<void*>(0x00492E08U), nullptr,
                      device_context, 1);
  hooks.draw_panel(object, nullptr, device_context);
  return 1U;
}

void __cdecl destroy_fixed_action_panel_objects_464994() noexcept {
  auto& hooks = dependencies;
  hooks.destroy_action_objects(
      reinterpret_cast<void*>(0x004B6168U), 0x10cU, 4,
      hooks.destroy_action_object);
}

void __fastcall attach_action_child_at_origin_464a44(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  void* const control = field_pointer(object, kControlWindowOffset);
  void* const child = hooks.find_child_at_origin(control);
  if (child != nullptr && child != control) {
    hooks.attach_child(static_cast<std::uint8_t*>(object) + 0x40U, nullptr,
                       child);
  }
}

std::intptr_t __fastcall query_action_panel_item_count_46400e(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  void* const control = field_pointer(object, kControlWindowOffset);
  if (hooks.item_count(object, nullptr) == 0U) return 0;
  return hooks.send_message(control, 0x1027U, 0, 0);
}

std::intptr_t __fastcall layout_action_panel_rectangle_464239(
    void* object, void*, void* rectangle) noexcept {
  auto& hooks = dependencies;
  void* const control = field_pointer(object, kControlWindowOffset);
  const auto first_result = hooks.send_message(control, 0x1004U, 0, 0);
  std::uint32_t count = 0;

  if (first_result == 0) {
    const auto height =
        read_field<std::int32_t>(object, kCachedHeightOffset);
    if (height > 0) {
      void* const secondary = hooks.get_secondary_window(object);
      if (hooks.is_window(secondary) == 0) {
        (void)hooks.get_client_rect(hooks.get_secondary_window(object),
                                    rectangle);
        write_field<std::int32_t>(
            rectangle, 0x0cU,
            read_field<std::int32_t>(rectangle, 0x04U));
      } else {
        (void)hooks.get_client_rect(secondary, rectangle);
        write_field<std::int32_t>(
            rectangle, 0x04U,
            read_field<std::int32_t>(rectangle, 0x0cU));
      }
      write_field<std::int32_t>(
          rectangle, 0x0cU,
          read_field<std::int32_t>(rectangle, 0x0cU) + height);
      return 1;
    }
    hooks.begin_suppressed_layout(object, nullptr, 0U, 0U);
  } else {
    count = static_cast<std::uint32_t>(
        query_action_panel_item_count_46400e(object, nullptr));
  }

  if (rectangle != nullptr) {
    write_field<std::int32_t>(rectangle, 0U, 0);
  }
  const auto result = hooks.send_message(
      control, 0x100eU, static_cast<std::uintptr_t>(count),
      reinterpret_cast<std::intptr_t>(rectangle));
  if (result != 0 && rectangle != nullptr) {
    write_field<std::int32_t>(
        object, kCachedHeightOffset,
        read_field<std::int32_t>(rectangle, 0x0cU) -
            read_field<std::int32_t>(rectangle, 0x04U));
  }
  if (first_result == 0) {
    hooks.end_suppressed_layout(object, nullptr, 0U);
  }
  return result;
}

void __fastcall draw_action_panel_rows_4649af(
    void* object, void*, void* device_context) noexcept {
  auto& hooks = dependencies;
  std::array<std::uint8_t, 0x10> client{};
  std::array<std::uint8_t, 0x10> row{};
  (void)hooks.get_client_rect(field_pointer(object, kControlWindowOffset),
                             client.data());
  (void)layout_action_panel_rectangle_464239(object, nullptr, row.data());

  const auto row_height =
      read_field<std::int32_t>(row.data(), 0x0cU) -
      read_field<std::int32_t>(row.data(), 0x04U);
  std::int32_t row_index = static_cast<std::int32_t>(
      query_action_panel_item_count_46400e(object, nullptr));

  const auto numerator = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(
          read_field<std::int32_t>(client.data(), 0x0cU) -
          read_field<std::int32_t>(row.data(), 0x04U)) +
      static_cast<std::uint32_t>(row_height) - 1U);
  const auto extra_rows = numerator / row_height;
  const auto end_row = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(row_index) +
      static_cast<std::uint32_t>(extra_rows));

  while (row_index < end_row) {
    const auto unsigned_index = static_cast<std::uint32_t>(row_index);
    const std::uint32_t sign =
        (unsigned_index & 0x80000000U) != 0U ? 0xffffffffU : 0U;
    const std::uint32_t parity =
        ((unsigned_index ^ sign) - sign) & 1U;
    const auto color_index = static_cast<std::int32_t>(
        static_cast<std::uint32_t>((parity ^ sign) - sign));
    const auto color = read_field<std::uint32_t>(
        object, static_cast<std::size_t>(0x28 +
                                         static_cast<std::ptrdiff_t>(
                                             color_index) * 4));
    hooks.draw_action_row(object, nullptr, device_context,
                          unsigned_index, color);
    row_index = static_cast<std::int32_t>(unsigned_index + 1U);
  }
}

}  // namespace caocao::native
