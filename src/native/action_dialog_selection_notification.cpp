#include <caocao/native/action_dialog_selection_notification.hpp>

#include <caocao/native/action_dialog_enable_state.hpp>
#include <caocao/native/action_dialog_unit_details.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/runtime_bridge_helpers.hpp>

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
constexpr std::size_t kSelectedRecordOffset = 0x20U;
constexpr std::size_t kSecondaryObjectOffset = 0x24U;
constexpr std::uintptr_t kFixedSoundState = 0x004B69B0U;
constexpr std::uintptr_t kOverviewContainer = 0x004A1110U;
constexpr std::uintptr_t kOverviewResource = 0x004AC538U;
constexpr std::uintptr_t kSurfaceWidth = 0x004868E8U;
constexpr std::uintptr_t kSurfaceHeight = 0x004868ECU;

void* __stdcall system_get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), control);
}

std::int32_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uintptr_t lparam) noexcept {
  return static_cast<std::int32_t>(::SendMessageA(
      static_cast<HWND>(window), message, wparam, lparam));
}

std::int32_t __stdcall system_enable_window(
    void* window, std::int32_t enabled) noexcept {
  return ::EnableWindow(static_cast<HWND>(window), enabled);
}

void* __stdcall system_get_focus() noexcept {
  return static_cast<void*>(::GetFocus());
}

void __fastcall default_set_enabled(
    void* receiver, void* unused_edx, std::int32_t enabled) noexcept {
  set_action_dialog_enabled_4698dd(receiver, unused_edx, enabled);
}

void __fastcall default_sound(
    void* state, void* unused_edx, std::int32_t sound) noexcept {
  play_direct_sound_forced_4746ad(
      static_cast<DirectSoundState*>(state), unused_edx, sound);
}

std::uint32_t __fastcall default_container(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      object, offset, first_index, count);
}

std::int32_t __fastcall default_record_width(
    const void* record, void* unused_edx) noexcept {
  return dialog_record_width_4075a7(record, unused_edx);
}

std::uint32_t __fastcall default_decode(
    void* resource, void*, std::int32_t index,
    std::uint8_t* output) noexcept {
  return decompress_lzss_resource_41fc89(resource, index, output);
}

void __cdecl default_select_surface(std::int32_t surface) noexcept {
  select_surface_draw_base_47cae3(surface);
}

void __cdecl default_set_mode(std::uint32_t mode) noexcept {
  set_selected_surface_mode_47d1ca(mode);
}

void __cdecl default_configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface_47d1f1(state, color, tail_color);
}

std::uint32_t __fastcall default_probe(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return container_initial_probe_40e090(object);
}

void __cdecl default_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width, std::int32_t height,
    const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap_47e09b(x, y, width, height, bitmap);
}

std::uint32_t __cdecl default_surface_width() noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, reinterpret_cast<const void*>(kSurfaceWidth),
              sizeof(value));
  return value;
}

std::uint32_t __cdecl default_surface_height() noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, reinterpret_cast<const void*>(kSurfaceHeight),
              sizeof(value));
  return value;
}

void __fastcall default_update_details(
    void* receiver, void* unused_edx, std::uint32_t slot) noexcept {
  update_action_dialog_unit_details_46942a(receiver, unused_edx, slot);
}

void __fastcall invoke_secondary_virtual(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  std::uintptr_t vtable = 0;
  std::memcpy(&vtable, object, sizeof(vtable));
  std::uintptr_t entry = 0;
  std::memcpy(&entry,
              reinterpret_cast<const void*>(vtable + 0x54U),
              sizeof(entry));
  using Method = void(__fastcall*)(void*, void*);
  reinterpret_cast<Method>(entry)(object, nullptr);
}

constexpr ActionDialogSelectionNotificationDependencies kDefaultDependencies = {
    &system_get_dialog_item,
    &system_send_message,
    &system_enable_window,
    &default_set_enabled,
    &system_get_focus,
    &default_sound,
    &send_overview_message_4698af,
    &default_container,
    &default_record_width,
    &default_decode,
    &default_select_surface,
    &default_set_mode,
    &default_configure_surface,
    &default_probe,
    &default_draw_bitmap,
    &default_surface_width,
    &default_surface_height,
    &default_update_details,
    &invoke_secondary_virtual,
};

