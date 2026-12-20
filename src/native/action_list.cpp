#include <caocao/native/action_list.hpp>

#include <caocao/native/action_search.hpp>
#include <caocao/native/action_panel_redraw.hpp>
#include <caocao/native/action_panel_refresh.hpp>
#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/wrapper_helpers.hpp>
#include <caocao/native/window_state.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <array>
#include <cstdlib>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kPrimarySurface = 0;

std::int32_t __stdcall default_panel_visible(void* panel) noexcept {
  return get_is_window_visible_entry()(panel);
}

void __cdecl default_play_panel_open_sound() noexcept {
  auto* const state = reinterpret_cast<DirectSoundState*>(
      fixed_global_sound_state_4b69b0());
  play_sound_reset_47467a(state, 0, 1);
}

void __cdecl default_refresh_panel(
    std::uint32_t action_index, void* panel) noexcept {
  refresh_action_panel_478688(
      differential_action_record_4a1b68(action_index), nullptr, panel);
}

void __cdecl default_redraw_panel(void* panel) noexcept {
  redraw_action_panel_controls_47963c(panel);
}

std::int32_t __stdcall default_show_window(
    void* panel, std::int32_t command) noexcept {
  return get_show_window_entry()(panel, command);
}

void __cdecl default_select_surface(std::uint32_t surface) noexcept {
  select_surface_draw_base_47cae3(surface);
}

std::uintptr_t __stdcall default_send_command(
    void* panel, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return static_cast<std::uintptr_t>(get_send_message_entry()(
      panel, message, wparam, lparam));
}

std::uint32_t __cdecl default_rebuild(
    std::uint32_t selector) noexcept {
  return rebuild_action_identity_table_47980d(selector);
}

std::uint16_t __cdecl default_find(
    std::uint32_t identity) noexcept {
  return find_dword_table_index_479694(identity);
}

std::uint8_t __fastcall default_find_unit(
    const std::uint16_t* action_identifier, void*) noexcept {
  return find_unit_by_record_identity_477adc(action_identifier, nullptr);
}

std::uint8_t __fastcall default_unit_configuration(
    const void* unit_record, void*) noexcept {
  return configuration_byte_0c(
      static_cast<const std::uint8_t*>(unit_record));
}

std::uint32_t __fastcall default_unit_below_identity_limit(
    const void* unit_record, void*) noexcept {
  return record_byte_04_is_below_23(
             static_cast<const std::uint8_t*>(unit_record))
             ? 1U
             : 0U;
}

std::uint8_t __cdecl default_mode_is_three() noexcept {
  return global_byte_4ac63c_equals_3_40b922() ? 1U : 0U;
}

std::uint32_t __cdecl default_allocate_heap_block(
    std::uint32_t size) noexcept {
  return allocate_heap_block_480fe0(size);
}

void __cdecl default_free_heap_block(std::uint32_t block) noexcept {
  free_heap_block_481020(block);
}

std::uint32_t __fastcall default_layout_width(
    void* object, void*, std::uint32_t index) noexcept {
  return dispatch_vtable_14_u32_4640cd(object, index);
}

std::int32_t __stdcall default_client_rect(
    void* window, ActionListRectangle* rectangle) noexcept {
  return get_get_client_rectangle_entry()(
      window, reinterpret_cast<RECT*>(rectangle));
}

void __fastcall default_forced_sound(
    void* sound_state, void*, std::int32_t sound) noexcept {
  play_direct_sound_forced_4746ad(
      static_cast<DirectSoundState*>(sound_state), nullptr, sound);
}

[[noreturn]] void __fastcall default_unbound_unit_status_begin(
    void*, void*) noexcept {
  std::abort();
}

[[noreturn]] void __fastcall default_unbound_unit_status_load(
    void*, void*, std::uint8_t) noexcept {
  std::abort();
}

