#include <caocao/native/configuration_window_procedure.hpp>

#include <caocao/native/configuration_window_selection.hpp>
#include <caocao/native/dialog_flow.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/resource_bridge_wrappers.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_control_helpers.hpp>
#include <caocao/native/window_dialog_content.hpp>
#include <caocao/native/window_paint_forwarders.hpp>
#include <caocao/native/window_state.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::uint32_t kConfigurationStateAddress = 0x004B0770U;
constexpr std::uint32_t kResourceModeStateAddress = 0x00492E20U;
constexpr std::uint32_t kSelectionStateAddress = 0x0049773CU;

struct StateMaskItem {
  std::int32_t identifier;
  std::uint32_t mask;
};

constexpr std::array<StateMaskItem, 5> kStateMaskItems{{
    {0x40C, 0x2000}, {0x40D, 0x1000}, {0x40E, 0x4000},
    {0x3ED, 0x8000}, {0x3EE, 0x0800},
}};
constexpr std::array<std::int32_t, 3> kChoiceItems{{0x40B, 0x413, 0x409}};
constexpr std::array<std::int32_t, 3> kTypeItems{{0x40A, 0x414, 0x410}};
void* state_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

void* __stdcall system_get_item(
    void* parent, std::int32_t identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(parent), identifier);
}

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return get_send_message_entry()(window, message, wparam, lparam);
}

std::uint32_t __cdecl system_query_state_mask(
    const void* state, std::uint32_t mask) noexcept {
  return word_mask_nonzero(state, nullptr, mask);
}

std::uint8_t __fastcall system_read_choice(
    const void* state, void*) noexcept {
  return field_u8_default_action_mode(state);
}

std::uint8_t __fastcall system_read_type(
    const void* state, void*) noexcept {
  return field_u8_default_source_target_index(state);
}

std::uint8_t __fastcall system_read_resource_mode(
    const void* state, void*) noexcept {
  return first_byte(static_cast<const std::uint8_t*>(state));
}

void __cdecl system_set_session_end(
    void* item, std::int32_t ending) noexcept {
  set_window_session_end(item, ending);
}

void __cdecl system_apply_selection(void* parent) noexcept {
  apply_configuration_window_selection(parent);
}

void __cdecl system_initialize_controls(void* parent) noexcept {
  initialize_configuration_window_controls(parent);
}

std::intptr_t __stdcall system_end_dialog(
    void* window, std::intptr_t result) noexcept {
  return window_control_dependencies().end_dialog(window, result);
}

std::int32_t __stdcall system_invalidate_rect(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  return ::InvalidateRect(
      static_cast<HWND>(window), static_cast<const RECT*>(rectangle), erase);
}

std::int32_t __stdcall system_update_window(void* window) noexcept {
  return ::UpdateWindow(static_cast<HWND>(window));
}

void __cdecl system_reparent(void* parent) noexcept {
  reparent_child_window(parent);
}

void __cdecl system_repaint(void* window, std::uintptr_t) noexcept {
  repaint_window_default_refresh_window(window);
}

std::uint8_t __fastcall system_apply_mode(
    void* state, void*, std::uint8_t value,
    std::uint32_t mode) noexcept {
  return static_cast<std::uint8_t>(
      resource_bridge_dependencies().apply(
          state, nullptr, value, mode));
}

std::intptr_t __cdecl system_item_descriptor(
    std::uint32_t selector) noexcept {
  const auto offset = initialization_block_pointer_offset(selector);
  // The recovered function returns an address in the canonical native image,
  // while the differential-tested table helper intentionally returns its
  // module-relative value. ComboBox receives this result as an LPARAM string
  // pointer, so the host boundary must restore the image base.
  const auto address = native_image_is_mapped()
                           ? std::uintptr_t{0x00400000U} + offset
                           : std::uintptr_t{offset};
  return static_cast<std::intptr_t>(address);
}

void __cdecl system_store_selection(std::uint32_t selection) noexcept {
  *reinterpret_cast<volatile std::uint32_t*>(
      static_cast<std::uintptr_t>(kSelectionStateAddress)) = selection;
  dialog_flow_state().selected_option = selection;
}

