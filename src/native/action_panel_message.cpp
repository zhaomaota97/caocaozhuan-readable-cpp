#include <caocao/native/action_panel_message.hpp>

#include <caocao/native/action_panel_runtime.hpp>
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

constexpr std::size_t kDialogWindowOffset = 0x0cU;
constexpr std::size_t kControlWindowOffset = 0x10U;
constexpr std::size_t kSelectionObjectOffset = 0x40U;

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

void* __stdcall default_get_dialog_item(
    void* dialog, std::int32_t identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), identifier);
}

void* __cdecl default_find_child_at_origin(void* parent) noexcept {
  POINT origin{0, 0};
  return ::ChildWindowFromPoint(static_cast<HWND>(parent), origin);
}

void __fastcall default_set_control_window(
    void* object, void*, void* window) noexcept {
  invoke_thiscall_u32_at(
      static_cast<std::uintptr_t>(0x0046280AU), object,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window)));
}

void __cdecl default_install_palette(void* device_context) noexcept {
  invoke_thiscall_u32x2_at(
      static_cast<std::uintptr_t>(0x0040B540U),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x00492E08U)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          device_context)),
      1U);
}

std::uint32_t __cdecl default_paint_unmatched_row(
    void* rectangle, std::uint32_t mode, void* clip) noexcept {
  using Entry = std::uint32_t (__cdecl*)(void*, std::uint32_t, void*) noexcept;
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00471FDEU))(
      rectangle, mode, clip);
}

void __fastcall default_format_action_selection(void* object, void*) noexcept {
  using Entry = void (__fastcall*)(void*, void*) noexcept;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x004639D7U))(
      object, nullptr);
}

void __cdecl default_activate_window(void* window) noexcept {
  using Entry = void (__cdecl*)(void*) noexcept;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0047252BU))(window);
}

void __cdecl default_refresh_window(void* window) noexcept {
  using Entry = void (__cdecl*)(void*) noexcept;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0047257EU))(window);
}

void __cdecl default_draw_control_135(
    void* device_context, void* rectangle, std::uint32_t mode,
    void* parameters, void* clip) noexcept {
  using Entry = void (__cdecl*)(
      void*, void*, std::uint32_t, void*, void*) noexcept;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00471981U))(
      device_context, rectangle, mode, parameters, clip);
}

void __cdecl default_draw_control_136(
    void* device_context, void* rectangle, std::uint32_t mode,
    void* clip) noexcept {
  using Entry = void (__cdecl*)(
      void*, void*, std::uint32_t, void*) noexcept;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0047128BU))(
      device_context, rectangle, mode, clip);
}

void __cdecl default_draw_control_138(
    void* device_context, void* rectangle, std::uint32_t mode,
    void* clip) noexcept {
  using Entry = void (__cdecl*)(
      void*, void*, std::uint32_t, void*) noexcept;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0047158BU))(
      device_context, rectangle, mode, clip);
}

void default_virtual_28(void* object) noexcept {
  dispatch_vtable_noargs_at(object, 0x28U);
}

void default_virtual_2c(void* object, void* argument) noexcept {
  draw_action_panel_item_464599(object, nullptr, argument);
}

void default_virtual_30(void* object, std::uint32_t argument) noexcept {
  dispatch_vtable_u32_at(object, 0x30U, argument);
}

void default_virtual_3c(void* object, std::uint32_t argument) noexcept {
  dispatch_vtable_u32_at(object, 0x3cU, argument);
}

void default_virtual_40(void* object) noexcept {
  dispatch_vtable_noargs_at(object, 0x40U);
}