constexpr ActionListDependencies kDefaultDependencies = {
    &default_panel_visible,
    &default_play_panel_open_sound,
    &default_refresh_panel,
    &default_redraw_panel,
    &default_show_window,
    &default_select_surface,
    &default_send_command,
    &default_rebuild,
    &default_find,
    &default_find_unit,
    &default_unit_configuration,
    &default_unit_below_identity_limit,
    &default_mode_is_three,
    &default_allocate_heap_block,
    &default_free_heap_block,
    &default_layout_width,
    &default_client_rect,
    &default_forced_sound,
};

ActionListDependencies dependencies = kDefaultDependencies;

constexpr ActionListSelectionDependencies kDefaultSelectionDependencies = {
    &query_action_identity_463f9c,
    &select_action_identity_479795,
    &default_find_unit,
    &default_unbound_unit_status_begin,
    &default_unbound_unit_status_load,
};

ActionListSelectionDependencies selection_dependencies =
    kDefaultSelectionDependencies;
std::uint32_t selected_action_index = 0;

std::uint32_t __cdecl default_rebuild_records() noexcept {
  return rebuild_action_table_4768c0();
}

std::uint32_t __cdecl default_rebuild_identities(
    std::uint32_t selector) noexcept {
  return rebuild_action_identity_table_47980d(selector);
}

bool __fastcall default_insert_record(
    void* object, void*, std::uint32_t index,
    const void* action_record) noexcept {
  return insert_action_request_463d83(
      object, nullptr, index, action_record);
}

void __fastcall default_store_selection(
    void* object, void*, std::uint32_t value,
    std::uint32_t preserve_value) noexcept {
  store_and_dispatch_464d2b(object, value, preserve_value);
}

void __fastcall default_relayout_panel(void* object, void*) noexcept {
  relayout_action_panel_4640cd(object, nullptr);
}

constexpr ActionListUpdateDependencies kDefaultUpdateDependencies = {
    &default_rebuild_records,
    &default_rebuild_identities,
    &default_insert_record,
    &default_store_selection,
    &default_relayout_panel,
};

ActionListUpdateDependencies update_dependencies =
    kDefaultUpdateDependencies;

void* __fastcall default_initialize_base(void* object, void*) noexcept {
  return initialize_native_layout_object_463bad(object);
}

void __fastcall default_assign_layout(
    void* object, void*, std::uint8_t count,
    const std::uint32_t* values) noexcept {
  assign_action_layout_array_463cfb(object, nullptr, count, values);
}

constexpr ActionListConstructionDependencies kDefaultConstructionDependencies = {
    &default_initialize_base,
    &default_assign_layout,
};

ActionListConstructionDependencies construction_dependencies =
    kDefaultConstructionDependencies;

void* __fastcall default_construct_dialog_panel(void* object, void*) noexcept {
  return initialize_action_panel_object_479c45(object, nullptr);
}

std::intptr_t __fastcall default_open_dialog_panel(
    void* object, void*, void* instance, void* parent) noexcept {
  return open_dialog_479f5f(object, nullptr, instance, parent);
}

void __fastcall default_destroy_dialog_panel(void* object) noexcept {
  destroy_vtable_object_475830(object);
}

std::intptr_t __fastcall default_dispatch_dialog_message(
    void* object, void*, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept {
  std::uint32_t table = 0;
  std::uint32_t method = 0;
  std::memcpy(&table, object, sizeof(table));
  std::memcpy(&method, reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(table) + 0x24U), sizeof(method));
  const auto dispatch = reinterpret_cast<ActionListDialogDispatchEntry>(
      static_cast<std::uintptr_t>(method));
  return dispatch(object, nullptr, window, message, wparam, lparam);
}

std::intptr_t __stdcall default_end_dialog(
    void* window, std::intptr_t result) noexcept {
  return ::EndDialog(static_cast<HWND>(window),
                     static_cast<INT_PTR>(result));
}

void __fastcall default_set_dialog_selection(
    void* object, void*, std::int32_t selector) noexcept {
  set_action_panel_selection_47ae51(object, nullptr, selector);
}

