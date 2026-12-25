#include <caocao/native/action_list.hpp>
#include <caocao/native/action_commands.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/window_state.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

namespace {

std::uint32_t check_number = 0;

void expect(bool condition) {
  ++check_number;
  if (condition) return;
  std::cerr << check_number;
  std::cerr.put('\n');
  std::exit(1);
}

struct Trace {
  std::int32_t visible = 1;
  std::uint32_t sounds = 0;
  std::vector<std::uint32_t> refreshed;
  std::uint32_t redraws = 0;
  std::vector<std::int32_t> show_commands;
  std::vector<std::uint32_t> surfaces;
  std::array<std::uintptr_t, 3> command{};
  std::uint32_t command_count = 0;
  std::array<std::uint32_t, 3> identity_request{};
  std::array<std::uint32_t, 9> action_request{};
  std::vector<std::uint32_t> freed_blocks;
  std::vector<std::uint32_t> allocation_sizes;
  alignas(4) std::array<std::uint32_t, 32> allocation{};
  std::intptr_t message_result = 17;
  std::array<std::uint32_t, 256> message_widths{};
  std::array<std::uint32_t, 256> preferred_widths{};
  std::vector<std::uint32_t> resized_indices;
  std::vector<std::uint32_t> resized_widths;
  std::int32_t client_width = 0;
  std::uint32_t client_rect_calls = 0;
  std::vector<std::uint32_t> update_rebuilds;
  std::vector<std::uint32_t> inserted_indices;
  std::vector<std::uintptr_t> inserted_records;
  std::vector<std::uint32_t> stored_values;
  std::uint32_t relayouts = 0;
  std::uint32_t forced_sounds = 0;
  std::uint32_t selection_message_calls = 0;
  std::uint32_t construction_base_calls = 0;
  std::uint32_t construction_count = 0;
  std::vector<std::uint32_t> construction_values;
  std::string dialog_order;
  std::vector<void*> dialog_objects;
  void* dialog_instance = nullptr;
  void* dialog_parent = nullptr;
  std::vector<std::array<std::uintptr_t, 5>> dialog_dispatches;
  std::intptr_t dialog_dispatch_result = 0;
  std::vector<std::array<std::intptr_t, 2>> dialog_ends;
  std::vector<std::array<std::intptr_t, 2>> dialog_selections;
  std::vector<std::uint32_t> rebuild_selectors;
  std::uint8_t unit_index = 0xffU;
  std::uint8_t configuration = 2U;
  std::uint32_t below_limit = 1U;
  std::uint8_t mode = 1U;
  std::array<std::vector<std::uint32_t>, 2> rebuilt_tables;
  std::uint16_t selection_word = 0;
  std::string selection_events;
  std::uint32_t selection_query_index = 0xffffffffU;
  bool selection_pointer_match = false;
  std::uint8_t selection_unit_index = 0xffU;
  std::vector<std::uint32_t> selected_identities;
  std::vector<void*> active_windows;
};

Trace trace;

std::int32_t __stdcall panel_visible(void*) noexcept { return trace.visible; }
void __cdecl play_sound() noexcept { ++trace.sounds; }
void __cdecl refresh_panel(std::uint32_t action_index, void*) noexcept {
  trace.refreshed.push_back(action_index);
}
void __cdecl redraw_panel(void*) noexcept { ++trace.redraws; }
std::int32_t __stdcall show_window(void*, std::int32_t command) noexcept {
  trace.show_commands.push_back(command);
  return 1;
}
void __cdecl select_surface(std::uint32_t surface) noexcept {
  trace.surfaces.push_back(surface);
}
std::uintptr_t __stdcall send_command(
    void* panel, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  trace.command = {reinterpret_cast<std::uintptr_t>(panel),
                   (static_cast<std::uintptr_t>(message) << 16U) | wparam,
                   static_cast<std::uintptr_t>(lparam)};
  ++trace.command_count;
  return 1;
}

std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  trace.command = {reinterpret_cast<std::uintptr_t>(window),
                   (static_cast<std::uintptr_t>(message) << 16U) | wparam,
                   static_cast<std::uintptr_t>(lparam)};
  ++trace.command_count;
  const auto request = reinterpret_cast<std::uint32_t*>(lparam);
  if (message == 0x101dU) {
    return static_cast<std::intptr_t>(trace.message_widths[wparam & 0xffU]);
  }
  if (message == 0x101eU) {
    trace.resized_indices.push_back(static_cast<std::uint32_t>(wparam));
    trace.resized_widths.push_back(static_cast<std::uint32_t>(lparam));
    return 1;
  }
  if (message == 0x1009U) {
    ++trace.selection_message_calls;
    return 1;
  }
  if (message == 0x1007U) {
    std::copy_n(request, trace.action_request.size(),
                trace.action_request.begin());
    return trace.message_result;
  }
  trace.identity_request = {request[0], request[1], request[2]};
  request[8] = static_cast<std::uint32_t>(request[1]) ^ 0x12345678U;
  return trace.message_result;
}

