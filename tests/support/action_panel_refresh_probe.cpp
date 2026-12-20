#include <caocao/native/action_panel_refresh.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/action_status_text.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t selected = 0;
  std::array<std::uint32_t, 4> table{};
  std::uint16_t identity = 0;
  std::uint32_t unit_index = 0;
  std::uint32_t team = 0;
  std::uint32_t class_index = 0;
  std::uint32_t level = 0;
  std::uint32_t global_level = 0;
  std::uint32_t width = 0;
  std::uint32_t height = 0;
  std::string name_text;
};

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open panel vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 16U) {
      throw std::runtime_error("bad action-panel row");
    }
    Vector vector;
    vector.name = fields[0];
    vector.selected = number(fields[1]);
    vector.table = {number(fields[2]), number(fields[3]),
                    number(fields[4]), number(fields[5])};
    vector.identity = static_cast<std::uint16_t>(number(fields[6]));
    vector.unit_index = number(fields[7]);
    vector.team = number(fields[8]);
    vector.class_index = number(fields[9]);
    vector.level = number(fields[10]);
    vector.global_level = number(fields[11]);
    vector.width = number(fields[12]);
    vector.height = number(fields[13]);
    vector.name_text = fields[14];
    vectors.push_back(vector);
  }
  return vectors;
}

const Vector* current = nullptr;
std::string events;

void event(const std::string& value) { events += value + '/'; }

std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

std::string hex_text(const char* text) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (const auto* cursor = reinterpret_cast<const unsigned char*>(text);
       *cursor != 0; ++cursor) {
    stream << std::setw(2) << static_cast<unsigned>(*cursor);
  }
  return stream.str();
}

void* synthetic_control(std::int32_t id) noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x00700000U + id * 4U));
}

std::int32_t control_id(void* control) noexcept {
  return static_cast<std::int32_t>(
      (reinterpret_cast<std::uintptr_t>(control) - 0x00700000U) / 4U);
}

void* __stdcall get_item(void*, std::int32_t id) noexcept {
  event("g=" + std::to_string(id));
  return synthetic_control(id);
}

std::int32_t __stdcall enable(void* control, std::int32_t value) noexcept {
  event("e=" + std::to_string(control_id(control)) + ':' +
        std::to_string(value));
  return 1;
}

std::int32_t __stdcall show(void* control, std::int32_t command) noexcept {
  event("s=" + std::to_string(control_id(control)) + ':' +
        std::to_string(command));
  return 1;
}

std::int32_t __stdcall set_text(void* control, const char* text) noexcept {
  event("w=" + std::to_string(control_id(control)) + ':' + hex_text(text));
  return 1;
}

std::int32_t __stdcall set_item_text(
    void*, std::int32_t id, const char* text) noexcept {
  event("t=" + std::to_string(id) + ':' + hex_text(text));
  return 1;
}

std::uint32_t __stdcall set_item_int(
    void*, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  event("i=" + std::to_string(id) + ':' + std::to_string(value) + ':' +
        std::to_string(signed_value));
  return 1;
}

std::uint8_t __fastcall find_unit(const std::uint16_t*, void*) noexcept {
  event("f=" + std::to_string(current->unit_index));
  return static_cast<std::uint8_t>(current->unit_index);
}

const char* __cdecl constant_text(std::uint32_t address) noexcept {
  return address == 0x004B7540U ? "H" : "U";
}

void* __cdecl handle(std::uint32_t address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

std::uint32_t __cdecl global_value(std::uint32_t address) noexcept {
  return address == 0x004867F8U ? current->width : current->height;
}

void __cdecl status(void* control, std::uint8_t unit) noexcept {
  set_action_status_text_478a0f(control, unit);
}

const std::uint8_t* __cdecl container() noexcept {
  event("c");
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(0x00620000U));
}

std::int32_t __fastcall width(const void*, void*) noexcept {
  event("q=" + std::to_string(17U + current->selected));
  return static_cast<std::int32_t>(17U + current->selected);
}

