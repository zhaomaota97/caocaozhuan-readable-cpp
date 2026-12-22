#include <caocao/native/status_window_setup.hpp>

#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_paint_forwarders.hpp>
#include <caocao/native/window_module_state.hpp>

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

std::int32_t __stdcall system_peek_message(
    NativeWindowMessage* message, void* window, std::uint32_t first,
    std::uint32_t last, std::uint32_t remove) noexcept {
  return ::PeekMessageA(reinterpret_cast<MSG*>(message),
                        static_cast<HWND>(window), first, last, remove);
}

std::int32_t __stdcall system_move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  return ::MoveWindow(
      static_cast<HWND>(window), x, y, width, height, repaint);
}

std::int32_t __stdcall system_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

std::int32_t __stdcall system_redraw_window(
    void* window, void* rectangle, void* region,
    std::uint32_t flags) noexcept {
  return ::RedrawWindow(
      static_cast<HWND>(window), static_cast<const RECT*>(rectangle),
      static_cast<HRGN>(region), flags);
}

std::intptr_t __stdcall system_end_dialog(
    void* window, std::intptr_t result) noexcept {
  return ::EndDialog(static_cast<HWND>(window), result);
}

void __cdecl default_wait_42c4e0() noexcept {
  wait_for_timing_42c4e0();
}

std::uint32_t __cdecl default_rebuild_action_table() noexcept {
  return rebuild_action_table_4768c0();
}

void* __fastcall default_initialize_surface(
    void* surface, void*) noexcept {
  return initialize_seven_dwords_40b830(surface);
}

bool __fastcall default_load_surface(
    void* surface, void*, void* module, std::uint32_t resource_id) noexcept {
  return load_bitmap_resource_40971d(surface, module, resource_id);
}

void* __fastcall default_refresh_surface(
    void* surface, void*) noexcept {
  return refresh_surface_bitmap_40a51c(surface);
}

std::uint32_t __fastcall default_detach_surface(
    void* surface, void*) noexcept {
  return detach_and_destroy_surface_4096f2(surface, nullptr);
}

void __fastcall default_destroy_surface(void* surface, void*) noexcept {
  destroy_surface_40b890(surface, nullptr);
}

void* __stdcall system_get_item(void* window, int identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(window), identifier);
}

std::int32_t __stdcall system_delete_object(void* object) noexcept {
  return ::DeleteObject(static_cast<HGDIOBJ>(object));
}

std::int32_t __stdcall system_set_class_long(
    void* window, int index, std::int32_t value) noexcept {
  return static_cast<std::int32_t>(::SetClassLongA(
      static_cast<HWND>(window), index, value));
}

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  return ::SendMessageA(
      static_cast<HWND>(window), message, static_cast<WPARAM>(wparam),
      static_cast<LPARAM>(lparam));
}

constexpr std::array<std::uint32_t, 4> kStatusHandleAddresses{
    0x00496F30U, 0x00496F58U, 0x00496F5CU, 0x00496F34U};
constexpr std::array<std::uint32_t, 4> kStatusBitmapResources{
    0x156U, 0x157U, 0x158U, 0x155U};

std::uint32_t load_fixed_u32(std::uint32_t address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(address)), sizeof(value));
  return value;
}

void store_fixed_u32(std::uint32_t address, std::uint32_t value) noexcept {
  std::memcpy(reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(address)), &value, sizeof(value));
}

std::uint32_t __cdecl default_get_handle(std::uint32_t slot) noexcept {
  return load_fixed_u32(kStatusHandleAddresses[slot & 3U]);
}

void __cdecl default_store_handle(
    std::uint32_t slot, std::uint32_t value) noexcept {
  store_fixed_u32(kStatusHandleAddresses[slot & 3U], value);
}

std::uint32_t __cdecl default_class_style() noexcept {
  return load_fixed_u32(0x00497FF0U);
}

std::uint32_t __fastcall default_status_flag_is_clear(
    void* status, void*, std::uint32_t index) noexcept {
  return object_bit_is_clear_41a028(status, index);
}

void __fastcall default_draw_content(
    void* content, void*, std::uint32_t slot, void* window,
    std::uint32_t command) noexcept {
  using RawContent = void(__fastcall*)(
      void*, void*, std::uint32_t, void*, std::uint32_t) noexcept;
  reinterpret_cast<RawContent>(
      static_cast<std::uintptr_t>(0x0041973CU))(
          content, nullptr, slot, window, command);
}

StatusWindowDependencies dependencies = {
    nullptr,
    &system_peek_message,
    &system_move_window,
    &system_show_window,
    &system_redraw_window,
    &set_timing_deadline_403340,
    &default_wait_42c4e0,
    &default_rebuild_action_table,
    &system_end_dialog,
    &default_initialize_surface,
    &default_load_surface,
    &default_refresh_surface,
    &default_detach_surface,
    &default_destroy_surface,
    &system_get_item,
    &system_delete_object,
    &system_set_class_long,
    &system_send_message,
    &default_get_handle,
    &default_store_handle,
    &default_class_style,
    &default_status_flag_is_clear,
    &draw_window_owner_draw_default_471981,
    &default_draw_content,
    &load_status_window_bitmap_4196cc,
};

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  auto* destination = static_cast<std::uint8_t*>(object) + offset;
  std::memcpy(destination, &value, sizeof(value));
}

