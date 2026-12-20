#include <caocao/native/action_terrain_panel.hpp>

#include <array>
#include <cstdint>
#include <cstdio>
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
  std::uint32_t found = 0;
  std::uint32_t class_index = 0;
  std::uint32_t first = 0;
  std::uint32_t hit_shape = 0;
  std::array<std::uint32_t, 9> equipment{};
  std::array<std::uint32_t, 5> ratings{};
  std::uint32_t icon = 0;
  std::uint32_t unit = 0;
  std::uint32_t mode = 0;
  std::uint32_t state = 0;
  std::uint32_t icon_width = 0;
  std::uint32_t icon_height = 0;
  std::uint32_t hit_width = 0;
  std::uint32_t hit_height = 0;
  ActionTerrainRectangle rectangle{};
};

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open terrain vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 31U) throw std::runtime_error("bad terrain row");
    Vector vector;
    std::size_t index = 0;
    vector.name = fields[index++];
    vector.found = number(fields[index++]);
    vector.class_index = number(fields[index++]);
    vector.first = number(fields[index++]);
    vector.hit_shape = number(fields[index++]);
    for (auto& value : vector.equipment) value = number(fields[index++]);
    for (auto& value : vector.ratings) value = number(fields[index++]);
    vector.icon = number(fields[index++]);
    vector.unit = number(fields[index++]);
    vector.mode = number(fields[index++]);
    vector.state = number(fields[index++]);
    vector.icon_width = number(fields[index++]);
    vector.icon_height = number(fields[index++]);
    vector.hit_width = number(fields[index++]);
    vector.hit_height = number(fields[index++]);
    vector.rectangle.left = static_cast<std::int32_t>(number(fields[index++]));
    vector.rectangle.top = static_cast<std::int32_t>(number(fields[index++]));
    vector.rectangle.right = static_cast<std::int32_t>(number(fields[index++]));
    vector.rectangle.bottom = static_cast<std::int32_t>(number(fields[index++]));
    vectors.push_back(vector);
  }
  return vectors;
}

const Vector* current = nullptr;
std::string events;

void event(const std::string& text) { events += text + '/'; }

std::string hex_text(const char* text) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (const auto* cursor = reinterpret_cast<const unsigned char*>(text);
       *cursor != 0; ++cursor) {
    stream << std::setw(2) << static_cast<unsigned int>(*cursor);
  }
  return stream.str();
}

void* __stdcall get_item(void*, std::int32_t id) noexcept {
  event("g=" + std::to_string(id));
  if (id == 0x5A6 && current->found == 0U) return nullptr;
  return reinterpret_cast<void*>(0x700000U + static_cast<std::uint32_t>(id));
}

std::uint32_t __stdcall set_text(
    void*, std::int32_t id, const char* text) noexcept {
  event("w=" + std::to_string(id) + ':' + hex_text(text));
  return 1;
}

std::uint32_t __stdcall set_int(
    void*, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  event("i=" + std::to_string(id) + ':' + std::to_string(value) + ':' +
        std::to_string(signed_value));
  return 1;
}

std::uint8_t __fastcall record_byte_02(
    const void*, void*, std::int32_t index) noexcept {
  const auto value = index >= 0 && index < 5
      ? current->ratings[static_cast<std::size_t>(index)] : 0U;
  event("r2=" + std::to_string(index) + ':' + std::to_string(value));
  return static_cast<std::uint8_t>(value);
}

std::uint8_t __fastcall record_byte_09(
    const void*, void*, std::int32_t index) noexcept {
  const auto slot = index >= 0 ? index / 2 : 0;
  const auto value = slot >= 0 && slot < 9
      ? current->equipment[static_cast<std::size_t>(slot)] : 0U;
  event("r9=" + std::to_string(index) + ':' + std::to_string(value));
  return static_cast<std::uint8_t>(value);
}

void __cdecl description(char* output, std::uint32_t value) noexcept {
  event("d=" + std::to_string(value));
  std::snprintf(output, 8, "D%02X", static_cast<unsigned int>(value));
}

std::uint8_t __fastcall first_byte(const void*, void*) noexcept {
  event("v=" + std::to_string(current->first));
  return static_cast<std::uint8_t>(current->first);
}

std::uint8_t __fastcall hit_shape(const void*, void*) noexcept {
  event("h=" + std::to_string(current->hit_shape));
  return static_cast<std::uint8_t>(current->hit_shape);
}

std::uint16_t __fastcall identify(const void*, void*) noexcept {
  event("u=identify");
  return 1;
}

std::uint8_t __fastcall icon(const void*, void*) noexcept {
  event("a=" + std::to_string(current->icon));
  return static_cast<std::uint8_t>(current->icon);
}

std::uint8_t __fastcall find_unit(const std::uint16_t*, void*) noexcept {
  event("s=" + std::to_string(current->unit));
  return static_cast<std::uint8_t>(current->unit);
}

bool __cdecl mode() noexcept {
  event("m=" + std::to_string(current->mode));
  return current->mode != 0U;
}

std::uint8_t __fastcall state(const void*, void*) noexcept {
  event("t=" + std::to_string(current->state));
  return static_cast<std::uint8_t>(current->state);
}