constexpr ActionListDialogDependencies kDefaultDialogDependencies = {
    &default_construct_dialog_panel,
    &default_open_dialog_panel,
    &default_destroy_dialog_panel,
    &default_dispatch_dialog_message,
    &default_end_dialog,
    &default_set_dialog_selection,
};

ActionListDialogDependencies dialog_dependencies =
    kDefaultDialogDependencies;
void* dialog_action_panel_4b7510 = nullptr;

void* secondary_panel_4b7508() noexcept {
  return reinterpret_cast<void*>(
      auxiliary_window_snapshot().secondary_window_4b7508);
}

void redraw_action_panel_with_479728(std::uint32_t action_index) noexcept {
  refresh_action_panel_479728(action_index);
}

}  // namespace

ActionListDependencies& action_list_dependencies() noexcept {
  return dependencies;
}

void reset_action_list_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ActionListUpdateDependencies& action_list_update_dependencies() noexcept {
  return update_dependencies;
}

void reset_action_list_update_dependencies() noexcept {
  update_dependencies = kDefaultUpdateDependencies;
}

ActionListConstructionDependencies&
action_list_construction_dependencies() noexcept {
  return construction_dependencies;
}

void reset_action_list_construction_dependencies() noexcept {
  construction_dependencies = kDefaultConstructionDependencies;
}

ActionListDialogDependencies& action_list_dialog_dependencies() noexcept {
  return dialog_dependencies;
}

void reset_action_list_dialog_dependencies() noexcept {
  dialog_dependencies = kDefaultDialogDependencies;
}

ActionListSelectionDependencies&
action_list_selection_dependencies() noexcept {
  return selection_dependencies;
}

void reset_action_list_selection_dependencies() noexcept {
  selection_dependencies = kDefaultSelectionDependencies;
}

void* action_panel_dialog_global_4b7510() noexcept {
  return dialog_action_panel_4b7510;
}

void set_action_panel_dialog_global_4b7510(void* object) noexcept {
  dialog_action_panel_4b7510 = object;
}

std::uint32_t selected_action_list_index_4b7504() noexcept {
  return selected_action_index;
}

void set_selected_action_list_index_4b7504(
    std::uint32_t index) noexcept {
  selected_action_index = index;
}

void __cdecl send_action_panel_command_47993a() noexcept {
  auto& hooks = action_list_dependencies();
  (void)hooks.send_command(
      secondary_panel_4b7508(), 0x111U, 1U, 0);
}

std::uint32_t __fastcall query_action_identity_463f9c(
    void* object, void*, std::int32_t action_index) noexcept {
  struct Request {
    std::uint32_t command;
    std::int32_t action_index;
    std::uint32_t reserved;
    std::uint32_t response[6];
  } request;
  request.command = 4U;
  request.action_index = action_index;
  request.reserved = 0U;

  std::uintptr_t window = 0;
  std::memcpy(&window, static_cast<const std::uint8_t*>(object) + 0x10U,
              sizeof(window));
  (void)get_send_message_entry()(
      reinterpret_cast<void*>(window), 0x1005U, 0U,
      static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(&request)));
  return request.response[5];
}

void __fastcall assign_action_layout_array_463cfb(
    void* object, void*, std::uint8_t count,
    const std::uint32_t* values) noexcept {
  auto& hooks = action_list_dependencies();
  std::uint32_t previous = 0;
  std::memcpy(&previous, static_cast<std::uint8_t*>(object) + 0x18U,
              sizeof(previous));
  if (previous != 0U) hooks.free_heap_block(previous);

  static_cast<std::uint8_t*>(object)[0x14U] = count;
  const auto allocation = hooks.allocate_heap_block(
      static_cast<std::uint32_t>(count) << 2U);
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x18U,
              &allocation, sizeof(allocation));
  auto* const destination = reinterpret_cast<std::uint32_t*>(
      static_cast<std::uintptr_t>(allocation));
  for (std::uint32_t index = 0; index < count; ++index) {
    destination[index] = values[index];
  }
}