std::uintptr_t load_handle(const void* object,
                           std::size_t index) noexcept {
  std::uintptr_t value = 0;
  const auto* source = static_cast<const std::uint8_t*>(object) + index * 4U;
  std::memcpy(&value, source, sizeof(value));
  return value;
}

void store_handle(void* object, std::size_t index,
                  std::uintptr_t value) noexcept {
  auto* destination = static_cast<std::uint8_t*>(object) + index * 4U;
  std::memcpy(destination, &value, sizeof(value));
}

void create_status_dialog(void* object, std::size_t index,
                          std::uint32_t procedure) noexcept {
  if (load_handle(object, index) != 0) return;
  const auto entry = dependencies.create_dialog_4862b0;
  if (entry == nullptr) return;
  const auto handle = entry(
      dialog_instance(),
      reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0x129U)),
      dialog_parent(),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(procedure)), 0);
  store_handle(object, index, static_cast<std::uintptr_t>(handle));
}

}  // namespace

StatusWindowDependencies& status_window_dependencies() noexcept {
  auto& access = dependencies;
  if (access.create_dialog_4862b0 == nullptr) {
    access.create_dialog_4862b0 = create_dialog_param_a_entry();
  }
  if (access.peek_message_4862ac == nullptr) {
    access.peek_message_4862ac = get_peek_window_message_entry();
  }
  if (access.move_window_4862bc == nullptr) {
    access.move_window_4862bc = get_move_window_entry();
  }
  return access;
}

void reset_status_window_dependencies() noexcept {
  dependencies.create_dialog_4862b0 = create_dialog_param_a_entry();
  dependencies.peek_message_4862ac = get_peek_window_message_entry();
  dependencies.move_window_4862bc = get_move_window_entry();
  dependencies.show_window_4862e0 = &system_show_window;
  dependencies.redraw_window_4862b4 = &system_redraw_window;
  dependencies.set_deadline_403340 = &set_timing_deadline_403340;
  dependencies.wait_42c4e0 = &default_wait_42c4e0;
  dependencies.rebuild_action_table_4768c0 = &default_rebuild_action_table;
  dependencies.end_dialog_4862d4 = &system_end_dialog;
  dependencies.initialize_surface_40b830 = &default_initialize_surface;
  dependencies.load_surface_40971d = &default_load_surface;
  dependencies.refresh_surface_40a51c = &default_refresh_surface;
  dependencies.detach_surface_4096f2 = &default_detach_surface;
  dependencies.destroy_surface_40b890 = &default_destroy_surface;
  dependencies.get_item = &system_get_item;
  dependencies.delete_object = &system_delete_object;
  dependencies.set_class_long = &system_set_class_long;
  dependencies.send_message = &system_send_message;
  dependencies.get_handle = &default_get_handle;
  dependencies.store_handle = &default_store_handle;
  dependencies.class_style = &default_class_style;
  dependencies.status_window_flag_is_clear = &default_status_flag_is_clear;
  dependencies.status_window_owner_draw_default =
      &draw_window_owner_draw_default_471981;
  dependencies.status_window_draw_content = &default_draw_content;
  dependencies.status_window_load_bitmap = &load_status_window_bitmap_4196cc;
}

void __cdecl drain_status_window_messages_419eed(
    std::uint32_t first, std::uint32_t last) noexcept {
  NativeWindowMessage message{};
  const auto entry = status_window_dependencies().peek_message_4862ac;
  if (entry == nullptr) return;
  while (entry(&message, dialog_parent(), first, last, 1U) != 0) {
  }
}

void __cdecl drain_status_window_message_classes_419ec4() noexcept {
  drain_status_window_messages_419eed(0x200U, 0x209U);
  drain_status_window_messages_419eed(0x100U, 0x108U);
}

void __cdecl move_status_window_419f22(
    void* object, std::uint32_t, std::uint32_t,
    std::int32_t x, std::int32_t y, std::uint32_t selector) noexcept {
  if (object == nullptr || selector > 3U) return;
  const auto entry = status_window_dependencies().move_window_4862bc;
  if (entry == nullptr) return;
  const auto handle = reinterpret_cast<void*>(load_handle(object, selector));
  entry(handle, x - static_cast<std::int32_t>(50U * (selector + 1U)),
        y - 50, 50, 50, 1);
}