ActionDialogSelectionNotificationDependencies dependencies = kDefaultDependencies;

void* load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return reinterpret_cast<void*>(value);
}

void store_pointer(void* object, std::size_t offset, void* value) noexcept {
  const auto bits = reinterpret_cast<std::uintptr_t>(value);
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &bits,
              sizeof(bits));
}

std::int32_t add_wrapping(std::int32_t left, std::int32_t right) noexcept {
  const auto bits = static_cast<std::uint32_t>(left) +
      static_cast<std::uint32_t>(right);
  std::int32_t result = 0;
  std::memcpy(&result, &bits, sizeof(result));
  return result;
}

void update_selected_action(
    void* receiver, void* const dialog, void* const list,
    bool const window_was_provided) noexcept {
  auto& hooks = dependencies;
  const auto first = hooks.send_message(list, 0x147U, 0, 0);
  if (first == -1) {
    hooks.set_enabled_4698dd(receiver, nullptr, 0);
    return;
  }

  const auto count = hooks.send_message(list, 0x146U, 0, 0);
  (void)hooks.enable_window(
      hooks.get_dialog_item(dialog, 0x403), first > 0 ? 1 : 0);
  (void)hooks.enable_window(
      hooks.get_dialog_item(dialog, 0x404),
      first < add_wrapping(count, -1) ? 1 : 0);

  std::int32_t item_state = 0;
  const auto state_result = hooks.send_message(
      list, 0x148U, static_cast<std::uint32_t>(first),
      reinterpret_cast<std::uintptr_t>(&item_state));
  void* const current = load_pointer(receiver, kSelectedRecordOffset);
  void* const selected = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(item_state));
  if (state_result == -1 || selected == current) return;

  if (window_was_provided) {
    hooks.sound_4746ad(
        reinterpret_cast<void*>(kFixedSoundState), nullptr, 0);
  }
  store_pointer(receiver, kSelectedRecordOffset, selected);
  (void)hooks.overview_4698af(receiver, nullptr);

  const auto output = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(hooks.container_47fa40(
          reinterpret_cast<void*>(kOverviewContainer), nullptr, 4U, 0U, 0U)));
  const auto width = hooks.record_width_4075a7(selected, nullptr);
  (void)hooks.decode_41fc89(
      reinterpret_cast<void*>(kOverviewResource), nullptr, width, output);

  hooks.select_surface_47cae3(0x10);
  hooks.set_surface_mode_47d1ca(7U);
  hooks.configure_surface_47d1f1(4U, 0x12U, 0U);
  const auto bitmap = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(hooks.probe_40e090(
          reinterpret_cast<void*>(kOverviewContainer), nullptr)));
  hooks.draw_bitmap_47e09b(
      0, 0, hooks.surface_width(), static_cast<std::int32_t>(
          hooks.surface_height()), bitmap);
  hooks.select_surface_47cae3(0);

  for (std::uint32_t slot = 0; slot < 3U; ++slot) {
    hooks.update_details_46942a(receiver, nullptr, slot);
  }
  hooks.invoke_virtual_54(
      load_pointer(receiver, kSecondaryObjectOffset), nullptr);
}

}  // namespace

ActionDialogSelectionNotificationDependencies&
action_dialog_selection_notification_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_selection_notification_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall notify_action_dialog_selection_469ecb(
    void* receiver, void*, std::int32_t code, void* window) noexcept {
  auto& hooks = dependencies;
  void* const dialog = load_pointer(receiver, kDialogOffset);
  bool const window_was_provided = window != nullptr;
  void* list = window;
  if (!window_was_provided) {
    list = hooks.get_dialog_item(dialog, 0x44A);
  }

  switch (static_cast<std::uint16_t>(code)) {
    case 7:
      hooks.sound_4746ad(
          reinterpret_cast<void*>(kFixedSoundState), nullptr, 0);
      break;
    case 9:
      update_selected_action(receiver, dialog, list, window_was_provided);
      break;
    case 10:
      if (hooks.get_focus() == list) {
        hooks.sound_4746ad(
            reinterpret_cast<void*>(kFixedSoundState), nullptr, 1);
      }
      break;
    default:
      break;
  }
}

}  // namespace caocao::native