std::uint32_t __cdecl allocate_heap_block(std::uint32_t size) noexcept {
  trace.allocation_sizes.push_back(size);
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      trace.allocation.data()));
}

void __cdecl free_heap_block(std::uint32_t block) noexcept {
  trace.freed_blocks.push_back(block);
}

std::uint32_t __fastcall layout_width(
    void*, void*, std::uint32_t index) noexcept {
  return trace.preferred_widths[index & 0xffU];
}

std::int32_t __stdcall client_rect(
    void*, caocao::native::ActionListRectangle* rectangle) noexcept {
  ++trace.client_rect_calls;
  *rectangle = {0, 0, trace.client_width, 0};
  return 1;
}

void set_table(const std::vector<std::uint32_t>& values) {
  for (std::uint32_t index = 0; index < 0x200U; ++index) {
    const auto value = index < values.size() ? values[index] : 0xffffffffU;
    caocao::native::set_differential_game_lookup_value(
        0x004b6cf0U + index * 4U, value);
  }
}

std::uint32_t __cdecl rebuild_table(std::uint32_t selector) noexcept {
  trace.rebuild_selectors.push_back(selector);
  const auto& values = trace.rebuilt_tables[selector == 0U ? 1U : 0U];
  set_table(values);
  return static_cast<std::uint32_t>(values.size());
}
std::uint8_t __fastcall find_unit(const std::uint16_t*, void*) noexcept {
  return trace.unit_index;
}
std::uint8_t __fastcall unit_configuration(const void*, void*) noexcept {
  return trace.configuration;
}
std::uint32_t __fastcall unit_below_limit(const void*, void*) noexcept {
  return trace.below_limit;
}
std::uint8_t __cdecl mode_is_three() noexcept { return trace.mode; }

std::uint32_t __fastcall selection_query(
    void*, void*, std::int32_t action_index) noexcept {
  trace.selection_query_index = static_cast<std::uint32_t>(action_index);
  trace.selection_events += "q/";
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      &trace.selection_word));
}

void __cdecl selection_identity(std::uint32_t identity) noexcept {
  trace.selection_events += "s=" + std::to_string(identity) + '/';
  trace.selected_identities.push_back(identity);
}

std::uint8_t __fastcall selection_find_unit(
    const std::uint16_t* identifier, void*) noexcept {
  trace.selection_pointer_match = identifier == &trace.selection_word;
  trace.selection_events += "g/";
  return trace.selection_unit_index;
}

void __fastcall selection_begin_status(void* object, void*) noexcept {
  trace.selection_events +=
      "b=" + std::to_string(reinterpret_cast<std::uintptr_t>(object)) + '/';
}

void __fastcall selection_load_status(
    void* object, void*, std::uint8_t unit_index) noexcept {
  trace.selection_events +=
      "l=" + std::to_string(reinterpret_cast<std::uintptr_t>(object)) + ':' +
      std::to_string(unit_index) + '/';
}

void* __stdcall selection_set_active_window(void* window) noexcept {
  trace.selection_events += "a/";
  trace.active_windows.push_back(window);
  return window;
}

std::uint32_t __cdecl update_rebuild_records() noexcept {
  trace.update_rebuilds.push_back(0xffffffffU);
  return 3U;
}

std::uint32_t __cdecl update_rebuild_identities(
    std::uint32_t selector) noexcept {
  trace.update_rebuilds.push_back(selector);
  return 2U;
}

bool __fastcall update_insert_record(
    void*, void*, std::uint32_t index, const void* record) noexcept {
  trace.inserted_indices.push_back(index);
  trace.inserted_records.push_back(reinterpret_cast<std::uintptr_t>(record));
  return true;
}

