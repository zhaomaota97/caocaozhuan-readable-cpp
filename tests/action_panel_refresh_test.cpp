#include <caocao/native/action_panel_refresh.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

using namespace caocao::native;

std::uint32_t checks = 0;
std::string events;
std::uint8_t unit_index = 0;
std::array<std::uint32_t, 4> table{};

void expect(bool condition) {
  ++checks;
  if (condition) return;
  std::cerr << checks << '\n';
  std::exit(1);
}

void event(const std::string& value) { events += value + '/'; }

void* __stdcall get_item(void*, std::int32_t id) noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x00700000U + id * 4U));
}

std::int32_t __stdcall enable(void* control, std::int32_t value) noexcept {
  event("e=" + std::to_string(
      (reinterpret_cast<std::uintptr_t>(control) - 0x00700000U) / 4U) +
        ':' + std::to_string(value));
  return 1;
}

std::int32_t __stdcall show(void* control, std::int32_t command) noexcept {
  event("s=" + std::to_string(
      (reinterpret_cast<std::uintptr_t>(control) - 0x00700000U) / 4U) +
        ':' + std::to_string(command));
  return 1;
}

std::int32_t __stdcall set_text(void* control, const char* text) noexcept {
  event("w=" + std::to_string(
      (reinterpret_cast<std::uintptr_t>(control) - 0x00700000U) / 4U) +
        ':' + text);
  return 1;
}

std::int32_t __stdcall set_item_text(
    void*, std::int32_t id, const char* text) noexcept {
  event("t=" + std::to_string(id) + ':' + text);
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
  event("f=" + std::to_string(unit_index));
  return unit_index;
}

const char* __cdecl text(std::uint32_t address) noexcept {
  return address == 0x004B7540U ? "H" : "U";
}

void* __cdecl handle(std::uint32_t address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

std::uint32_t __cdecl value(std::uint32_t address) noexcept {
  return address == 0x004867F8U ? 320U : 240U;
}

void __cdecl status(void* control, std::uint8_t index) noexcept {
  event("w=" + std::to_string(
      (reinterpret_cast<std::uintptr_t>(control) - 0x00700000U) / 4U) +
        ":status" + std::to_string(index));
}

const std::uint8_t* __cdecl container() noexcept {
  event("c");
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(0x00620000U));
}

std::int32_t __fastcall width(const void*, void*) noexcept {
  event("q=17");
  return 17;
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
  event("n=" + std::to_string(reinterpret_cast<std::uintptr_t>(dialog)));
}

void install() {
  auto& hooks = action_panel_refresh_dependencies();
  hooks.get_dlg_item = &get_item;
  hooks.enable_window = &enable;
  hooks.show_window = &show;
  hooks.set_window_text = &set_text;
  hooks.set_dlg_item_text = &set_item_text;
  hooks.set_dlg_item_int = &set_item_int;
  hooks.find_unit = &find_unit;
  hooks.constant_text = &text;
  hooks.window_handle = &handle;
  hooks.global_value = &value;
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
}

void seed(std::uint32_t selected, std::uint16_t identity,
          std::uint8_t class_index = 6U) {
  events.clear();
  set_selected_action_list_index_4b7504(selected);
  for (std::uint32_t index = 0; index < 0x200U; ++index) {
    set_differential_game_lookup_value(
        0x004B6CF0U + index * 4U,
        index < table.size() ? table[index] : 0xFFFFFFFFU);
  }
  seed_differential_unit_records_4b2c50(0U);
  auto* const unit = differential_unit_record_4b2c50(0U);
  unit[0x05] = 2U;
  unit[0x18] = 3U;
  unit[0x1A] = 3U;
  unit[0x19] = 3U;
  unit[0x1B] = 3U;
  unit[0x1C] = 3U;
  set_differential_global_value(0x004B077C, 1234U);

  std::array<std::uint8_t, 0x48> record{};
  record[0] = static_cast<std::uint8_t>(identity);
  record[1] = static_cast<std::uint8_t>(identity >> 8U);
  record[8] = 'N';
  record[9] = 'm';
  record[0x2B] = class_index;
  record[0x2C] = 0xFEU;
  refresh_action_panel_478688(record.data(), nullptr,
                              reinterpret_cast<void*>(0x00600000U));
}

}  // namespace

int main() {
  install();
  table = {0x123U, 0x1AAU, 0x1BBU, 0x1CCU};
  unit_index = 0U;
  seed(0U, 0U);
  expect(events.find("e=1027:0") != std::string::npos);
  expect(events.find("e=1028:1") != std::string::npos);
  expect(events.find("w=1003:H") != std::string::npos);
  expect(events.find("w=1002:Nm") != std::string::npos);
  expect(events.find("t=1015:[") != std::string::npos);
  expect(events.find("i=1074:1234:0") != std::string::npos);
  expect(events.find("q=17/x=17") != std::string::npos);
  expect(events.find("u=1/m=7/p=4:18:0") != std::string::npos);

  unit_index = 0xFFU;
  table = {0x200U, 0x300U, 0x400U, 0x500U};
  seed(1U, 0x0200U);
  expect(events.find("e=1027:1") != std::string::npos);
  expect(events.find("e=1028:0") != std::string::npos);
  expect(events.find("s=1015:0") != std::string::npos);
  expect(events.find("s=1323:0") != std::string::npos);
  expect(events.find("s=1074:0") != std::string::npos);

  seed(0U, 0U, 52U);
  expect(events.find("w=1016:\xB0\xD9\xD0\xD5") != std::string::npos);

  reset_action_panel_refresh_dependencies();
  std::cout << "O\n";
  return 0;
}
