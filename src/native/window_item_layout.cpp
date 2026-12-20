#include <caocao/native/window_item_layout.hpp>

#include <caocao/native/dialog_session.hpp>
#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/draw_state_wrappers.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/item_label.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/resource_bridge_wrappers.hpp>
#include <caocao/native/window_client_rectangle.hpp>
#include <caocao/native/window_transition.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstring>

namespace caocao::native {
namespace {

std::int32_t __stdcall system_is_window(void* window) noexcept {
  return ::IsWindow(static_cast<HWND>(window));
}

std::int32_t __stdcall system_get_window_rectangle(
    void* window, NativeLayoutRectangle* rectangle) noexcept {
  return ::GetWindowRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall system_get_client_rectangle(
    void* window, NativeLayoutRectangle* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall system_set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  return ::SetWindowPos(static_cast<HWND>(window),
                        static_cast<HWND>(insert_after), x, y, width, height,
                        flags);
}

std::uint32_t __cdecl system_query_resource(
    std::uint32_t identifier) noexcept {
  return resource_bridge_dependencies().query_41a284(identifier);
}

NativeLayoutSize* __fastcall system_measure_item(
    void* receiver, void*, NativeLayoutSize* size) noexcept {
  return measure_item_470431(receiver, nullptr, size);
}

void* __stdcall system_get_dialog_item(
    void* parent, std::int32_t identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(parent), identifier);
}

void __fastcall system_install_window_tracker(
    void* holder, void*, void* window) noexcept {
  install_window_tracker_46280a(
      holder, nullptr,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window)));
}

std::uint32_t __fastcall system_read_record_byte(
    void* record, void*) noexcept {
  return field_u8_472c70(record);
}

std::uint32_t __fastcall system_read_global_u32(
    void* object, void*) noexcept {
  return field_u32_45f670(object);
}

void __fastcall system_move_window_image(
    void* object, void*, std::uint32_t image_list,
    std::uint32_t image) noexcept {
  move_window_image_46341d(object, nullptr, image_list, image);
}

void __fastcall unimplemented_populate_panel_40c843(
    void*, void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept {}

void __fastcall system_draw_item_state(
    void* receiver, void*, void* device_context, void* window) noexcept {
  (void)draw_state_7158b_40e340(
      receiver, nullptr,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          device_context)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window)));
}

void* __fastcall system_initialize_render_block(
    void* block, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t count) noexcept {
  return initialize_render_block_4613f3(
      block, nullptr, first, second, third, count);
}

void __fastcall unimplemented_render_styled_text_46146f(
    void*, void*, void*, NativeLayoutRectangle*, void*,
    std::uint32_t) noexcept {}

void __fastcall system_set_activation(
    void* receiver, std::int32_t value) noexcept {
  set_item_activation_47024b(receiver, value);
}

std::uint32_t __fastcall system_read_state(void* receiver, void*) noexcept {
  return field_u32_472840(receiver);
}

void __cdecl unimplemented_notify_40bef7(
    void*, std::uint32_t, std::uint8_t, std::uint8_t) noexcept {}

std::uint32_t __fastcall system_dispatch_base(
    void* receiver, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  auto const* const vtable = *reinterpret_cast<void* const* const*>(receiver);
  const auto dispatch = reinterpret_cast<WindowLayoutDispatchBaseEntry>(
      vtable[1]);
  return dispatch(receiver, nullptr, message, wparam, lparam);
}

void* __stdcall system_get_capture() noexcept {
  return ::GetCapture();
}

void* __stdcall system_set_capture(void* window) noexcept {
  return ::SetCapture(static_cast<HWND>(window));
}

std::int32_t __stdcall system_release_capture() noexcept {
  return ::ReleaseCapture();
}

std::int32_t __stdcall system_client_to_screen(
    void* window, NativeLayoutPoint* point) noexcept {
  return ::ClientToScreen(static_cast<HWND>(window),
                          reinterpret_cast<POINT*>(point));
}

std::int32_t __stdcall system_point_in_rectangle(
    const NativeLayoutRectangle* rectangle,
    const NativeLayoutPoint* point) noexcept {
  return ::PtInRect(reinterpret_cast<const RECT*>(rectangle),
                    *reinterpret_cast<const POINT*>(point));
}