void default_virtual_44(void* object) noexcept {
  dispatch_vtable_noargs_at(object, 0x44U);
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

constexpr ActionPanelMessageDependencies kDefaultDependencies = {
    &default_get_dialog_item,
    &default_find_child_at_origin,
    &default_set_control_window,
    &default_install_palette,
    &default_paint_unmatched_row,
    &default_format_action_selection,
    &default_activate_window,
    &default_refresh_window,
    &default_draw_control_135,
    &default_draw_control_136,
    &default_draw_control_138,
    &default_virtual_28,
    &default_virtual_2c,
    &default_virtual_30,
    &default_virtual_3c,
    &default_virtual_40,
    &default_virtual_44,
    &default_send_message,
};

ActionPanelMessageDependencies dependencies = kDefaultDependencies;

void* field_pointer(const void* object, std::size_t offset) noexcept {
  return reinterpret_cast<void*>(read_field<std::uintptr_t>(object, offset));
}

}  // namespace

ActionPanelMessageDependencies& action_panel_message_dependencies() noexcept {
  return dependencies;
}

void reset_action_panel_message_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall dispatch_action_panel_message_464a97(
    void* object, void*, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept {
  auto& hooks = dependencies;
  auto* const row = reinterpret_cast<void*>(lparam);

  if (message == 0x2bU) {
    if (read_field<std::uintptr_t>(object, kControlWindowOffset) ==
        read_field<std::uintptr_t>(row, 0x14U)) {
      hooks.install_palette(
          reinterpret_cast<void*>(read_field<std::uintptr_t>(row, 0x18U)));
      hooks.virtual_2c(object, row);
      return 1U;
    }
    return hooks.paint_unmatched_row(row, 1U, nullptr);
  }

  if (message == 2U) {
    hooks.virtual_44(object);
    return 0U;
  }

  if (message == 0x110U) {
    write_field<std::uintptr_t>(object, kDialogWindowOffset,
                                reinterpret_cast<std::uintptr_t>(window));
    void* const control = hooks.get_dialog_item(
        window, static_cast<std::int32_t>(lparam));
    write_field<std::uintptr_t>(
        object, kControlWindowOffset,
        reinterpret_cast<std::uintptr_t>(control));

    void* const child = hooks.find_child_at_origin(control);
    if (child != nullptr && child != control) {
      auto* const selection_object =
          static_cast<std::uint8_t*>(object) + kSelectionObjectOffset;
      hooks.set_control_window(selection_object, nullptr, child);
    }

    (void)hooks.send_message(control, 0x1001U, 0U, 0x1000013);
    hooks.set_control_window(object, nullptr, control);
    hooks.virtual_28(object);
    hooks.format_action_selection(
        static_cast<std::uint8_t*>(object) + kSelectionObjectOffset,
        nullptr);
    return wparam == read_field<std::uintptr_t>(
                          object, kControlWindowOffset)
               ? 1U
               : 0U;
  }

  if (message == 0x4eU) {
    const auto notification_window =
        read_field<std::uintptr_t>(row, 0U);
    if (notification_window !=
        read_field<std::uintptr_t>(object, kControlWindowOffset)) {
      return 0U;
    }

    const auto code = read_field<std::int32_t>(row, 8U);
    if (code == -0x6c) {
      hooks.virtual_3c(object, read_field<std::uint32_t>(row, 0x10U));
    } else if (code == -0x65) {
      const auto item = read_field<std::uint32_t>(row, 0x0cU);
      const auto result = hooks.send_message(
          reinterpret_cast<void*>(notification_window), 0x102cU, item, 1);
      if (result == 1) hooks.virtual_30(object, item);
    } else if (code == -8) {
      hooks.virtual_40(object);
    }
    return 1U;
  }

  if (message == 0x30fU) {
    hooks.activate_window(field_pointer(object, kDialogWindowOffset));
  } else if (message == 0x135U) {
    hooks.draw_control_135(reinterpret_cast<void*>(wparam), row, 1U, nullptr,
                           nullptr);
  } else if (message == 0x136U) {
    hooks.draw_control_136(reinterpret_cast<void*>(wparam), row, 1U, nullptr);
  } else if (message == 0x138U) {
    hooks.draw_control_138(reinterpret_cast<void*>(wparam), row, 1U, nullptr);
  } else if (message == 0x311U) {
    hooks.refresh_window(field_pointer(object, kDialogWindowOffset));
  }
  return 0U;
}

}  // namespace caocao::native