bool __fastcall insert_action_request_463d83(
    void* object, void*, std::uint32_t action_index,
    const void* action_record) noexcept {
  struct Request {
    std::uint32_t command;
    std::uint32_t action_index;
    std::uint32_t reserved0;
    std::uint32_t reserved1;
    std::uint32_t reserved2;
    std::uint32_t sentinel0;
    std::uint32_t flags;
    std::uint32_t sentinel1;
    std::uint32_t action_record;
  } request{
      0x0fU,
      action_index & 0xffU,
      0U,
      0U,
      0U,
      0xffffffffU,
      0x20U,
      0xffffffffU,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          action_record))};

  std::uintptr_t window = 0;
  std::memcpy(&window, static_cast<const std::uint8_t*>(object) + 0x10U,
              sizeof(window));
  const auto result = get_send_message_entry()(
      reinterpret_cast<void*>(window), 0x1007U, 0U,
      static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(&request)));
  return result != -1;
}

void __fastcall relayout_action_panel_4640cd(
    void* object, void*) noexcept {
  auto& hooks = action_list_dependencies();
  std::uintptr_t window = 0;
  std::memcpy(&window, static_cast<const std::uint8_t*>(object) + 0x10U,
              sizeof(window));
  auto* const native_window = reinterpret_cast<void*>(window);
  const auto count = static_cast<std::uint8_t*>(object)[0x14U];

  std::uint32_t message_total = 0;
  std::uint32_t preferred_total = 0;
  for (std::uint32_t index = 0; index < count; ++index) {
    const auto message_width = static_cast<std::uint32_t>(
        get_send_message_entry()(native_window, 0x101dU, index, 0));
    message_total += message_width;
    preferred_total += hooks.layout_width(object, nullptr, index);
  }

  ActionListRectangle rectangle{};
  (void)hooks.client_rect(native_window, &rectangle);
  auto client_width = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(rectangle.right) -
      static_cast<std::uint32_t>(rectangle.left));
  if (message_total == static_cast<std::uint32_t>(client_width)) return;

  (void)hooks.show_window(native_window, 0);
  for (;;) {
    const auto difference = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(client_width) - message_total);
    if (difference == 0) break;

    auto remaining = client_width;
    for (auto reverse = static_cast<std::uint32_t>(count);;) {
      --reverse;
      if (static_cast<std::int32_t>(reverse) < 0) break;
      const auto item_width = static_cast<std::int32_t>(
          hooks.layout_width(object, nullptr, reverse));
      auto adjusted = ::MulDiv(
          item_width, client_width,
          static_cast<std::int32_t>(preferred_total));
      remaining = static_cast<std::int32_t>(
          static_cast<std::uint32_t>(remaining) -
          static_cast<std::uint32_t>(adjusted));
      if (reverse == 0U) {
        adjusted = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(adjusted) +
            static_cast<std::uint32_t>(remaining));
      }
      (void)get_send_message_entry()(
          native_window, 0x101eU, reverse,
          static_cast<std::uintptr_t>(adjusted) & 0xffffU);
    }

    (void)hooks.client_rect(native_window, &rectangle);
    client_width = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(rectangle.right) -
        static_cast<std::uint32_t>(rectangle.left));
    message_total += static_cast<std::uint32_t>(difference);
  }
  (void)hooks.show_window(native_window, 5);
}

void __fastcall update_action_panel_layout_479d12(
    void* object, void*) noexcept {
  auto& hooks = action_list_update_dependencies();
  std::uint32_t mode = 0;
  std::uint32_t selector = 0;
  std::uint32_t selected = 0;
  std::memcpy(&mode, static_cast<const std::uint8_t*>(object) + 0x54U,
              sizeof(mode));
  std::memcpy(&selector, static_cast<const std::uint8_t*>(object) + 0x58U,
              sizeof(selector));
  std::memcpy(&selected, static_cast<const std::uint8_t*>(object) + 0x1cU,
              sizeof(selected));

  const auto count = mode == 0U
                         ? hooks.rebuild_records()
                         : static_cast<std::uint32_t>(
                               hooks.rebuild_identities(selector));
  for (std::uint32_t index = 0; index < count; ++index) {
    const auto record_index = action_identity_table_word_at_index(index);
    (void)hooks.insert_record(
        object, nullptr, index,
        differential_action_record_4a1b68(record_index));
  }
  if (static_cast<std::int32_t>(selected) >= 0) {
    hooks.store_selection(object, nullptr, selected, 0U);
  }
  hooks.relayout(object, nullptr);
}