constexpr ConfigurationWindowDependencies kDefaultDependencies = {
    &system_get_item,
    &system_send_message,
    &system_query_state_mask,
    &system_read_choice,
    &system_read_type,
    &system_read_resource_mode,
    &system_set_session_end,
    &system_apply_selection,
    &system_initialize_controls,
    &system_end_dialog,
    &system_invalidate_rect,
    &system_update_window,
    &system_reparent,
    &system_repaint,
    &system_apply_mode,
    &draw_window_border_default,
    &draw_window_styled_border_default,
    &draw_window_owner_draw_default,
    &draw_window_list_item_default,
    &constant_invoke_slot_8,
    &system_item_descriptor,
    &system_store_selection,
};

ConfigurationWindowDependencies dependencies = kDefaultDependencies;

std::uint8_t apply_requested_mode(
    void* parent, const ConfigurationWindowDependencies& hooks) noexcept {
  auto* const mode_item = hooks.get_item(parent, 0x5D0);
  const auto requested = static_cast<std::uint8_t>(
      hooks.send_message(mode_item, 0x0147U, 0U, 0));
  return hooks.apply_mode(
      state_pointer(kResourceModeStateAddress), nullptr, requested, 0U);
}

void restore_mode(
    std::uint8_t previous,
    const ConfigurationWindowDependencies& hooks) noexcept {
  (void)hooks.apply_mode(
      state_pointer(kResourceModeStateAddress), nullptr, previous, 0U);
}

void set_item_session(
    void* parent, std::int32_t identifier, bool selected,
    const ConfigurationWindowDependencies& hooks) noexcept {
  auto* const item = hooks.get_item(parent, identifier);
  hooks.set_session_end(item, selected ? 1 : 0);
}

}  // namespace

ConfigurationWindowDependencies&
configuration_window_dependencies() noexcept {
  return dependencies;
}

void reset_configuration_window_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::intptr_t __stdcall configuration_window_procedure(
    void* parent, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  if (readable_runtime_trace_enabled() ||
      readable_native_diagnostic_enabled()) {
    std::fprintf(stderr,
                 "configuration-window message=%04lx wparam=%08lx "
                 "lparam=%08lx\n",
                 static_cast<unsigned long>(message),
                 static_cast<unsigned long>(wparam),
                 static_cast<unsigned long>(lparam));
    std::fflush(stderr);
  }
  return dispatch_configuration_window_message(
      parent, message, wparam, lparam, dependencies);
}

void __cdecl initialize_configuration_window_controls(
    void* parent) noexcept {
  synchronize_configuration_controls(
      parent, dependencies);
}

std::intptr_t __stdcall selection_window_procedure(
    void* parent, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return dispatch_selection_window_message(
      parent, message, wparam, lparam, dependencies);
}

std::intptr_t __stdcall dispatch_configuration_window_message(
    void* parent, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam,
    const ConfigurationWindowDependencies& hooks) noexcept {
  switch (message) {
    case 0x0110U:
      hooks.initialize_controls(parent);
      return 1;
    case 0x0111U: {
      const auto identifier = static_cast<std::uint32_t>(wparam & 0xffffU);
      if (identifier == 1U) {
        hooks.apply_selection(parent);
        (void)hooks.end_dialog(parent, 1);
      }
      if (identifier == 2U) {
        (void)hooks.end_dialog(parent, 1);
      }
      const auto notification = static_cast<std::uint32_t>(
          (wparam >> 16U) & 0xffffU);
      if (identifier == 0x05D0U && notification == 9U) {
        (void)hooks.invalidate_rect(parent, nullptr, 1);
        (void)hooks.update_window(parent);
      }
      return 0;
    }
    case 0x002BU: {
      const auto previous = apply_requested_mode(parent, hooks);
      hooks.draw_list_item(
          reinterpret_cast<void*>(lparam), 1, nullptr);
      restore_mode(previous, hooks);
      return 0;
    }
    case 0x0138U: {
      const auto previous = apply_requested_mode(parent, hooks);
      hooks.draw_styled_border(
          reinterpret_cast<void*>(wparam), reinterpret_cast<void*>(lparam),
          1, nullptr);
      restore_mode(previous, hooks);
      return 0;
    }
    case 0x0136U: {
      const auto diagnostic = readable_runtime_trace_enabled() ||
                              readable_native_diagnostic_enabled();
      if (diagnostic) {
        std::fprintf(stderr,
                     "configuration-window stage=border-begin dc=%p window=%p\n",
                     reinterpret_cast<void*>(wparam),
                     reinterpret_cast<void*>(lparam));
        std::fflush(stderr);
      }
      const auto previous = apply_requested_mode(parent, hooks);
      if (diagnostic) {
        std::fprintf(stderr,
                     "configuration-window stage=border-mode previous=%02x\n",
                     static_cast<unsigned int>(previous));
        std::fflush(stderr);
      }
      hooks.draw_border_configuration_window_dependencies(
          reinterpret_cast<void*>(wparam), reinterpret_cast<void*>(lparam),
          1, nullptr);
      if (diagnostic) {
        std::fprintf(stderr, "configuration-window stage=border-drawn\n");
        std::fflush(stderr);
      }
      restore_mode(previous, hooks);
      if (diagnostic) {
        std::fprintf(stderr, "configuration-window stage=border-restored\n");
        std::fflush(stderr);
      }
      return 0;
    }
    case 0x0135U: {
      const auto previous = apply_requested_mode(parent, hooks);
      hooks.draw_owner_button(
          reinterpret_cast<void*>(wparam), reinterpret_cast<void*>(lparam),
          1, nullptr, nullptr);
      restore_mode(previous, hooks);
      return 0;
    }
    case 0x030FU:
      hooks.reparent(parent);
      return 0;
    case 0x0311U:
      hooks.repaint(parent, wparam);
      return 0;
    default:
      return 0;
  }
}

