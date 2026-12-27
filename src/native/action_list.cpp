#include <caocao/native/action_list.hpp>

#include <caocao/native/action_panel_message.hpp>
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
#include <caocao/native/window_control_helpers.hpp>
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
#include <commctrl.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kPrimarySurface = 0;
constexpr std::uintptr_t kNativeSelectedActionIndex = 0x004B7504U;
constexpr std::uintptr_t kNativeActionPanelDialog = 0x004B7510U;

std::int32_t __stdcall default_panel_visible(void* panel) noexcept {
  return get_is_window_visible_entry()(panel);
}

void __cdecl default_play_panel_open_sound() noexcept {
  auto* const state = reinterpret_cast<DirectSoundState*>(
      fixed_global_sound_state());
  play_sound_reset(state, 0, 1);
}

void __cdecl default_refresh_panel(
    std::uint32_t action_index, void* panel) noexcept {
  refresh_action_panel_default_refresh_panel(
      differential_action_record(action_index), nullptr, panel);
}

void __cdecl default_redraw_panel(void* panel) noexcept {
  redraw_action_panel_controls(panel);
}

std::int32_t __stdcall default_show_window(
    void* panel, std::int32_t command) noexcept {
  return get_show_window_entry()(panel, command);
}

void __cdecl default_select_surface(std::uint32_t surface) noexcept {
  select_surface_draw_base(surface);
}

std::uintptr_t __stdcall default_send_command(
    void* panel, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return static_cast<std::uintptr_t>(get_send_message_entry()(
      panel, message, wparam, lparam));
}

std::uint32_t __cdecl default_rebuild(
    std::uint32_t selector) noexcept {
  return rebuild_action_identity_table(selector);
}

std::uint16_t __cdecl default_find(
    std::uint32_t identity) noexcept {
  return find_dword_table_index(identity);
}

std::uint8_t __fastcall default_find_unit(
    const std::uint16_t* action_identifier, void*) noexcept {
  return find_unit_index_by_action_identity(action_identifier, nullptr);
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
  return configuration_byte_is_three() ? 1U : 0U;
}

std::uint8_t __cdecl default_initialization_mode() noexcept {
  return default_mode_is_three();
}

void* __stdcall default_get_dialog_item(
    void* dialog, std::int32_t identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), identifier);
}

void __cdecl default_set_session_end(
    void* window, std::int32_t ending) noexcept {
  set_window_session_end(window, ending);
}

void __cdecl default_center_windows(void* window, void* anchor) noexcept {
  center_action_window(window, anchor);
}

void __fastcall default_initialize_image_list(void* object, void*) noexcept {
  initialize_action_image_list(object, nullptr);
}

void __fastcall default_update_action_layout(void* object, void*) noexcept {
  update_action_panel_layout(object, nullptr);
}

void* __stdcall default_create_image_list(
    std::int32_t width, std::int32_t height, std::uint32_t flags,
    std::int32_t initial, std::int32_t grow) noexcept {
  return ::ImageList_Create(width, height, static_cast<UINT>(flags), initial,
                            grow);
}

void* __stdcall default_get_device_context(void* window) noexcept {
  return ::GetDC(static_cast<HWND>(window));
}

std::int32_t __stdcall default_release_device_context(
    void* window, void* device_context) noexcept {
  return ::ReleaseDC(static_cast<HWND>(window),
                     static_cast<HDC>(device_context));
}

std::int32_t __stdcall default_get_device_caps(
    void* device_context, std::int32_t index) noexcept {
  return ::GetDeviceCaps(static_cast<HDC>(device_context), index);
}

std::uint32_t __cdecl default_allocate_heap_block(
    std::uint32_t size) noexcept {
  return allocate_heap_block_default_allocate(size);
}

void __cdecl default_free_heap_block(std::uint32_t block) noexcept {
  free_heap_block_default_free_heap_block(block);
}

std::uint32_t __fastcall default_layout_width(
    void* object, void*, std::uint32_t index) noexcept {
  return dispatch_vtable_14_u32(object, index);
}

std::int32_t __stdcall default_client_rect(
    void* window, ActionListRectangle* rectangle) noexcept {
  return get_get_client_rectangle_entry()(
      window, reinterpret_cast<RECT*>(rectangle));
}