void __fastcall update_store_selection(
    void*, void*, std::uint32_t value, std::uint32_t) noexcept {
  trace.stored_values.push_back(value);
}

void __fastcall update_relayout(void*, void*) noexcept {
  ++trace.relayouts;
}

void __fastcall play_forced_sound(void*, void*, std::int32_t) noexcept {
  ++trace.forced_sounds;
}

void* __fastcall initialize_action_base(void* object, void*) noexcept {
  ++trace.construction_base_calls;
  static_cast<std::uint8_t*>(object)[0x30U] = 0x6bU;
  return object;
}

void __fastcall assign_action_construction_layout(
    void*, void*, std::uint8_t count,
    const std::uint32_t* values) noexcept {
  trace.construction_count = count;
  trace.construction_values.assign(values, values + count);
}

void* __fastcall construct_dialog_panel(void* object, void*) noexcept {
  trace.dialog_order.push_back('c');
  trace.dialog_objects.push_back(object);
  return object;
}

std::intptr_t __fastcall open_dialog_panel(
    void* object, void*, void* instance, void* parent) noexcept {
  trace.dialog_order.push_back('o');
  trace.dialog_objects.push_back(object);
  trace.dialog_instance = instance;
  trace.dialog_parent = parent;
  return 0x12345678;
}

void __fastcall destroy_dialog_panel(void* object) noexcept {
  trace.dialog_order.push_back('d');
  trace.dialog_objects.push_back(object);
}