void __cdecl synchronize_configuration_controls(
    void* parent,
    const ConfigurationWindowDependencies& hooks) noexcept {
  auto* const state = state_pointer(kConfigurationStateAddress);
  for (const auto& item : kStateMaskItems) {
    const auto selected = hooks.query_state_mask(state, item.mask) != 0U;
    set_item_session(parent, item.identifier, selected, hooks);
  }

  const auto choice = hooks.read_choice(state, nullptr);
  for (std::uint32_t index = 0; index < kChoiceItems.size(); ++index) {
    set_item_session(parent, kChoiceItems[index], choice == index, hooks);
  }

  const auto type = hooks.read_type(state, nullptr);
  for (std::uint32_t index = 0; index < kTypeItems.size(); ++index) {
    set_item_session(parent, kTypeItems[index], type == index, hooks);
  }

  auto* const mode_item = hooks.get_item(parent, 0x05D0);
  (void)hooks.send_message(mode_item, 0x014BU, 0U, 0);
  std::uint8_t index = 0;
  for (;;) {
    const auto count = hooks.item_count();
    if (index >= count) break;
    const auto descriptor = hooks.item_descriptor(index);
    (void)hooks.send_message(
        mode_item, 0x0143U, 0U, descriptor);
    ++index;
  }
  const auto mode = hooks.read_resource_mode(
      state_pointer(kResourceModeStateAddress), nullptr);
  (void)hooks.send_message(mode_item, 0x014EU, mode, 0);
}

std::intptr_t __stdcall dispatch_selection_window_message(
    void* parent, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam,
    const ConfigurationWindowDependencies& hooks) noexcept {
  switch (message) {
    case 0x0110U:
      return 1;
    case 0x002BU:
      hooks.draw_list_item(
          reinterpret_cast<void*>(lparam), 1, nullptr);
      return 1;
    case 0x0138U:
      hooks.draw_styled_border(
          reinterpret_cast<void*>(wparam), reinterpret_cast<void*>(lparam),
          1, nullptr);
      return 1;
    case 0x0136U:
      hooks.draw_border_configuration_window_dependencies(
          reinterpret_cast<void*>(wparam), reinterpret_cast<void*>(lparam),
          1, nullptr);
      return 1;
    case 0x0135U:
      hooks.draw_owner_button(
          reinterpret_cast<void*>(wparam), reinterpret_cast<void*>(lparam),
          1, nullptr, nullptr);
      return 1;
    case 0x0111U: {
      const auto identifier = static_cast<std::uint32_t>(wparam & 0xffffU);
      switch (identifier) {
        case 0x0403U:
          (void)hooks.end_dialog(parent, 1);
          hooks.store_selection(0U);
          return 0;
        case 0x0404U:
          (void)hooks.end_dialog(parent, 1);
          hooks.store_selection(1U);
          return 0;
        case 0x0422U:
          (void)hooks.end_dialog(parent, 1);
          hooks.store_selection(2U);
          return 0;
        case 0x0423U:
          (void)hooks.end_dialog(parent, 1);
          hooks.store_selection(3U);
          return 1;
        default:
          return 0;
      }
    }
    case 0x030FU:
      hooks.reparent(parent);
      return 1;
    case 0x0311U:
      hooks.repaint(parent, wparam);
      return 1;
    default:
      return 0;
  }
}

}  // namespace caocao::native