void __fastcall default_forced_sound(
    void* sound_state, void*, std::int32_t sound) noexcept {
  play_direct_sound_forced(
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

constexpr ActionListInitializationDependencies
    kDefaultInitializationDependencies = {
        &default_get_dialog_item,
        &default_initialization_mode,
        &default_set_session_end,
        &default_center_windows,
        &default_layout_width,
        &default_send_command,
        &default_show_window,
        &default_initialize_image_list,
        &default_update_action_layout,
        &default_get_device_context,
        &default_release_device_context,
        &default_get_device_caps,
        &default_create_image_list,
};

ActionListInitializationDependencies initialization_dependencies =
    kDefaultInitializationDependencies;

constexpr ActionListSelectionDependencies kDefaultSelectionDependencies = {
    &lookup_action_record,
    &select_action_identity,
    &default_find_unit,
    &default_unbound_unit_status_begin,
    &default_unbound_unit_status_load,
};

ActionListSelectionDependencies selection_dependencies =
    kDefaultSelectionDependencies;
std::uint32_t selected_action_index_storage = 0;

std::uint32_t __cdecl default_rebuild_records() noexcept {
  return rebuild_action_table();
}

std::uint32_t __cdecl default_rebuild_identities(
    std::uint32_t selector) noexcept {
  return rebuild_action_identity_table(selector);
}

bool __fastcall default_insert_record(
    void* object, void*, std::uint32_t index,
    const void* action_record) noexcept {
  return insert_action_request(
      object, nullptr, index, action_record);
}

void __fastcall default_store_selection(
    void* object, void*, std::uint32_t value,
    std::uint32_t preserve_value) noexcept {
  store_and_dispatch(object, value, preserve_value);
}

void __fastcall default_relayout_panel(void* object, void*) noexcept {
  relayout_action_panel(object, nullptr);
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
  return initialize_native_layout_object(object);
}

void __fastcall default_assign_layout(
    void* object, void*, std::uint8_t count,
    const std::uint32_t* values) noexcept {
  assign_action_layout_array(object, nullptr, count, values);
}

constexpr ActionListConstructionDependencies kDefaultConstructionDependencies = {
    &default_initialize_base,
    &default_assign_layout,
};

ActionListConstructionDependencies construction_dependencies =
    kDefaultConstructionDependencies;

void* __fastcall default_construct_dialog_panel(void* object, void*) noexcept {
  return initialize_action_panel_object(object, nullptr);
}

std::intptr_t __fastcall default_open_dialog_panel(
    void* object, void*, void* instance, void* parent) noexcept {
  return open_dialog_default_open_dialog_panel(object, nullptr, instance, parent);
}

void __fastcall default_destroy_dialog_panel(void* object) noexcept {
  destroy_vtable_object(object);
}

std::intptr_t __fastcall default_dispatch_dialog_message(
    void* object, void*, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept {
  return static_cast<std::intptr_t>(dispatch_action_panel_message(
      object, nullptr, window, message, wparam,
      static_cast<std::uintptr_t>(lparam)));
}

std::intptr_t __stdcall default_end_dialog(
    void* window, std::intptr_t result) noexcept {
  return ::EndDialog(static_cast<HWND>(window),
                     static_cast<INT_PTR>(result));
}

void __fastcall default_set_dialog_selection(
    void* object, void*, std::int32_t selector) noexcept {
  set_action_panel_selection(object, nullptr, selector);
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
void* dialog_action_panel_storage = nullptr;

void* secondary_panel() noexcept {
  return reinterpret_cast<void*>(
      auxiliary_window_snapshot().secondary_window);
}

void redraw_action_panel_with(std::uint32_t action_index) noexcept {
  refresh_action_panel_redraw_action_panel_with(action_index);
}

}  // namespace

ActionListDependencies& action_list_dependencies() noexcept {
  return dependencies;
}

void reset_action_list_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ActionListInitializationDependencies&
action_list_initialization_dependencies() noexcept {
  return initialization_dependencies;
}

void reset_action_list_initialization_dependencies() noexcept {
  initialization_dependencies = kDefaultInitializationDependencies;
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

void* action_panel_dialog_global() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<void**>(kNativeActionPanelDialog);
  }
  return dialog_action_panel_storage;
}

void set_action_panel_dialog_global(void* object) noexcept {
  if (native_image_is_mapped()) {
    *reinterpret_cast<void**>(kNativeActionPanelDialog) = object;
    return;
  }
  dialog_action_panel_storage = object;
}

std::uint32_t selected_action_list_index() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(
        kNativeSelectedActionIndex);
  }
  return selected_action_index_storage;
}

