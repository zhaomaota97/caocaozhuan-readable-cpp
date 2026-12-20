#include <caocao/native/action_list.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using caocao::native::set_differential_game_lookup_value;

struct Vector {
  std::string name;
  std::uint32_t address = 0;
  std::uint32_t argument0 = 0;
  std::uint32_t selected = 0;
  std::uint32_t visible = 0;
  std::uint32_t mode = 0;
  std::uint32_t configuration = 0;
  std::uint32_t below_limit = 0;
  std::array<std::uint32_t, 2> rebuild1{};
  std::array<std::uint32_t, 2> rebuild0{};
  std::uint32_t unit_index = 0;
  std::array<std::uint32_t, 4> table{};
  std::uint32_t selection_mode = 0;
  std::uint16_t selection_word = 0;
  std::uint8_t selection_unit = 0;
};

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open action-list vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() < 17U || fields.size() > 20U) {
      throw std::runtime_error("bad action-list row");
    }
    Vector vector;
    vector.name = fields[0];
    vector.address = number(fields[1]);
    vector.argument0 = number(fields[2]);
    vector.selected = number(fields[3]);
    vector.visible = number(fields[4]);
    vector.mode = number(fields[5]);
    vector.configuration = number(fields[6]);
    vector.below_limit = number(fields[7]);
    vector.rebuild1 = {number(fields[8]), number(fields[9])};
    vector.rebuild0 = {number(fields[10]), number(fields[11])};
    vector.unit_index = number(fields[12]);
    vector.table = {number(fields[13]), number(fields[14]),
                    number(fields[15]), number(fields[16])};
    if (fields.size() > 17U) vector.selection_mode = number(fields[17]);
    if (fields.size() > 18U) {
      vector.selection_word = static_cast<std::uint16_t>(number(fields[18]));
    }
    if (fields.size() > 19U) {
      vector.selection_unit = static_cast<std::uint8_t>(number(fields[19]));
    }
    vectors.push_back(vector);
  }
  return vectors;
}

struct Trace {
  const Vector* vector = nullptr;
  std::string events;
};

Trace trace;

std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

void event(const std::string& text) { trace.events += text + '/'; }

void set_table(const std::array<std::uint32_t, 4>& values) {
  for (std::uint32_t index = 0; index < 0x200U; ++index) {
    const auto value = index < values.size() ? values[index] : 0xffffffffU;
    set_differential_game_lookup_value(0x004b6cf0U + index * 4U, value);
  }
}

std::int32_t __stdcall panel_visible(void*) noexcept {
  return static_cast<std::int32_t>(trace.vector->visible);
}

void __cdecl play_sound() noexcept { event("p"); }

void __cdecl refresh_panel(std::uint32_t action_index, void*) noexcept {
  event("f=" + std::to_string(action_index));
}

void __cdecl redraw_panel(void*) noexcept { event("d"); }

std::int32_t __stdcall show_window(void*, std::int32_t command) noexcept {
  event("s=" + std::to_string(command));
  return 1;
}

void __cdecl select_surface(std::uint32_t surface) noexcept {
  event("u=" + std::to_string(surface));
}

std::uintptr_t __stdcall send_command(
    void* panel, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  event("m=" + hex8(reinterpret_cast<std::uintptr_t>(panel)) + ':' +
        hex8(message) + ':' + hex8(static_cast<std::uint32_t>(wparam)) +
        ':' + hex8(static_cast<std::uint32_t>(lparam)));
  return 1;
}

std::uint32_t __cdecl rebuild_table(std::uint32_t selector) noexcept {
  event("b=" + std::to_string(selector));
  const auto& values = selector == 0U ? trace.vector->rebuild0
                                      : trace.vector->rebuild1;
  for (std::uint32_t index = 0; index < 0x200U; ++index) {
    const auto value = index < values.size() ? values[index] : 0xffffffffU;
    set_differential_game_lookup_value(0x004b6cf0U + index * 4U, value);
  }
  return 2U;
}

std::uint8_t __fastcall find_unit(const std::uint16_t*, void*) noexcept {
  event("g=" + std::to_string(trace.vector->unit_index));
  return static_cast<std::uint8_t>(trace.vector->unit_index);
}

std::uint8_t __fastcall unit_configuration(const void*, void*) noexcept {
  event("c=" + std::to_string(trace.vector->configuration));
  return static_cast<std::uint8_t>(trace.vector->configuration);
}