void* __fastcall reset_resource(void* resource) noexcept {
  event("R");
  return resource;
}

bool __fastcall open_resource(
    void*, void*, const char* path) noexcept {
  event(std::string("o=") + path);
  return true;
}

std::uint32_t __fastcall decode_resource(
    void*, void*, std::int32_t index, void* output) noexcept {
  (void)output;
  event("x=" + std::to_string(index));
  return 1;
}

std::uint32_t __fastcall close_resource(std::uint32_t*) noexcept {
  event("C");
  return 1;
}

std::uint32_t __fastcall destroy_resource(std::uint32_t*) noexcept {
  event("X");
  return 1;
}

void* __cdecl movement_overlay(std::uint32_t unit) noexcept {
  event("M=" + std::to_string(unit));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      0x720000U + unit));
}

std::uint32_t __fastcall container(
    void*, void*, std::uint32_t offset, std::uint32_t,
    std::uint32_t) noexcept {
  event("b=" + std::to_string(offset));
  return 0x730000U + offset;
}

void __cdecl select_surface(std::int32_t value) noexcept {
  event("S=" + std::to_string(value));
}

void __cdecl surface_mode(std::uint32_t value) noexcept {
  event("P=" + std::to_string(value));
}

void __cdecl configure_surface(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  event("K=" + std::to_string(first) + ':' + std::to_string(second) + ':' +
        std::to_string(third));
}

void __cdecl draw(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  event("D=" + std::to_string(x) + ':' + std::to_string(y) + ':' +
        std::to_string(width) + ':' + std::to_string(height) + ':' +
        std::to_string(reinterpret_cast<std::uintptr_t>(bitmap)));
}

std::uint32_t __cdecl global_value(std::uint32_t address) noexcept {
  if (address == 0x00486808U) return current->icon_width;
  if (address == 0x0048680CU) return current->icon_height;
  if (address == 0x004868F8U) return current->hit_width;
  return current->hit_height;
}

void* __cdecl icon_window() noexcept {
  return reinterpret_cast<void*>(0x810000U);
}

void* __cdecl hit_window() noexcept {
  return reinterpret_cast<void*>(0x820000U);
}

void* __stdcall set_parent(void* child, void* parent) noexcept {
  event("N=" + std::to_string(reinterpret_cast<std::uintptr_t>(child)) +
        ':' + std::to_string(reinterpret_cast<std::uintptr_t>(parent)));
  return parent;
}

std::int32_t __stdcall set_window_pos(
    void* window, void*, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  event("W=" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) +
        ':' + std::to_string(x) + ':' + std::to_string(y) + ':' +
        std::to_string(width) + ':' + std::to_string(height) + ':' +
        std::to_string(flags));
  return 1;
}

std::int32_t __stdcall move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  event("Q=" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) +
        ':' + std::to_string(x) + ':' + std::to_string(y) + ':' +
        std::to_string(width) + ':' + std::to_string(height) + ':' +
        std::to_string(repaint));
  return 1;
}

std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  event("H=" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) +
        ':' + std::to_string(command));
  return 1;
}

std::int32_t __cdecl client_rect(
    void* window, ActionTerrainRectangle* rectangle) noexcept {
  event("L=" + std::to_string(reinterpret_cast<std::uintptr_t>(window)));
  *rectangle = current->rectangle;
  return 1;
}

void install_hooks() {
  auto& hooks = action_terrain_panel_dependencies();
  hooks.get_dlg_item = &get_item;
  hooks.set_dlg_item_text = &set_text;
  hooks.set_dlg_item_int = &set_int;
  hooks.record_byte_02 = &record_byte_02;
  hooks.record_byte_09 = &record_byte_09;
  hooks.format_description = &description;
  hooks.first_byte = &first_byte;
  hooks.hit_shape = &hit_shape;
  hooks.identify_unit = &identify;
  hooks.action_icon = &icon;
  hooks.find_unit = &find_unit;
  hooks.mode_is_three = &mode;
  hooks.unit_state = &state;
  hooks.reset_resource = &reset_resource;
  hooks.open_resource = &open_resource;
  hooks.decode_resource = &decode_resource;
  hooks.close_resource = &close_resource;
  hooks.destroy_resource = &destroy_resource;
  hooks.movement_overlay = &movement_overlay;
  hooks.container = &container;
  hooks.select_surface = &select_surface;
  hooks.set_surface_mode = &surface_mode;
  hooks.configure_surface = &configure_surface;
  hooks.draw_bitmap = &draw;
  hooks.global_value = &global_value;
  hooks.unit_icon_window = &icon_window;
  hooks.hit_area_window = &hit_window;
  hooks.set_parent = &set_parent;
  hooks.set_window_pos = &set_window_pos;
  hooks.move_window = &move_window;
  hooks.show_window = &show_window;
  hooks.client_rect_in_parent = &client_rect;
}

std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  std::array<std::uint8_t, 0x48> record{};
  record[0x2B] = static_cast<std::uint8_t>(vector.class_index);
  refresh_action_terrain_panel_477b62(
      record.data(), nullptr, reinterpret_cast<void*>(0x600000U));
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
    reset_action_terrain_panel_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