void __fastcall initialize_status_windows_419d22(
    void* object, void*, std::int32_t wait_after_each) noexcept {
  if (object == nullptr) return;
  status_window_dependencies();
  for (std::uint32_t bit = 0; bit < 4; ++bit) {
    set_object_bit_41a07f(object, bit);
  }

  store_u32(object, 0x14U, 1U);
  store_u32(object, 0x18U, 1U);
  store_u32(object, 0x1cU, 1U);

  create_status_dialog(object, 0, 0x004195afU);
  create_status_dialog(object, 1, 0x004199cbU);
  create_status_dialog(object, 2, 0x00419ae8U);
  create_status_dialog(object, 3, 0x00419c05U);

  drain_status_window_message_classes_419ec4();
  auto& hooks = status_window_dependencies();
  for (std::uint32_t index = 0; index < 4; ++index) {
    move_status_window_419f22(
        object, 0U, 0U, 0x280, 0x1b8, index);
    const auto handle = reinterpret_cast<void*>(load_handle(object, index));
    if (hooks.show_window_4862e0 != nullptr) {
      hooks.show_window_4862e0(handle, 5);
    }
    if (hooks.redraw_window_4862b4 != nullptr) {
      hooks.redraw_window_4862b4(handle, nullptr, nullptr, 0x101U);
    }
    if (wait_after_each == 0) {
      if (hooks.set_deadline_403340 != nullptr) {
        hooks.set_deadline_403340(
            timing_deadline_object_4b1b18(), nullptr, 4U);
      }
      if (hooks.wait_42c4e0 != nullptr) hooks.wait_42c4e0();
    }
  }

  if (hooks.rebuild_action_table_4768c0 != nullptr) {
    hooks.rebuild_action_table_4768c0();
  }
  static_cast<std::uint8_t*>(object)[0x10] = 0;
}

void __fastcall close_status_dialogs_419fe2(
    void* object, void*) noexcept {
  const auto entry = status_window_dependencies().end_dialog_4862d4;
  for (std::uint32_t index = 0; index < 4; ++index) {
    const auto window = reinterpret_cast<void*>(load_handle(object, index));
    if (entry != nullptr) entry(window, 0);
    store_handle(object, index, 0);
  }
}

std::uint32_t __cdecl load_status_window_bitmap_4196cc(
    std::uint32_t resource_id) noexcept {
  std::array<std::uint32_t, 7> surface;
  auto& hooks = status_window_dependencies();
  hooks.initialize_surface_40b830(surface.data(), nullptr);
  (void)hooks.load_surface_40971d(
      surface.data(),
      nullptr,
      reinterpret_cast<void*>(program_instance_handle_4b6a60()),
      resource_id);
  (void)hooks.refresh_surface_40a51c(surface.data(), nullptr);
  const auto result = hooks.detach_surface_4096f2(surface.data(), nullptr);
  hooks.destroy_surface_40b890(surface.data(), nullptr);
  return result;
}

namespace {

std::uintptr_t __stdcall handle_status_window_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam, std::uint32_t slot) noexcept {
  auto& hooks = status_window_dependencies();
  const auto child = [&]() noexcept {
    return hooks.get_item(window, 0x56B);
  };

  if (message <= 5U) {
    if (message == 5U) {
      (void)hooks.move_window_4862bc(child(), 1, 1, 0x30, 0x30, 0);
    } else if (message == 2U) {
      (void)hooks.delete_object(reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(hooks.get_handle(slot))));
    }
    return 0;
  }

  if (message == 0x110U) {
    const auto class_style = hooks.class_style();
    const auto control = child();
    (void)hooks.set_class_long(
        control, -12, static_cast<std::int32_t>(class_style));
    const auto bitmap = hooks.status_window_load_bitmap(
        kStatusBitmapResources[slot]);
    hooks.store_handle(slot, bitmap);
    (void)hooks.send_message(child(), 0xF7, 0, bitmap);
  } else if (message == 0x111U) {
    const auto bitmap = hooks.get_handle(slot);
    hooks.status_window_draw_content(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(bitmap)),
        nullptr, slot,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(bitmap)),
        static_cast<std::uint32_t>(wparam));
  } else if (message == 0x135U &&
             hooks.status_window_flag_is_clear(
                 reinterpret_cast<void*>(
                     static_cast<std::uintptr_t>(0x00496F38U)),
                 nullptr, slot) != 0U) {
    hooks.status_window_owner_draw_default(
        reinterpret_cast<void*>(wparam),
        reinterpret_cast<void*>(lparam), 1, nullptr, nullptr);
  }
  return 0;
}

}  // namespace

std::uintptr_t __stdcall status_window_proc_155(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  return handle_status_window_message(
      window, message, wparam, lparam, 3);
}

std::uintptr_t __stdcall status_window_proc_156(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  return handle_status_window_message(
      window, message, wparam, lparam, 0);
}

std::uintptr_t __stdcall status_window_proc_157(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  return handle_status_window_message(
      window, message, wparam, lparam, 1);
}

std::uintptr_t __stdcall status_window_proc_158(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  return handle_status_window_message(
      window, message, wparam, lparam, 2);
}

}  // namespace caocao::native