std::uint32_t __cdecl decode(std::int32_t index,
                            const std::uint8_t*) noexcept {
  event("x=" + std::to_string(index));
  return 0x100U;
}

void __cdecl surface(std::int32_t index) noexcept {
  event("u=" + std::to_string(index));
}

void __cdecl mode(std::uint32_t value) noexcept {
  event("m=" + std::to_string(value));
}

void __cdecl configure(std::uint32_t first, std::uint32_t second,
                       std::uint32_t third) noexcept {
  event("p=" + std::to_string(first) + ':' + std::to_string(second) + ':' +
        std::to_string(third));
}

void __cdecl draw(std::int32_t x, std::int32_t y, std::uint32_t w,
                  std::int32_t h, const std::uint8_t*) noexcept {
  event("b=" + std::to_string(x) + ':' + std::to_string(y) + ':' +
        std::to_string(w) + ':' + std::to_string(h));
}

void __cdecl layout() noexcept { event("a"); }

void __fastcall nested(void*, void*, void* dialog) noexcept {
  event("n=" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(dialog))));
}

void install_hooks() {
  auto& hooks = action_panel_refresh_dependencies();
  hooks.get_dlg_item = &get_item;
  hooks.enable_window = &enable;
  hooks.show_window = &show;
  hooks.set_window_text = &set_text;
  hooks.set_dlg_item_text = &set_item_text;
  hooks.set_dlg_item_int = &set_item_int;
  hooks.find_unit = &find_unit;
  hooks.constant_text = &constant_text;
  hooks.window_handle = &handle;
  hooks.global_value = &global_value;
  hooks.set_status_text = &status;
  hooks.container_probe = &container;
  hooks.dialog_width = &width;
  hooks.decode = &decode;
  hooks.select_surface = &surface;
  hooks.set_surface_mode = &mode;
  hooks.configure_surface = &configure;
  hooks.draw_bitmap = &draw;
  hooks.complete_layout = &layout;
  hooks.refresh_action_summary = &nested;
  hooks.refresh_detail_panel = &nested;
  hooks.refresh_equipment_panel = &nested;
  hooks.refresh_unit_panel = &nested;
  hooks.refresh_terrain_panel = &nested;
  action_status_text_dependencies().set_window_text = &set_text;
}

void seed(const Vector& vector) {
  current = &vector;
  events.clear();
  set_selected_action_list_index_4b7504(vector.selected);
  for (std::uint32_t index = 0; index < 0x200U; ++index) {
    const auto value = index < vector.table.size() ? vector.table[index]
                                                   : 0xFFFFFFFFU;
    set_differential_game_lookup_value(0x004B6CF0U + index * 4U, value);
  }
  seed_differential_unit_records_4b2c50(0U);
  auto* const units = differential_unit_record_4b2c50(0U);
  units[0x05] = static_cast<std::uint8_t>(vector.team);
  units[0x18] = 3U;
  units[0x1A] = 3U;
  units[0x19] = 3U;
  units[0x1B] = 3U;
  units[0x1C] = 3U;
  set_differential_global_value(0x004B077C, vector.global_level);

  std::array<std::uint8_t, 0x48> record{};
  record[0] = static_cast<std::uint8_t>(vector.identity);
  record[1] = static_cast<std::uint8_t>(vector.identity >> 8U);
  for (std::size_t index = 0;
       index < vector.name_text.size() && index < 0x0FU; ++index) {
    record[8U + index] = static_cast<std::uint8_t>(vector.name_text[index]);
  }
  record[0x2B] = static_cast<std::uint8_t>(vector.class_index);
  record[0x2C] = static_cast<std::uint8_t>(vector.level);
  refresh_action_panel_478688(
      record.data(), nullptr, reinterpret_cast<void*>(0x00600000U));
}

std::string run(const Vector& vector) {
  seed(vector);
  return "name=" + vector.name + " events=" + events;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    install_hooks();
    for (const auto& vector : load_vectors(argv[1])) {
      std::cout << run(vector) << '\n';
    }
    reset_action_status_text_dependencies();
    reset_action_panel_refresh_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