void set_selected_action_list_index(
    std::uint32_t index) noexcept {
  if (native_image_is_mapped()) {
    *reinterpret_cast<std::uint32_t*>(kNativeSelectedActionIndex) = index;
    return;
  }
  selected_action_index_storage = index;
}

void __cdecl send_action_panel_command() noexcept {
  auto& hooks = action_list_dependencies();
  (void)hooks.send_command(
      secondary_panel(), 0x111U, 1U, 0);
}

std::uint32_t __fastcall lookup_action_record(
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

void __fastcall assign_action_layout_array(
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

bool __fastcall insert_action_request(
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

void __fastcall relayout_action_panel(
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

void __cdecl center_action_window(
    void* window, void* anchor) noexcept {
  ActionListRectangle window_rectangle{};
  (void)get_window_geometry_rectangle_entry()(window, &window_rectangle);

  ActionListRectangle anchor_rectangle{};
  if (get_is_window_visible_entry()(anchor) != 0 &&
      get_is_iconic_entry()(anchor) == 0) {
    (void)get_window_geometry_rectangle_entry()(anchor, &anchor_rectangle);
  } else {
    (void)get_system_parameters_info_entry()(
        0x30U, 0U, &anchor_rectangle, 0U);
  }

  const auto window_width = static_cast<std::int64_t>(window_rectangle.right) -
                            window_rectangle.left;
  const auto window_height = static_cast<std::int64_t>(window_rectangle.bottom) -
                             window_rectangle.top;
  auto x = static_cast<std::int32_t>(
      (static_cast<std::int64_t>(anchor_rectangle.right) +
       anchor_rectangle.left - window_width) /
      2);
  auto y = static_cast<std::int32_t>(
      (static_cast<std::int64_t>(anchor_rectangle.bottom) +
       anchor_rectangle.top - window_height) /
      2);

  (void)get_system_parameters_info_entry()(
      0x30U, 0U, &anchor_rectangle, 0U);
  if (x < anchor_rectangle.left) x = anchor_rectangle.left;
  if (y < anchor_rectangle.top) y = anchor_rectangle.top;
  if (static_cast<std::int64_t>(x) + window_width > anchor_rectangle.right) {
    x = static_cast<std::int32_t>(anchor_rectangle.right - window_width);
  }
  if (static_cast<std::int64_t>(y) + window_height > anchor_rectangle.bottom) {
    y = static_cast<std::int32_t>(anchor_rectangle.bottom - window_height);
  }

  (void)get_set_window_position_entry()(
      window, nullptr, x, y, 0, 0, 5U);
}

void __fastcall initialize_action_image_list(
    void* object, void*) noexcept {
  auto& hooks = action_list_initialization_dependencies();
  std::uintptr_t window = 0;
  std::memcpy(&window, static_cast<const std::uint8_t*>(object) + 0x10U,
              sizeof(window));
  auto* const native_window = reinterpret_cast<void*>(window);
  void* const device_context = hooks.get_device_context(native_window);
  const auto logical_height = hooks.get_device_caps(device_context, 0x5a);
  const auto height = ::MulDiv(9, logical_height, 0x48) + 1;
  void* const image_list = hooks.create_image_list(1, height, 0U, 0, 0);
  (void)hooks.send_message(
      native_window, 0x1003U, 1U,
      static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(image_list)));
  (void)hooks.release_device_context(native_window, device_context);
}

struct ActionColumnRecord {
  std::uint32_t sentinel;
  std::int32_t style;
  std::uint32_t width;
  const char* text;
  std::int32_t text_length;
  std::int32_t subitem;
  std::int32_t image;
  std::int32_t order;
};

struct ActionColumnMapping {
  std::int32_t style;
  const char* text;
};

constexpr std::array<ActionColumnMapping, 11> kActionColumnMappings{{
    {0, "\xCE\xE4\xBD\xAB\xC3\xFB"},
    {2, "\xB2\xBF\xB6\xD3\xCA\xF4\xD0\xD4"},
    {1, "Lv"},
    {1, "Exp"},
    {2, "HP"},
    {2, "MP"},
    {1, "\xB9\xA5\xBB\xF7"},
    {1, "\xBE\xAB\xC9\xF1"},
    {1, "\xB7\xC0\xD3\xF9"},
    {1, "\xB1\xAC\xB7\xA2"},
    {1, "\xCA\xBF\xC6\xF8"},
}};

void __fastcall initialize_action_panel_content(
    void* object, void*) noexcept {
  auto& hooks = action_list_initialization_dependencies();
  const auto mode = static_cast<std::uint32_t>(hooks.query_mode());
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x54U,
              &mode, sizeof(mode));

  std::uintptr_t dialog = 0;
  std::uintptr_t action_window = 0;
  std::uintptr_t anchor_window = 0;
  std::memcpy(&dialog, static_cast<const std::uint8_t*>(object) + 0x0cU,
              sizeof(dialog));
  std::memcpy(&action_window, static_cast<const std::uint8_t*>(object) + 0x10U,
              sizeof(action_window));
  std::memcpy(&anchor_window, static_cast<const std::uint8_t*>(object) + 0x50U,
              sizeof(anchor_window));

  void* const first_control = hooks.get_dialog_item(
      reinterpret_cast<void*>(dialog), 0x409);
  hooks.set_session_end(first_control, 1);
  const std::uint32_t enabled = 1U;
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x58U,
              &enabled, sizeof(enabled));

  hooks.center_windows(reinterpret_cast<void*>(dialog),
                       reinterpret_cast<void*>(anchor_window));

  const auto count = static_cast<std::uint8_t*>(object)[0x14U];
  std::uint32_t values_pointer = 0;
  std::memcpy(&values_pointer,
              static_cast<const std::uint8_t*>(object) + 0x18U,
              sizeof(values_pointer));
  const auto* const values = reinterpret_cast<const std::uint32_t*>(
      static_cast<std::uintptr_t>(values_pointer));

  std::array<char, 16> text{};
  std::int32_t style = 0;
  for (std::uint32_t index = 0; index < count; ++index) {
    const auto width = hooks.layout_width(object, nullptr, index);
    std::uint32_t value = 0;
    std::memcpy(&value, values + index, sizeof(value));
    if (value < kActionColumnMappings.size()) {
      const auto& mapping = kActionColumnMappings[value];
      (void)copy_c_string(
          reinterpret_cast<std::uint8_t*>(text.data()),
          reinterpret_cast<const std::uint8_t*>(mapping.text));
      style = mapping.style;
    }
    ActionColumnRecord record{
        0x0fU,
        style,
        width,
        text.data(),
        0,
        0,
        0,
        static_cast<std::int32_t>(index)};
    (void)hooks.send_message(
        reinterpret_cast<void*>(action_window), 0x101bU, index,
        static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(&record)));
  }

  if (mode == 0U) {
    void* const first = hooks.get_dialog_item(
        reinterpret_cast<void*>(dialog), 0x409);
    (void)hooks.show_window(first, 0);
    void* const second = hooks.get_dialog_item(
        reinterpret_cast<void*>(dialog), 0x413);
    (void)hooks.show_window(second, 0);
  }
  hooks.initialize_image_list(object, nullptr);
  hooks.update_layout(object, nullptr);
}