void __fastcall set_action_panel_selection_47ae51(
    void* object, void*, std::int32_t selector) noexcept {
  std::int32_t previous = 0;
  std::memcpy(&previous, static_cast<const std::uint8_t*>(object) + 0x58U,
              sizeof(previous));
  if (previous == selector) return;

  action_list_dependencies().play_forced_sound(
      fixed_global_sound_state_4b69b0(), nullptr, 1);
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x58U,
              &selector, sizeof(selector));
  std::uintptr_t window = 0;
  std::memcpy(&window, static_cast<const std::uint8_t*>(object) + 0x10U,
              sizeof(window));
  (void)get_send_message_entry()(
      reinterpret_cast<void*>(window), 0x1009U, 0U, 0);
  update_action_panel_layout_479d12(object, nullptr);
}

void* __fastcall initialize_action_panel_object_479c45(
    void* object, void*) noexcept {
  auto& hooks = action_list_construction_dependencies();
  (void)hooks.initialize_base(object, nullptr);

  const std::uintptr_t table = 0x00487700U;
  std::memcpy(object, &table, sizeof(table));
  const std::uint32_t zero = 0U;
  const std::uint32_t one = 1U;
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x54U,
              &zero, sizeof(zero));
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x58U,
              &one, sizeof(one));

  constexpr std::array<std::uint32_t, 11> layout{
      0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U, 9U, 10U};
  hooks.assign_layout(object, nullptr, 11U, layout.data());
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x1cU,
              &zero, sizeof(zero));
  return object;
}

void __cdecl open_action_panel_dialog_47af8a(
    void* instance, void* parent) noexcept {
  alignas(4) std::array<std::uint8_t, 0x60> object;
  auto& hooks = action_list_dialog_dependencies();
  (void)hooks.construct_panel(object.data(), nullptr);
  (void)hooks.open_dialog(object.data(), nullptr, instance, parent);
  hooks.destroy_panel(object.data());
}

std::intptr_t __stdcall action_panel_dialog_proc_47ae9c(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  auto& hooks = action_list_dialog_dependencies();
  if (message == 0x110U) {
    auto* const object = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(lparam));
    dialog_action_panel_4b7510 = object;
    return hooks.dispatch_message(
        object, nullptr, window, 0x110U, wparam, 0x402);
  }

  void* const object = dialog_action_panel_4b7510;
  if (object != nullptr &&
      hooks.dispatch_message(
          object, nullptr, window, message, wparam, lparam) != 0) {
    return 1;
  }

  if (message == 2U) {
    dialog_action_panel_4b7510 = nullptr;
  } else if (message == 0x111U) {
    switch (wparam & 0xffffU) {
      case 2U:
        (void)hooks.end_dialog(window, 0);
        break;
      case 0x409U:
        hooks.set_selection(object, nullptr, 1);
        break;
      case 0x413U:
        hooks.set_selection(object, nullptr, 0);
        break;
      default:
        break;
    }
  }
  return 0;
}

void __cdecl refresh_action_panel_479728(
    std::uint32_t action_index) noexcept {
  if (action_index >= 0x200U) return;

  auto& hooks = action_list_dependencies();
  auto* const panel = secondary_panel_4b7508();
  if (hooks.panel_visible(panel) == 0) {
    hooks.play_panel_open_sound();
  }

  hooks.refresh_panel(action_index, panel);
  hooks.redraw_panel(panel);
  (void)hooks.show_window(panel, 9);
  hooks.select_surface(kPrimarySurface);
}