std::int32_t __stdcall system_set_dialog_item_text(
    void* dialog, std::int32_t identifier, const char* text) noexcept {
  return ::SetDlgItemTextA(static_cast<HWND>(dialog), identifier, text);
}

std::int32_t __stdcall system_enable_window(
    void* window, std::int32_t enabled) noexcept {
  return ::EnableWindow(static_cast<HWND>(window), enabled);
}

std::int32_t __cdecl system_format_text(
    char* output, const char* format, std::uint32_t first,
    std::uint32_t second) noexcept {
  return ::wsprintfA(output, format, first, second);
}

std::uint32_t __fastcall system_record_visible(void* record, void*) noexcept {
  return record_byte_18(static_cast<const std::uint8_t*>(record));
}

std::intptr_t __fastcall system_open_item(
    void* slot, void*, std::uint32_t ordinal, std::uint32_t item_index,
    void* parent) noexcept {
  return open_dialog_4701fb(slot, nullptr, ordinal, item_index, parent);
}

std::int32_t __stdcall system_set_scroll_position(
    void* window, std::int32_t bar, std::int32_t position,
    std::int32_t redraw) noexcept {
  return ::SetScrollPos(static_cast<HWND>(window), bar, position, redraw);
}

std::int32_t __cdecl system_get_client_in_parent(
    void* window, NativeLayoutRectangle* rectangle) noexcept {
  return get_client_rectangle_in_parent_461b6a(
      window, reinterpret_cast<NativeClientRectangle*>(rectangle));
}

void* __stdcall system_get_parent(void* window) noexcept {
  return static_cast<void*>(::GetParent(static_cast<HWND>(window)));
}

std::int32_t __stdcall system_move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  return ::MoveWindow(static_cast<HWND>(window), x, y, width, height, repaint);
}

const WindowItemLayoutDependencies kDefaultDependencies{
    &system_is_window,
    &system_get_window_rectangle,
    &system_get_client_rectangle,
    &system_set_window_position,
    &system_query_resource,
    &system_measure_item,
    &system_get_dialog_item,
    &system_install_window_tracker,
    &system_read_record_byte,
    &system_read_global_u32,
    &system_move_window_image,
    &unimplemented_populate_panel_40c843,
    &system_draw_item_state,
    &system_initialize_render_block,
    &unimplemented_render_styled_text_46146f,
    &system_set_activation,
    &system_read_state,
    &unimplemented_notify_40bef7,
    &system_dispatch_base,
    &system_get_capture,
    &system_set_capture,
    &system_release_capture,
    &system_client_to_screen,
    &system_point_in_rectangle,
    &system_set_dialog_item_text,
    &system_enable_window,
    &system_format_text,
    &format_item_label_461ef3,
    &system_record_visible,
    &system_open_item,
    &system_set_scroll_position,
    &system_get_client_in_parent,
    &system_get_parent,
    &system_move_window,
};

WindowItemLayoutDependencies dependencies = kDefaultDependencies;

std::int32_t read_i32(const void* receiver, std::uintptr_t offset) noexcept {
  std::int32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(receiver) + offset,
              sizeof(value));
  return value;
}

void* read_pointer(const void* receiver, std::uintptr_t offset) noexcept {
  void* value = nullptr;
  std::memcpy(&value, static_cast<const std::uint8_t*>(receiver) + offset,
              sizeof(value));
  return value;
}

std::uint8_t read_u8(const void* receiver, std::uintptr_t offset) noexcept {
  return static_cast<const std::uint8_t*>(receiver)[offset];
}

void write_i32(void* receiver, std::uintptr_t offset,
               std::int32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(receiver) + offset, &value,
              sizeof(value));
}

std::int32_t subtract_i32(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) - static_cast<std::uint32_t>(right));
}

std::int32_t add_i32(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

std::int32_t multiply_i32(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) * static_cast<std::uint32_t>(right));
}

std::int32_t divide_i32_by_two_floor(std::int32_t value) noexcept {
  if (value >= 0) return value / 2;
  return -((-(value + 1)) / 2) - 1;
}

void* native_address(std::uint32_t address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

}  // namespace

WindowItemLayoutDependencies& window_item_layout_dependencies() noexcept {
  return dependencies;
}