void __fastcall update_action_panel_layout(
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
        differential_action_record(record_index));
  }
  if (static_cast<std::int32_t>(selected) >= 0) {
    hooks.store_selection(object, nullptr, selected, 0U);
  }
  hooks.relayout(object, nullptr);
}

void __fastcall set_action_panel_selection(
    void* object, void*, std::int32_t selector) noexcept {
  std::int32_t previous = 0;
  std::memcpy(&previous, static_cast<const std::uint8_t*>(object) + 0x58U,
              sizeof(previous));
  if (previous == selector) return;

  action_list_dependencies().play_forced_sound(
      fixed_global_sound_state(), nullptr, 1);
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x58U,
              &selector, sizeof(selector));
  std::uintptr_t window = 0;
  std::memcpy(&window, static_cast<const std::uint8_t*>(object) + 0x10U,
              sizeof(window));
  (void)get_send_message_entry()(
      reinterpret_cast<void*>(window), 0x1009U, 0U, 0);
  update_action_panel_layout(object, nullptr);
}

void* __fastcall initialize_action_panel_object(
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

void __cdecl open_action_panel_dialog(
    void* instance, void* parent) noexcept {
  alignas(4) std::array<std::uint8_t, 0x60> object;
  auto& hooks = action_list_dialog_dependencies();
  (void)hooks.construct_panel(object.data(), nullptr);
  (void)hooks.open_dialog(object.data(), nullptr, instance, parent);
  hooks.destroy_panel(object.data());
}

std::intptr_t __stdcall action_panel_dialog_proc(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  auto& hooks = action_list_dialog_dependencies();
  if (message == 0x110U) {
    auto* const object = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(lparam));
    set_action_panel_dialog_global(object);
    return hooks.dispatch_message(
        object, nullptr, window, 0x110U, wparam, 0x402);
  }

  void* const object = action_panel_dialog_global();
  if (object != nullptr &&
      hooks.dispatch_message(
          object, nullptr, window, message, wparam, lparam) != 0) {
    return 1;
  }

  if (message == 2U) {
    set_action_panel_dialog_global(nullptr);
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

void __cdecl refresh_action_panel_redraw_action_panel_with(
    std::uint32_t action_index) noexcept {
  if (action_index >= 0x200U) return;

  auto& hooks = action_list_dependencies();
  auto* const panel = secondary_panel();
  if (hooks.panel_visible(panel) == 0) {
    hooks.play_panel_open_sound();
  }

  hooks.refresh_panel(action_index, panel);
  hooks.redraw_panel(panel);
  (void)hooks.show_window(panel, 9);
  hooks.select_surface(kPrimarySurface);
}

void __cdecl select_action_identity(
    std::uint32_t identity) noexcept {
  auto& hooks = action_list_dependencies();
  auto selected = selected_action_list_index();
  if (hooks.mode_is_three() != 0U) {
    (void)hooks.rebuild_table(1U);
    selected = hooks.find_table_index(identity);
    if (selected == 0xffffU) {
      (void)hooks.rebuild_table(0U);
      selected = hooks.find_table_index(identity);
    }
  } else {
    selected = hooks.find_table_index(identity);
  }
  set_selected_action_list_index(selected);

  redraw_action_panel_with(
      action_identity_table_word_at_index(selected));
}

void __fastcall select_action_at_index(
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
      auxiliary_window_snapshot().secondary_window));
}