std::uint32_t __fastcall unit_below_limit(const void*, void*) noexcept {
  event("l=" + std::to_string(trace.vector->below_limit));
  return trace.vector->below_limit;
}

std::uint8_t __cdecl mode_is_three() noexcept {
  return trace.vector->mode == 3U ? 1U : 0U;
}

std::uint32_t __fastcall query_selection_identity(
    void*, void*, std::int32_t action_index) noexcept {
  event("q=" + hex8(static_cast<std::uint32_t>(action_index)) + ':' +
        hex8(trace.vector->selection_word & 0x0fffU));
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      &trace.vector->selection_word));
}

void __cdecl select_selection_identity(std::uint32_t identity) noexcept {
  if (trace.vector->address != 0x0047ade4U) return;
  event("s=" + hex8(identity));
  caocao::native::select_action_identity_479795(identity);
}

std::uint8_t __fastcall find_selection_unit(
    const std::uint16_t*, void*) noexcept {
  event("g=" + std::to_string(trace.vector->selection_unit));
  return trace.vector->selection_unit;
}

void __fastcall begin_selection_status(void* object, void*) noexcept {
  event("b=" + hex8(static_cast<std::uint32_t>(
                        reinterpret_cast<std::uintptr_t>(object))));
}

void __fastcall load_selection_status(
    void* object, void*, std::uint8_t unit_index) noexcept {
  event("l=" + hex8(static_cast<std::uint32_t>(
                        reinterpret_cast<std::uintptr_t>(object))) + ':' +
        std::to_string(unit_index));
}

void* __stdcall selection_active_window(void* window) noexcept {
  event("a=" + hex8(static_cast<std::uint32_t>(
                        reinterpret_cast<std::uintptr_t>(window))));
  return window;
}

void install_hooks() {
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
  auto& selection = caocao::native::action_list_selection_dependencies();
  selection.query_identity = &query_selection_identity;
  selection.select_identity = &select_selection_identity;
  selection.find_unit = &find_selection_unit;
  selection.begin_unit_status = &begin_selection_status;
  selection.load_unit_status = &load_selection_status;
}

std::string run(const Vector& vector) {
  trace = {&vector, {}};
  caocao::native::set_secondary_window_handle_4b7508(0x00610000U);
  caocao::native::set_selected_action_list_index_4b7504(vector.selected);
  set_table(vector.table);

  switch (vector.address) {
    case 0x0047993AU:
      caocao::native::send_action_panel_command_47993a();
      break;
    case 0x00479728U:
      caocao::native::refresh_action_panel_479728(vector.argument0);
      break;
    case 0x00479795U:
      caocao::native::select_action_identity_479795(vector.argument0);
      break;
    case 0x00479A01U:
      caocao::native::toggle_action_selection_479a01(vector.argument0);
      break;
    case 0x00479954U:
      caocao::native::replace_action_list_with_identity_479954(
          vector.argument0);
      break;
    case 0x004799B0U:
      caocao::native::ensure_action_index_selected_4799b0(vector.argument0);
      break;
    case 0x0047ADE4U: {
      alignas(4) std::array<std::uint8_t, 0x60> object{};
      std::memcpy(object.data() + 0x54U, &vector.selection_mode,
                  sizeof(vector.selection_mode));
      caocao::native::select_action_at_index_47ade4(
          object.data(), nullptr, static_cast<std::int32_t>(vector.argument0));
      break;
    }
    default:
      throw std::runtime_error("unknown action-list address");
  }

  const auto lookup = caocao::native::game_lookup_table_snapshot();
  std::string output = "name=" + vector.name + " result=00000000 selected=" +
      hex8(caocao::native::selected_action_list_index_4b7504()) + " table=";
  for (std::size_t index = 0; index < 4U; ++index) {
    output += hex8(lookup.dword_table_4b6cf0[index]);
  }
  output += " events=" + trace.events;
  return output;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    const auto previous_active_window =
        caocao::native::get_set_active_window_entry();
    caocao::native::set_set_active_window_entry(&selection_active_window);
    install_hooks();
    for (const auto& vector : load_vectors(argv[1])) {
      std::cout << run(vector) << '\n';
    }
    caocao::native::reset_action_list_dependencies();
    caocao::native::reset_action_list_selection_dependencies();
    caocao::native::set_set_active_window_entry(previous_active_window);
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