void reset_window_item_layout_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall move_item_4703f5(
    void* receiver, void*, std::int32_t x, std::int32_t y) noexcept {
  write_i32(receiver, 0x18U, x);
  write_i32(receiver, 0x1cU, y);
  (void)dependencies.set_window_position(
      read_pointer(receiver, 0x04U), nullptr, x, y, 0, 0, 5U);
}

NativeLayoutSize* __fastcall measure_item_470431(
    void* receiver, void*, NativeLayoutSize* size) noexcept {
  size->width = 0;
  size->height = 0;
  const auto window = read_pointer(receiver, 0x04U);
  if (dependencies.is_window(window) != 0) {
    NativeLayoutRectangle rectangle{};
    (void)dependencies.get_window_rectangle(window, &rectangle);
    size->width = subtract_i32(rectangle.right, rectangle.left);
    size->height = subtract_i32(rectangle.bottom, rectangle.top);
  }
  return size;
}

std::uint8_t __fastcall item_visible_470664(void* receiver, void*) noexcept {
  const auto identifier = add_i32(read_i32(receiver, 0x10U), 3);
  return static_cast<std::uint8_t>(dependencies.query_resource(
      static_cast<std::uint32_t>(identifier)));
}

void __fastcall set_item_activation_47024b(
    void* receiver, std::int32_t value) noexcept {
  if (item_visible_470664(receiver, nullptr) != 0) {
    write_i32(receiver, 0x14U, value);
  }
}

std::int32_t __fastcall align_item_rectangle_4708f1(
    void* receiver, void*, std::int32_t mode,
    NativeLayoutRectangle* target) noexcept {
  NativeLayoutRectangle window_rectangle{};
  NativeLayoutRectangle client_rectangle{};
  const auto window = read_pointer(receiver, 0x04U);
  (void)dependencies.get_window_rectangle(window, &window_rectangle);
  (void)dependencies.get_client_rectangle(window, &client_rectangle);

  const auto border_width = subtract_i32(
      subtract_i32(window_rectangle.right, window_rectangle.left),
      subtract_i32(client_rectangle.right, client_rectangle.left));
  const auto border_height = subtract_i32(
      subtract_i32(window_rectangle.bottom, window_rectangle.top),
      subtract_i32(client_rectangle.bottom, client_rectangle.top));

  NativeLayoutSize measured{};
  const auto* const size = dependencies.measure_item(
      static_cast<std::uint8_t*>(receiver) + 0x1cU, nullptr, &measured);
  const auto item_width = size->width;
  const auto item_height = size->height;
  if (item_width == 0 || item_height == 0) return 0;

  const auto available_width =
      subtract_i32(subtract_i32(target->right, target->left), border_width);
  const auto available_height =
      subtract_i32(subtract_i32(target->bottom, target->top), border_height);
  auto remainder_width = available_width % item_width;
  auto remainder_height = available_height % item_height;
  if (available_width / item_width == 0) {
    remainder_width = subtract_i32(remainder_width, item_width);
  }
  if (available_height / item_height == 0) {
    remainder_height = subtract_i32(remainder_height, item_height);
  }

  switch (mode) {
    case 1:
      target->left = add_i32(target->left, remainder_width);
      break;
    case 2:
      target->right = subtract_i32(target->right, remainder_width);
      break;
    case 3:
      target->top = add_i32(target->top, remainder_height);
      break;
    case 4:
      target->top = add_i32(target->top, remainder_height);
      target->left = add_i32(target->left, remainder_width);
      break;
    case 5:
      target->top = add_i32(target->top, remainder_height);
      target->right = subtract_i32(target->right, remainder_width);
      break;
    case 6:
      target->bottom = subtract_i32(target->bottom, remainder_height);
      break;
    case 7:
      target->left = add_i32(target->left, remainder_width);
      target->bottom = subtract_i32(target->bottom, remainder_height);
      break;
    case 8:
      target->right = subtract_i32(target->right, remainder_width);
      target->bottom = subtract_i32(target->bottom, remainder_height);
      break;
    default:
      return 0;
  }
  return 1;
}