std::intptr_t __fastcall dispatch_dialog_message(
    void* object, void*, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept {
  trace.dialog_dispatches.push_back({
      reinterpret_cast<std::uintptr_t>(object),
      reinterpret_cast<std::uintptr_t>(window),
      message, wparam, static_cast<std::uintptr_t>(lparam)});
  return trace.dialog_dispatch_result;
}

std::intptr_t __stdcall end_dialog(
    void* window, std::intptr_t result) noexcept {
  trace.dialog_ends.push_back({
      reinterpret_cast<std::intptr_t>(window), result});
  return 1;
}

void __fastcall set_dialog_selection(
    void* object, void*, std::int32_t selector) noexcept {
  trace.dialog_selections.push_back({
      reinterpret_cast<std::intptr_t>(object), selector});
}

std::uint8_t __fastcall map_record_state(
    const void*, void*) noexcept {
  return 2U;
}

std::uint32_t __fastcall map_camera_value(
    const void*, void*) noexcept {
  return 0U;
}

void __fastcall map_render_region(
    void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept {}

void reset_trace() {
  trace = {};
  trace.rebuilt_tables[0] = {0xffffffffU};
  trace.rebuilt_tables[1] = {0xffffffffU};
  set_table({0xffffffffU});
  caocao::native::set_selected_action_list_index(0U);
}

void install_trace() {
  auto& hooks = caocao::native::action_list_dependencies();
  hooks.panel_visible = &panel_visible;
  hooks.play_panel_open_sound = &play_sound;
  hooks.refresh_panel = &refresh_panel;
  hooks.redraw_panel = &redraw_panel;
  hooks.show_window = &show_window;
  hooks.select_surface = &select_surface;
  hooks.send_command = &send_command;
  hooks.rebuild_table = &rebuild_table;
  hooks.find_unit = &find_unit;
  hooks.unit_configuration = &unit_configuration;
  hooks.unit_below_identity_limit = &unit_below_limit;
  hooks.mode_is_three = &mode_is_three;
  hooks.allocate_heap_block = &allocate_heap_block;
  hooks.free_heap_block = &free_heap_block;
  hooks.layout_width = &layout_width;
  hooks.client_rect = &client_rect;
  hooks.play_forced_sound = &play_forced_sound;
  caocao::native::set_send_message_entry(&send_message);
  auto& update = caocao::native::action_list_update_dependencies();
  update.rebuild_records = &update_rebuild_records;
  update.rebuild_identities = &update_rebuild_identities;
  update.insert_record = &update_insert_record;
  update.store_selection = &update_store_selection;
  update.relayout = &update_relayout;
  auto& construction =
      caocao::native::action_list_construction_dependencies();
  construction.initialize_base = &initialize_action_base;
  construction.assign_layout = &assign_action_construction_layout;
  auto& dialog = caocao::native::action_list_dialog_dependencies();
  dialog.construct_panel = &construct_dialog_panel;
  dialog.open_dialog = &open_dialog_panel;
  dialog.destroy_panel = &destroy_dialog_panel;
  dialog.dispatch_message = &dispatch_dialog_message;
  dialog.end_dialog = &end_dialog;
  dialog.set_selection = &set_dialog_selection;
  auto& selection =
      caocao::native::action_list_selection_dependencies();
  selection.query_identity = &selection_query;
  selection.select_identity = &selection_identity;
  selection.find_unit = &selection_find_unit;
  selection.begin_unit_status = &selection_begin_status;
  selection.load_unit_status = &selection_load_status;
  caocao::native::set_set_active_window_entry(
      &selection_set_active_window);
  auto& map_refresh =
      caocao::native::action_map_refresh_dependencies();
  map_refresh.record_state = &map_record_state;
  map_refresh.camera_x = &map_camera_value;
  map_refresh.camera_y = &map_camera_value;
  map_refresh.render_region = &map_render_region;
}

}  // namespace

int main() {
  using namespace caocao::native;
  constexpr std::uintptr_t panel = 0x00610000U;
  const auto previous_set_active_window = get_set_active_window_entry();
  set_secondary_window_handle(panel);
  install_trace();

  reset_trace();
  send_action_panel_command();
  expect(trace.command_count == 1U);
  expect(trace.command[0] == panel);
  expect(trace.command[1] == 0x01110001U);
  expect(trace.command[2] == 0U);

  reset_trace();
  alignas(4) std::uint8_t identity_object[0x20]{};
  constexpr std::uintptr_t identity_window = 0x00620000U;
  std::memcpy(identity_object + 0x10, &identity_window,
              sizeof(identity_window));
  expect(lookup_action_record(
             identity_object, nullptr, 0x10203040) == 0x02146638U);
  expect(trace.command_count == 1U);
  expect(trace.command[0] == identity_window);
  expect(trace.command[1] == 0x10050000U);
  expect(trace.identity_request[0] == 4U);
  expect(trace.identity_request[1] == 0x10203040U);
  expect(trace.identity_request[2] == 0U);

  reset_trace();
  alignas(4) std::array<std::uint8_t, 0x60> selection_object{};
  std::uint32_t action_selection_mode = 1U;
  std::memcpy(selection_object.data() + 0x54, &action_selection_mode,
              sizeof(action_selection_mode));
  trace.selection_word = 0xabcdU;
  trace.selection_unit_index = 0x27U;
  select_action_at_index(
      selection_object.data(), nullptr, -1);
  expect(trace.selection_events.empty());
  expect(trace.active_windows.empty());

  reset_trace();
  action_selection_mode = 0U;
  std::memcpy(selection_object.data() + 0x54, &action_selection_mode,
              sizeof(action_selection_mode));
  trace.selection_word = 0x1234U;
  select_action_at_index(
      selection_object.data(), nullptr, 0x10203040);
  expect(trace.selection_events == "q/s=564/a/");
  expect(trace.selection_query_index == 0x10203040U);
  expect(trace.selected_identities == std::vector<std::uint32_t>{0x234U});
  expect(trace.active_windows == std::vector<void*>{
      reinterpret_cast<void*>(panel)});
  expect(trace.selection_events.find("g/") == std::string::npos);

  reset_trace();
  action_selection_mode = 0x00010000U;
  std::memcpy(selection_object.data() + 0x54, &action_selection_mode,
              sizeof(action_selection_mode));
  trace.selection_word = 0xffffU;
  trace.selection_unit_index = 0x5aU;
  select_action_at_index(
      selection_object.data(), nullptr, 7);
  const auto status_object = std::to_string(0x004b4250U);
  expect(trace.selection_events ==
         "q/s=4095/g/b=" + status_object + "/l=" + status_object + ":90/a/");
  expect(trace.selection_pointer_match);
  expect(trace.active_windows == std::vector<void*>{
      reinterpret_cast<void*>(panel)});

  reset_trace();
  alignas(4) std::array<std::uint8_t, 0x40> layout_object{};
  layout_object.fill(0x5aU);
  constexpr std::uint32_t no_previous_layout = 0U;
  std::memcpy(layout_object.data() + 0x18, &no_previous_layout,
              sizeof(no_previous_layout));
  const std::array<std::uint32_t, 3> layout_values{
      0x11223344U, 0xaabbccddU, 0x01020304U};
  assign_action_layout_array(
      layout_object.data(), nullptr, static_cast<std::uint8_t>(3U),
      layout_values.data());
  expect(layout_object[0x14] == 3U);
  expect(layout_object[0x15] == 0x5aU);
  expect(trace.freed_blocks.empty());
  expect(trace.allocation_sizes == std::vector<std::uint32_t>{12U});
  expect(trace.allocation[0] == 0x11223344U);
  expect(trace.allocation[1] == 0xaabbccddU);
  expect(trace.allocation[2] == 0x01020304U);

  reset_trace();
  layout_object.fill(0x3cU);
  constexpr std::uint32_t previous_layout = 0x12345678U;
  std::memcpy(layout_object.data() + 0x18, &previous_layout,
              sizeof(previous_layout));
  const std::array<std::uint32_t, 2> replacement_values{
      0x76543210U, 0xfedcba98U};
  assign_action_layout_array(
      layout_object.data(), nullptr, static_cast<std::uint8_t>(2U),
      replacement_values.data());
  expect(trace.freed_blocks == std::vector<std::uint32_t>{previous_layout});
  expect(trace.allocation_sizes == std::vector<std::uint32_t>{8U});
  expect(trace.allocation[0] == 0x76543210U);
  expect(trace.allocation[1] == 0xfedcba98U);
  expect(layout_object[0x14] == 2U);

  reset_trace();
  constexpr std::uintptr_t action_window = 0x00630000U;
  std::memcpy(layout_object.data() + 0x10, &action_window,
              sizeof(action_window));
  constexpr std::uintptr_t action_record = 0x004a1f40U;
  expect(insert_action_request(
      layout_object.data(), nullptr, 0x123456abU,
      reinterpret_cast<const void*>(action_record)));
  expect(trace.command_count == 1U);
  expect(trace.command[0] == action_window);
  expect(trace.command[1] == 0x10070000U);
  expect(trace.action_request == std::array<std::uint32_t, 9>{
      0x0fU, 0xabU, 0U, 0U, 0U, 0xffffffffU, 0x20U,
      0xffffffffU, 0x004a1f40U});

  reset_trace();
  trace.message_result = -1;
  expect(!insert_action_request(
      layout_object.data(), nullptr, 5U,
      reinterpret_cast<const void*>(action_record)));

  reset_trace();
  layout_object[0x14] = 3U;
  trace.message_widths[0] = 10U;
  trace.message_widths[1] = 20U;
  trace.message_widths[2] = 30U;
  trace.preferred_widths[0] = 10U;
  trace.preferred_widths[1] = 20U;
  trace.preferred_widths[2] = 30U;
  trace.client_width = 60;
  relayout_action_panel(layout_object.data(), nullptr);
  expect(trace.resized_indices.empty());
  expect(trace.show_commands.empty());
  expect(trace.client_rect_calls == 1U);

  reset_trace();
  trace.message_widths[0] = 10U;
  trace.message_widths[1] = 20U;
  trace.message_widths[2] = 30U;
  trace.preferred_widths[0] = 10U;
  trace.preferred_widths[1] = 20U;
  trace.preferred_widths[2] = 30U;
  trace.client_width = 100;
  relayout_action_panel(layout_object.data(), nullptr);
  expect(trace.show_commands == std::vector<std::int32_t>{0, 5});
  expect(trace.client_rect_calls == 2U);
  expect(trace.resized_indices == std::vector<std::uint32_t>{2U, 1U, 0U});
  expect(trace.resized_widths == std::vector<std::uint32_t>{50U, 33U, 17U});

  reset_trace();
  alignas(4) std::array<std::uint8_t, 0x60> update_object{};
  constexpr std::uint32_t identity_mode = 0U;
  constexpr std::uint32_t identity_selector = 77U;
  constexpr std::uint32_t negative_selection = 0x80000000U;
  std::memcpy(update_object.data() + 0x54, &identity_mode,
              sizeof(identity_mode));
  std::memcpy(update_object.data() + 0x58, &identity_selector,
              sizeof(identity_selector));
  std::memcpy(update_object.data() + 0x1c, &negative_selection,
              sizeof(negative_selection));
  set_table({0U, 2U, 5U});
  update_action_panel_layout(update_object.data(), nullptr);
  expect(trace.update_rebuilds == std::vector<std::uint32_t>{0xffffffffU});
  expect(trace.inserted_indices == std::vector<std::uint32_t>{0U, 1U, 2U});
  const auto record_base = reinterpret_cast<std::uintptr_t>(
      differential_action_record(0U));
  expect(trace.inserted_records == std::vector<std::uintptr_t>{
      record_base, record_base + 2U * 0x48U, record_base + 5U * 0x48U});
  expect(trace.stored_values.empty());
  expect(trace.relayouts == 1U);

  reset_trace();
  constexpr std::uint32_t unit_mode = 1U;
  constexpr std::uint32_t unit_selector = 9U;
  constexpr std::uint32_t selected_value = 1U;
  std::memcpy(update_object.data() + 0x54, &unit_mode, sizeof(unit_mode));
  std::memcpy(update_object.data() + 0x58, &unit_selector,
              sizeof(unit_selector));
  std::memcpy(update_object.data() + 0x1c, &selected_value,
              sizeof(selected_value));
  set_table({4U, 7U});
  update_action_panel_layout(update_object.data(), nullptr);
  expect(trace.update_rebuilds == std::vector<std::uint32_t>{unit_selector});
  expect(trace.inserted_records == std::vector<std::uintptr_t>{
      record_base + 4U * 0x48U, record_base + 7U * 0x48U});
  expect(trace.stored_values == std::vector<std::uint32_t>{selected_value});
  expect(trace.relayouts == 1U);

  reset_trace();
  constexpr std::uint32_t initial_selector = 1U;
  constexpr std::uint32_t changed_selector = 2U;
  constexpr std::uint32_t selection_mode = 0U;
  std::memcpy(update_object.data() + 0x58, &initial_selector,
              sizeof(initial_selector));
  std::memcpy(update_object.data() + 0x54, &selection_mode,
              sizeof(selection_mode));
  std::memcpy(update_object.data() + 0x1c, &negative_selection,
              sizeof(negative_selection));
  set_table({0U, 2U, 5U});
  set_action_panel_selection(
      update_object.data(), nullptr,
      static_cast<std::int32_t>(changed_selector));
  std::uint32_t stored_selector = 0;
  std::memcpy(&stored_selector, update_object.data() + 0x58,
              sizeof(stored_selector));
  expect(stored_selector == changed_selector);
  expect(trace.forced_sounds == 1U);
  expect(trace.selection_message_calls == 1U);
  expect(trace.update_rebuilds == std::vector<std::uint32_t>{0xffffffffU});
  expect(trace.inserted_indices == std::vector<std::uint32_t>{0U, 1U, 2U});
  expect(trace.relayouts == 1U);

  reset_trace();
  set_action_panel_selection(
      update_object.data(), nullptr,
      static_cast<std::int32_t>(changed_selector));
  expect(trace.forced_sounds == 0U);
  expect(trace.selection_message_calls == 0U);
  expect(trace.update_rebuilds.empty());
  expect(trace.relayouts == 0U);

  reset_trace();
  alignas(4) std::array<std::uint8_t, 0x60> constructor_object{};
  constructor_object.fill(0xa5U);
  expect(initialize_action_panel_object(
             constructor_object.data(), nullptr) == constructor_object.data());
  expect(trace.construction_base_calls == 1U);
  expect(constructor_object[0x30U] == 0x6bU);
  std::uint32_t constructor_vtable = 0;
  std::uint32_t constructor_mode = 0;
  std::uint32_t constructor_selector = 0;
  std::uint32_t constructor_selected = 0xffU;
  std::memcpy(&constructor_vtable, constructor_object.data(),
              sizeof(constructor_vtable));
  std::memcpy(&constructor_mode, constructor_object.data() + 0x54,
              sizeof(constructor_mode));
  std::memcpy(&constructor_selector, constructor_object.data() + 0x58,
              sizeof(constructor_selector));
  std::memcpy(&constructor_selected, constructor_object.data() + 0x1c,
              sizeof(constructor_selected));
  expect(constructor_vtable == 0x00487700U);
  expect(constructor_mode == 0U);
  expect(constructor_selector == 1U);
  expect(constructor_selected == 0U);
  expect(trace.construction_count == 11U);
  expect(trace.construction_values == std::vector<std::uint32_t>{
      0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U, 9U, 10U});

  reset_trace();
  const auto dialog_instance = reinterpret_cast<void*>(0x00640000U);
  const auto dialog_parent = reinterpret_cast<void*>(0x00650000U);
  open_action_panel_dialog(dialog_instance, dialog_parent);
  expect(trace.dialog_order == std::string{"cod"});
  expect(trace.dialog_objects.size() == 3U);
  expect(trace.dialog_objects[0] == trace.dialog_objects[1]);
  expect(trace.dialog_objects[1] == trace.dialog_objects[2]);
  expect(trace.dialog_instance == dialog_instance);
  expect(trace.dialog_parent == dialog_parent);

  reset_trace();
  set_action_panel_dialog_global(nullptr);
  const auto dialog_window = reinterpret_cast<void*>(0x00660000U);
  const auto dialog_panel = reinterpret_cast<void*>(0x00670000U);
  expect(action_panel_dialog_proc(
             dialog_window, 0x110U, 0x12345678U,
             reinterpret_cast<std::intptr_t>(dialog_panel)) == 0);
  expect(action_panel_dialog_global() == dialog_panel);
  expect(trace.dialog_dispatches.size() == 1U);
  expect(trace.dialog_dispatches[0] == std::array<std::uintptr_t, 5>{
      reinterpret_cast<std::uintptr_t>(dialog_panel),
      reinterpret_cast<std::uintptr_t>(dialog_window),
      0x110U, 0x12345678U, 0x402U});

  reset_trace();
  trace.dialog_dispatch_result = 1;
  expect(action_panel_dialog_proc(
             dialog_window, 0x111U, 0x409U, 0) == 1);
  expect(action_panel_dialog_global() == dialog_panel);
  expect(trace.dialog_dispatches.size() == 1U);
  expect(trace.dialog_selections.empty());

  reset_trace();
  expect(action_panel_dialog_proc(
             dialog_window, 0x111U, 0x12340002U, 0) == 0);
  expect(trace.dialog_ends == std::vector<std::array<std::intptr_t, 2>>{{
      reinterpret_cast<std::intptr_t>(dialog_window), 0}});

  reset_trace();
  expect(action_panel_dialog_proc(
             dialog_window, 0x111U, 0x12340409U, 0) == 0);
  expect(trace.dialog_selections ==
         std::vector<std::array<std::intptr_t, 2>>{{
             reinterpret_cast<std::intptr_t>(dialog_panel), 1}});

  reset_trace();
  expect(action_panel_dialog_proc(
             dialog_window, 0x111U, 0x12340413U, 0) == 0);
  expect(trace.dialog_selections ==
         std::vector<std::array<std::intptr_t, 2>>{{
             reinterpret_cast<std::intptr_t>(dialog_panel), 0}});

  reset_trace();
  expect(action_panel_dialog_proc(
             dialog_window, 2U, 0, 0) == 0);
  expect(action_panel_dialog_global() == nullptr);
  expect(trace.dialog_dispatches.size() == 1U);

  reset_trace();
  expect(action_panel_dialog_proc(
             dialog_window, 2U, 0, 0) == 0);
  expect(trace.dialog_dispatches.empty());

  reset_trace();
  trace.visible = 0;
  refresh_action_panel_redraw_action_panel_with(3U);
  expect(trace.sounds == 1U);
  expect(trace.refreshed == std::vector<std::uint32_t>{3U});
  expect(trace.redraws == 1U);
  expect(trace.show_commands == std::vector<std::int32_t>{9});
  expect(trace.surfaces == std::vector<std::uint32_t>{0U});

  reset_trace();
  refresh_action_panel_redraw_action_panel_with(0x200U);
  expect(trace.refreshed.empty());
  expect(trace.show_commands.empty());

  reset_trace();
  trace.rebuilt_tables[0] = {10U, 20U, 30U};
  select_action_identity(20U);
  expect(trace.rebuild_selectors == std::vector<std::uint32_t>{1U});
  expect(selected_action_list_index() == 1U);
  expect(trace.refreshed == std::vector<std::uint32_t>{20U});

  reset_trace();
  trace.rebuilt_tables[0] = {10U, 20U};
  trace.rebuilt_tables[1] = {30U, 40U};
  select_action_identity(30U);
  expect(trace.rebuild_selectors == std::vector<std::uint32_t>({1U, 0U}));
  expect(selected_action_list_index() == 0U);

  reset_trace();
  trace.mode = 0U;
  set_table({40U, 50U});
  select_action_identity(50U);
  expect(trace.rebuild_selectors.empty());
  expect(selected_action_list_index() == 1U);

  reset_trace();
  trace.visible = 0;
  set_table({60U, 70U});
  toggle_action_selection(70U);
  expect(trace.command_count == 0U);
  expect(trace.rebuild_selectors.empty());

  reset_trace();
  trace.configuration = 3U;
  trace.unit_index = 5U;
  set_selected_action_list_index(1U);
  set_table({3U, 7U});
  trace.rebuilt_tables[0] = {0xffffffffU};
  toggle_action_selection(7U);
  expect(trace.rebuild_selectors == std::vector<std::uint32_t>{1U});
  expect(selected_action_list_index() == 0xffffU);
  expect(trace.command_count == 1U);
  expect(trace.refreshed.empty());

  reset_trace();
  trace.configuration = 3U;
  trace.unit_index = 6U;
  trace.below_limit = 0U;
  set_selected_action_list_index(1U);
  set_table({3U, 7U, 9U});
  trace.rebuilt_tables[1] = {1U, 4U};
  toggle_action_selection(7U);
  expect(trace.rebuild_selectors == std::vector<std::uint32_t>({0U, 1U, 0U}));
  expect(selected_action_list_index() == 0U);
  expect(trace.refreshed == std::vector<std::uint32_t>{1U});

  reset_trace();
  trace.configuration = 3U;
  trace.unit_index = 7U;
  set_selected_action_list_index(2U);
  set_table({2U, 7U, 11U});
  trace.rebuilt_tables[0] = {4U, 8U};
  toggle_action_selection(7U);
  expect(trace.rebuild_selectors == std::vector<std::uint32_t>{1U});
  expect(selected_action_list_index() == 1U);
  expect(trace.refreshed.empty());

  reset_trace();
  trace.configuration = 2U;
  trace.unit_index = 8U;
  set_selected_action_list_index(1U);
  set_table({5U, 12U});
  trace.rebuilt_tables[0] = {12U};
  toggle_action_selection(12U);
  expect(trace.refreshed == std::vector<std::uint32_t>{12U});

  reset_trace();
  replace_action_list_with_identity(99U);
  auto lookup = game_lookup_table_snapshot();
  expect(lookup.dword_table[0] == 99U);
  expect(lookup.dword_table[1] == 0xffffU);
  expect(lookup.dword_table[2] == 0xffffU);
  expect(lookup.dword_table[3] == 0xffffU);
  expect(lookup.dword_table[0x1ff] == 0xffffU);
  expect(selected_action_list_index() == 0U);
  expect(trace.refreshed == std::vector<std::uint32_t>{99U});

  reset_trace();
  set_table({4U, 6U, 8U});
  ensure_action_index_selected(6U);
  expect(selected_action_list_index() == 1U);
  expect(trace.refreshed == std::vector<std::uint32_t>{6U});

  reset_trace();
  trace.mode = 0U;
  set_table({7U});
  seed_differential_unit_records(0U);
  auto* const unit = differential_unit_record(0U);
  unit[0] = 7U;
  unit[0x0c] = 2U;
  reset_action_command_dependencies();
  apply_action_command(nullptr, nullptr, 7U, 0xffU, 0U, 0);
  expect(trace.refreshed == std::vector<std::uint32_t>{7U});
  expect(trace.redraws == 1U);
  expect(trace.show_commands == std::vector<std::int32_t>{9});
  expect(trace.surfaces == std::vector<std::uint32_t>{0U});

  reset_action_list_dependencies();
  reset_action_list_dialog_dependencies();
  reset_action_list_selection_dependencies();
  set_set_active_window_entry(previous_set_active_window);
  caocao::native::set_send_message_entry(nullptr);
  std::cout.put('O');
  std::cout.put('\n');
  return 0;
}
