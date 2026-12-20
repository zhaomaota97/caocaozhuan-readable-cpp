#include <caocao/native/action_terrain_panel.hpp>

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

using namespace caocao::native;

std::string events;
bool present = true;
std::uint32_t class_index = 3;
std::array<std::uint8_t, 27> class_record{};
std::uint8_t action_icon = 1;
std::uint8_t found_unit = 0xFF;
std::uint8_t unit_state = 2;
bool mode_three = false;

void check(bool condition) {
  static int checks = 0;
  ++checks;
  if (!condition) {
    std::cerr << "check " << checks << " failed: " << events << '\n';
    std::exit(1);
  }
}

void event(const std::string& text) { events += text + '/'; }

void* __stdcall get_item(void*, std::int32_t id) noexcept {
  event("g=" + std::to_string(id));
  if (id == 0x5A6 && !present) return nullptr;
  return reinterpret_cast<void*>(0x700000U + static_cast<std::uint32_t>(id));
}

std::uint32_t __stdcall set_text(
    void*, std::int32_t id, const char* text) noexcept {
  event("w=" + std::to_string(id) + ':' + text);
  return 1;
}

std::uint32_t __stdcall set_int(
    void*, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  event("i=" + std::to_string(id) + ':' + std::to_string(value) + ':' +
        std::to_string(signed_value));
  return 1;
}

std::uint8_t __fastcall record_byte(
    std::size_t offset, std::int32_t index) noexcept {
  const auto at = offset + static_cast<std::size_t>(index);
  const auto value = at < class_record.size() ? class_record[at] : 0U;
  event("r" + std::to_string(offset) + '=' + std::to_string(index) + ':' +
        std::to_string(value));
  return static_cast<std::uint8_t>(value);
}

std::uint8_t __fastcall record_byte_02(
    const void*, void*, std::int32_t index) noexcept {
  return record_byte(2, index);
}

std::uint8_t __fastcall record_byte_09(
    const void*, void*, std::int32_t index) noexcept {
  return record_byte(9, index);
}

void __cdecl description(char* output, std::uint32_t value) noexcept {
  event("d=" + std::to_string(value));
  std::snprintf(output, 8, "D%02X", static_cast<unsigned int>(value));
}

std::uint8_t __fastcall first_byte(const void*, void*) noexcept {
  event("v=" + std::to_string(class_record[0]));
  return class_record[0];
}

std::uint8_t __fastcall hit_shape(const void*, void*) noexcept {
  event("h=" + std::to_string(class_record[1]));
  return class_record[1];
}

std::uint16_t __fastcall identify(const void*, void*) noexcept {
  event("u=identify");
  return 1;
}

std::uint8_t __fastcall icon(const void*, void*) noexcept {
  event("a=" + std::to_string(action_icon));
  return action_icon;
}

std::uint8_t __fastcall find_unit(const std::uint16_t*, void*) noexcept {
  event("s=" + std::to_string(found_unit));
  return found_unit;
}

bool __cdecl mode() noexcept {
  event(std::string("m=") + (mode_three ? '3' : '0'));
  return mode_three;
}

std::uint8_t __fastcall state(const void*, void*) noexcept {
  event("t=" + std::to_string(unit_state));
  return unit_state;
}

void* __fastcall reset_resource(void* resource) noexcept {
  event("R=" + std::to_string(reinterpret_cast<std::uintptr_t>(resource)));
  return resource;
}

bool __fastcall open_resource(
    void*, void*, const char* path) noexcept {
  event(std::string("o=") + path);
  return true;
}

std::uint32_t __fastcall decode_resource(
    void*, void*, std::int32_t index, void* output) noexcept {
  event("x=" + std::to_string(index) + ':' +
        std::to_string(reinterpret_cast<std::uintptr_t>(output)));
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
  event("G=" + std::to_string(address));
  if (address == 0x00486808U || address == 0x0048680CU) return 48U;
  return 64U;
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
  rectangle->left = 10;
  rectangle->top = 20;
  rectangle->right = 110;
  rectangle->bottom = 100;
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

void refresh(std::array<std::uint8_t, 0x48>& record) {
  refresh_action_terrain_panel_477b62(
      record.data(), nullptr, reinterpret_cast<void*>(0x600000U));
}

}  // namespace

int main() {
  install_hooks();
  std::array<std::uint8_t, 0x48> record{};
  record[0x2B] = 3;

  present = false;
  events.clear();
  refresh(record);
  check(events == "g=1446/");

  present = true;
  class_record.fill(0);
  class_record[0] = 9;
  class_record[1] = 7;
  class_record[2] = 0;
  class_record[3] = 4;
  class_record[4] = 3;
  class_record[5] = 2;
  class_record[6] = 1;
  class_record[13] = 1;
  class_record[23] = 1;
  events.clear();
  refresh(record);
  check(events.find("w=1016:\xC7\xE1\xB2\xBD\xB1\xF8/") !=
        std::string::npos);
  check(events.find("w=1448:\xB9\xAD/") != std::string::npos);
  check(events.find("w=1447:\xEE\xF8\xBC\xD7/") != std::string::npos);
  check(events.find("w=1140:\xB5\xD8\xCF\xC2/") != std::string::npos);
  check(events.find("w=1377:A/") != std::string::npos);
  check(events.find("w=1009:S/") != std::string::npos);
  check(events.find("w=1378:B/") != std::string::npos);
  check(events.find("w=1379:C/") != std::string::npos);
  check(events.find("i=1380:9:0/") != std::string::npos);
  check(events.find("w=1446:D03/") != std::string::npos);
  check(events.find("o=UNIT_MOV.E5/") != std::string::npos);
  check(events.find("x=3:") != std::string::npos);
  check(events.find("o=HITAREA.E5/x=7:") != std::string::npos);
  check(events.find("S=2/P=7/K=4:18:0/") != std::string::npos);
  check(events.find("W=" + std::to_string(0x700000U + 0x3FAU) +
                    ":35:35:50:50:12/") != std::string::npos);
  check(events.find("W=" + std::to_string(0x700000U + 0x5A9U) +
                    ":27:27:66:66:12/") != std::string::npos);
  check(events.find("S=0/") != std::string::npos);
  check(events.rfind("S=0/X/") != std::string::npos);

  mode_three = true;
  action_icon = 2;
  found_unit = 0x10;
  unit_state = 2;
  events.clear();
  refresh(record);
  check(events.find("s=16/m=3/t=2/") !=
        std::string::npos);
  check(events.find("m=3/M=16/") != std::string::npos);
  check(events.find("o=UNIT_MOV.E5/") == std::string::npos);

  action_icon = 3;
  found_unit = 0x72;
  unit_state = 3;
  events.clear();
  refresh(record);
  check(events.find("s=114/m=3/t=3/") !=
        std::string::npos);
  check(events.find("m=3/M=114/") != std::string::npos);

  action_icon = 4;
  found_unit = 0x73;
  unit_state = 0;
  events.clear();
  refresh(record);
  check(events.find("s=115/m=3/") != std::string::npos);
  check(events.find("o=UNIT_MOV.E5/b=") !=
        std::string::npos);
  check(events.find("x=12:") != std::string::npos);
  check(events.find("M=115/") == std::string::npos);
  check(events.find("t=") == std::string::npos);

  reset_action_terrain_panel_dependencies();
  std::cout << "O\n";
  return 0;
}