void __fastcall refresh_item_product_panel_470103(
    void* receiver, void*) noexcept {
  void* const parent = read_pointer(receiver, 0x04U);
  void* const dialog_item = dependencies.get_dialog_item(parent, 0x415U);
  void* const holder = static_cast<std::uint8_t*>(receiver) + 0x2cU;
  dependencies.install_window_tracker(holder, nullptr, dialog_item);

  const auto index = static_cast<std::uint32_t>(read_i32(receiver, 0x24U));
  const auto record_address = 0x004A1140U + index * 0x19U;
  void* const record = native_address(record_address);
  const auto record_byte =
      static_cast<std::uint32_t>(dependencies.read_record_byte(
          record, nullptr)) & 0xffU;
  const auto image_list = dependencies.read_global_u32(
      native_address(0x00492E14U), nullptr);
  dependencies.move_window_image(
      holder, nullptr, image_list, record_byte);
  dependencies.populate_panel(
      record, nullptr, parent, index,
      static_cast<std::uint32_t>(read_u8(receiver, 0x28U)),
      static_cast<std::uint32_t>(read_u8(receiver, 0x29U)));
}

void __fastcall paint_item_state_47018c(
    void* receiver, void*, void* device_context, void* window) noexcept {
  dependencies.draw_item_state(
      receiver, nullptr, device_context, window);
  void* const dialog_item = dependencies.get_dialog_item(
      read_pointer(receiver, 0x04U), 0x565U);
  if (window != dialog_item) return;

  std::uint8_t render_block[0x20]{};
  (void)dependencies.initialize_render_block(
      render_block, nullptr,
      static_cast<std::uint32_t>(read_u8(receiver, 0x29U)),
      100U, 100U, 0x26U);
  NativeLayoutRectangle rectangle{};
  (void)dependencies.get_client_rectangle(window, &rectangle);
  dependencies.render_styled_text(
      render_block, nullptr, device_context, &rectangle, nullptr, 5U);
}

void __fastcall refresh_item_details_470493(void* receiver, void*) noexcept {
  void* const dialog = read_pointer(receiver, 0x04U);
  void* const holder = static_cast<std::uint8_t*>(receiver) + 0x20U;
  dependencies.install_window_tracker(
      holder, nullptr, dependencies.get_dialog_item(dialog, 0x415U));

  char text[32]{};
  if (item_visible_470664(receiver, nullptr) == 0U) {
    (void)dependencies.format_text(
        text, static_cast<const char*>(native_address(0x0048E7A8U)),
        static_cast<std::uint32_t>(read_i32(receiver, 0x0cU)),
        0x00486EE8U);
    (void)dependencies.set_dialog_item_text(dialog, 0x3f8, text);
    (void)dependencies.enable_window(
        dependencies.get_dialog_item(dialog, 0x3f8), 0);
    const auto image = dependencies.read_global_u32(
        native_address(0x00492E14U), nullptr);
    dependencies.move_window_image(holder, nullptr, image, 0x68U);
    return;
  }

  const auto item_index = read_i32(receiver, 0x10U);
  auto* const entry = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      0x004A1140U + static_cast<std::uint32_t>(item_index) * 0x19U));
  const auto entry_address = pointer_self_45f710(entry);
  (void)dependencies.format_text(
      text, static_cast<const char*>(native_address(0x0048E79CU)),
      static_cast<std::uint32_t>(read_i32(receiver, 0x0cU)),
      static_cast<std::uint32_t>(entry_address));
  (void)dependencies.set_dialog_item_text(dialog, 0x3f8, text);
  dependencies.format_item_name(text, item_index);
  (void)dependencies.set_dialog_item_text(dialog, 0x5af, text);

  const auto image = static_cast<std::uint32_t>(
      dependencies.read_record_byte(entry, nullptr)) & 0xffU;
  const auto image_list = dependencies.read_global_u32(
      native_address(0x00492E14U), nullptr);
  dependencies.move_window_image(holder, nullptr, image_list, image);
}