void __cdecl select_action_identity_479795(
    std::uint32_t identity) noexcept {
  auto& hooks = action_list_dependencies();
  if (hooks.mode_is_three() != 0U) {
    (void)hooks.rebuild_table(1U);
    selected_action_index = hooks.find_table_index(identity);
    if (selected_action_index == 0xffffU) {
      (void)hooks.rebuild_table(0U);
      selected_action_index = hooks.find_table_index(identity);
    }
  } else {
    selected_action_index = hooks.find_table_index(identity);
  }

  redraw_action_panel_with_479728(
      action_identity_table_word_at_index(selected_action_index));
}

void __fastcall select_action_at_index_47ade4(
    void* object, void*, std::int32_t action_index) noexcept {
  if (action_index < 0) return;

  auto& hooks = action_list_selection_dependencies();
  const auto raw_identifier = hooks.query_identity(
      object, nullptr, action_index);
  auto* const identifier = reinterpret_cast<const std::uint16_t*>(
      static_cast<std::uintptr_t>(raw_identifier));
  hooks.select_identity(static_cast<std::uint32_t>(*identifier) & 0x0fffU);

  std::int32_t selection_mode = 0;
  std::memcpy(&selection_mode,
              static_cast<const std::uint8_t*>(object) + 0x54U,
              sizeof(selection_mode));
  if (selection_mode != 0) {
    const auto unit_index = hooks.find_unit(identifier, nullptr);
    auto* const status_object = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(0x004b4250U));
    hooks.begin_unit_status(status_object, nullptr);
    hooks.load_unit_status(status_object, nullptr, unit_index);
  }

  (void)get_set_active_window_entry()(reinterpret_cast<void*>(
      auxiliary_window_snapshot().secondary_window_4b7508));
}

void __cdecl toggle_action_selection_479a01(
    std::uint32_t action_index) noexcept {
  auto& hooks = action_list_dependencies();
  if (hooks.panel_visible(secondary_panel_4b7508()) == 0 ||
      selected_action_index >= 0x200U) {
    return;
  }

  if (hooks.mode_is_three() != 0U) {
    auto identifier = static_cast<std::uint16_t>(action_index);
    const auto unit_index = hooks.find_unit(&identifier, nullptr);
    if (unit_index > 0x72U) return;

    auto* const unit_record = differential_unit_record_4b2c50(unit_index);
    if (hooks.unit_configuration(unit_record, nullptr) == 3U) {
      if (action_identity_table_word_at_index(
              selected_action_index) == action_index) {
        if (selected_action_index != 0U) {
          --selected_action_index;
        }
        (void)hooks.rebuild_table(
            hooks.unit_below_identity_limit(unit_record, nullptr) != 0U
                ? 1U
                : 0U);
        action_index = action_identity_table_word_at_index(
            selected_action_index);
        if (action_index >= 0x200U) {
          selected_action_index = 0xffffU;
          send_action_panel_command_47993a();
          return;
        }
      } else {
        const auto found = hooks.find_table_index(action_index);
        if (found < selected_action_index) {
          (void)hooks.rebuild_table(
              hooks.unit_below_identity_limit(unit_record, nullptr) != 0U
                  ? 1U
                  : 0U);
          --selected_action_index;
        }
      }
    }
  }

  if (action_identity_table_word_at_index(
          selected_action_index) == action_index) {
    select_action_identity_479795(action_index);
  }
}

void __cdecl replace_action_list_with_identity_479954(
    std::uint32_t identity) noexcept {
  seed_single_action_identity_table_479954(identity);
  selected_action_index = 0U;
  refresh_action_panel_479728(identity);
}

void __cdecl ensure_action_index_selected_4799b0(
    std::uint32_t action_index) noexcept {
  if (action_index >= 0x200U) return;

  auto& hooks = action_list_dependencies();
  selected_action_index = hooks.find_table_index(action_index);
  if (selected_action_index == 0xffffU) {
    replace_action_list_with_identity_479954(action_index);
  } else {
    refresh_action_panel_479728(action_identity_table_word_at_index(
        selected_action_index));
  }
}

}  // namespace caocao::native