void __cdecl toggle_action_selection(
    std::uint32_t action_index) noexcept {
  auto& hooks = action_list_dependencies();
  auto selected = selected_action_list_index();
  if (hooks.panel_visible(secondary_panel()) == 0 ||
      selected >= 0x200U) {
    return;
  }

  if (hooks.mode_is_three() != 0U) {
    auto identifier = static_cast<std::uint16_t>(action_index);
    const auto unit_index = hooks.find_unit(&identifier, nullptr);
    if (unit_index > 0x72U) return;

    auto* const unit_record = differential_unit_record(unit_index);
    if (hooks.unit_configuration(unit_record, nullptr) == 3U) {
      if (action_identity_table_word_at_index(
              selected) == action_index) {
        if (selected != 0U) {
          --selected;
        }
        (void)hooks.rebuild_table(
            hooks.unit_below_identity_limit(unit_record, nullptr) != 0U
                ? 1U
                : 0U);
        action_index = action_identity_table_word_at_index(selected);
        if (action_index >= 0x200U) {
          set_selected_action_list_index(0xffffU);
          send_action_panel_command();
          return;
        }
      } else {
        const auto found = hooks.find_table_index(action_index);
        if (found < selected) {
          (void)hooks.rebuild_table(
              hooks.unit_below_identity_limit(unit_record, nullptr) != 0U
                  ? 1U
                  : 0U);
          --selected;
        }
      }
    }
  }
  set_selected_action_list_index(selected);

  if (action_identity_table_word_at_index(
          selected) == action_index) {
    select_action_identity(action_index);
  }
}

void __cdecl replace_action_list_with_identity(
    std::uint32_t identity) noexcept {
  seed_single_action_identity_table(identity);
  set_selected_action_list_index(0U);
  refresh_action_panel_redraw_action_panel_with(identity);
}

void __cdecl ensure_action_index_selected(
    std::uint32_t action_index) noexcept {
  if (action_index >= 0x200U) return;

  auto& hooks = action_list_dependencies();
  const auto selected = hooks.find_table_index(action_index);
  set_selected_action_list_index(selected);
  if (selected == 0xffffU) {
    replace_action_list_with_identity(action_index);
  } else {
    refresh_action_panel_redraw_action_panel_with(action_identity_table_word_at_index(
        selected));
  }
}

}  // namespace caocao::native