std::uint32_t __fastcall dispatch_item_mouse_message_47026d(
    void* receiver, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  (void)wparam;
  const auto window = read_pointer(receiver, 0x04U);
  switch (message) {
    case 0x0200U:
      if (dependencies.get_capture() == window) {
        NativeLayoutPoint point{
            static_cast<std::int32_t>(lparam & 0xffffU),
            static_cast<std::int32_t>((lparam >> 16U) & 0xffffU)};
        (void)dependencies.client_to_screen(window, &point);
        NativeLayoutRectangle rectangle{};
        (void)dependencies.get_window_rectangle(window, &rectangle);
        dependencies.set_activation(
            receiver,
            dependencies.point_in_rectangle(&rectangle, &point) != 0 ? 1 : 0);
      }
      break;
    case 0x0201U:
    case 0x0204U:
      if (dependencies.get_capture() != window) {
        (void)dependencies.set_capture(window);
        dependencies.set_activation(receiver, 1);
      }
      break;
    case 0x0202U:
    case 0x0205U:
      if (dependencies.get_capture() == window) {
        if (dependencies.read_state(receiver, nullptr) != 0U) {
          dependencies.set_activation(receiver, 0);
          dependencies.notify_40bef7(
              window, static_cast<std::uint32_t>(
                          read_i32(receiver, 0x10U)),
              1U, 0U);
        }
        (void)dependencies.release_capture();
      }
      break;
    case 0x0215U:
      if (static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window)) !=
          lparam) {
        dependencies.set_activation(receiver, 0);
      }
      break;
    default:
      break;
  }
  return dependencies.dispatch_base(
      receiver, nullptr, message, wparam, lparam);
}

void __fastcall rebuild_item_list_47072d(void* receiver, void*) noexcept {
  write_i32(receiver, 0x0cU, 3);
  write_i32(receiver, 0x10U, 6);
  write_i32(receiver, 0x14U, 0);
  write_i32(receiver, 0x18U, 0);

  for (std::uint32_t item_index = 0; item_index < 0x68U; ++item_index) {
    const auto record_address = add_i32(
        0x004A1140, multiply_i32(static_cast<std::int32_t>(item_index),
                                 static_cast<std::int32_t>(0x19U)));
    void* const record = native_address(
        static_cast<std::uint32_t>(record_address));
    if (dependencies.record_visible(record, nullptr) == 0U) continue;

    const auto row_count = read_i32(receiver, 0x18U);
    void* const slot = static_cast<std::uint8_t*>(receiver) + 0x1cU +
                       static_cast<std::size_t>(multiply_i32(
                           row_count, static_cast<std::int32_t>(0x34U)));
    (void)dependencies.open_item(
        slot, nullptr, static_cast<std::uint32_t>(add_i32(row_count, 1)),
        item_index, read_pointer(receiver, 0x04U));
    if (item_visible_470664(slot, nullptr) != 0U) {
      write_i32(receiver, 0x14U, add_i32(read_i32(receiver, 0x14U), 1));
    }
    write_i32(receiver, 0x18U, add_i32(row_count, 1));
  }

  const auto window = read_pointer(receiver, 0x04U);
  (void)dependencies.set_scroll_position(window, 1, 0, 0);

  NativeLayoutRectangle rectangle{};
  (void)dependencies.get_window_rectangle(window, &rectangle);
  auto width = subtract_i32(rectangle.right, rectangle.left);
  auto height = subtract_i32(rectangle.bottom, rectangle.top);

  (void)dependencies.get_client_in_parent(window, &rectangle);
  width = subtract_i32(
      width, subtract_i32(rectangle.right, rectangle.left));
  height = subtract_i32(
      height, subtract_i32(rectangle.bottom, rectangle.top));

  NativeLayoutSize measured{};
  const auto* const size = dependencies.measure_item(
      static_cast<std::uint8_t*>(receiver) + 0x1cU, nullptr, &measured);
  const auto item_width = size->width;
  const auto item_height = size->height;
  width = add_i32(width,
                  multiply_i32(item_width, read_i32(receiver, 0x0cU)));
  height = add_i32(height,
                   multiply_i32(item_height, read_i32(receiver, 0x10U)));

  const auto parent = dependencies.get_parent(window);
  (void)dependencies.get_window_rectangle(parent, &rectangle);
  const auto x = divide_i32_by_two_floor(
      subtract_i32(add_i32(rectangle.left, rectangle.right), width));
  const auto y = divide_i32_by_two_floor(
      subtract_i32(add_i32(rectangle.top, rectangle.bottom), height));
  (void)dependencies.move_window(window, x, y, width, height, 0);
}

}  // namespace caocao::native
