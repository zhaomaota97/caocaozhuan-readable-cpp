#include <caocao/native/action_summary_panel.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

namespace {

using namespace caocao::native;

std::uint32_t checks = 0;
std::string events;
std::uint8_t current_unit = 0xFFU;
std::uint8_t current_score = 0U;
std::uint8_t current_team = 0U;
bool presence_control_exists = true;

void expect(bool condition) {
  ++checks;
  if (condition) return;
  std::cerr << checks << '\n';
  std::exit(1);
}

void event(const std::string& text) { events += text + '/'; }

std::uintptr_t control_pointer(std::int32_t id) {
  return 0x700000U + static_cast<std::uint32_t>(id) * 4U;
}

std::int32_t control_id(void* window) {
  const auto pointer = reinterpret_cast<std::uintptr_t>(window);
  return static_cast<std::int32_t>((pointer - 0x700000U) / 4U);
}

void* __stdcall get_item(void*, std::int32_t id) noexcept {
  event("g=" + std::to_string(id));
  if (id == 0x566 && !presence_control_exists) return nullptr;
  return reinterpret_cast<void*>(control_pointer(id));
}

std::uint32_t __stdcall set_item_int(
    void*, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  event("i=" + std::to_string(id) + ':' + std::to_string(value) + ':' +
        std::to_string(signed_value));
  return 1;
}

std::uint32_t __stdcall set_item_text(
    void*, std::int32_t id, const char* text) noexcept {
  event("w=" + std::to_string(id) + ':' + text);
  return 1;
}

std::int32_t __stdcall redraw(
    void* window, const void* rect, void* region,
    std::uint32_t flags) noexcept {
  event("r=" + std::to_string(control_id(window)) + ':' +
        std::to_string(reinterpret_cast<std::uintptr_t>(rect)) + ':' +
        std::to_string(reinterpret_cast<std::uintptr_t>(region)) + ':' +
        std::to_string(flags));
  return 1;
}

std::uint8_t __fastcall find_unit(
    const std::uint16_t* identifier, void*) noexcept {
  event("f=" + std::to_string(current_unit) + ':' +
        std::to_string(*identifier));
  return current_unit;
}

std::uint8_t __fastcall score(const void* record, void*) noexcept {
  const auto identifier = static_cast<const std::uint16_t*>(record);
  event("s=" + std::to_string(current_score) + ':' +
        std::to_string(*identifier));
  return current_score;
}

const void* __cdecl unit_record(std::uint32_t index) noexcept {
  event("u=" + std::to_string(index));
  return reinterpret_cast<const void*>(0x620000U + index * 0x24U);
}

std::uint8_t __fastcall team(const void*, void*) noexcept {
  event("t=" + std::to_string(current_unit) + ':' +
        std::to_string(current_team));
  return current_team;
}

std::uint32_t __cdecl mode() noexcept {
  return differential_action_summary_mode_48e9a8();
}

}  // namespace

int main() {
  auto& hooks = action_summary_panel_dependencies();
  hooks.get_dlg_item = &get_item;
  hooks.set_dlg_item_int = &set_item_int;
  hooks.set_dlg_item_text = &set_item_text;
  hooks.redraw_window = &redraw;
  hooks.find_unit = &find_unit;
  hooks.action_score = &score;
  hooks.unit_record = &unit_record;
  hooks.unit_team = &team;
  hooks.summary_mode = &mode;

  std::array<std::uint16_t, 2> record = {0x1234U, 0};

  events.clear();
  presence_control_exists = false;
  refresh_action_summary_panel_476987(record.data(), nullptr,
                                      reinterpret_cast<void*>(0x600000U));
  expect(events == "g=1382/");

  presence_control_exists = true;
  current_unit = 0xFFU;
  current_score = 42U;
  set_differential_action_summary_mode_48e9a8(1U);
  events.clear();
  refresh_action_summary_panel_476987(record.data(), nullptr,
                                      reinterpret_cast<void*>(0x600000U));
  expect(events == "g=1382/f=255:4660/s=42:4660/i=1008:42:0/");

  current_unit = 3U;
  current_team = 3U;
  events.clear();
  refresh_action_summary_panel_476987(record.data(), nullptr,
                                      reinterpret_cast<void*>(0x600000U));
  expect(events ==
         "g=1382/f=3:4660/u=3/t=3:3/s=42:4660/i=1008:42:0/");

  current_team = 4U;
  events.clear();
  refresh_action_summary_panel_476987(record.data(), nullptr,
                                      reinterpret_cast<void*>(0x600000U));
  expect(events ==
         "g=1382/f=3:4660/u=3/t=3:4/s=42:4660/w=1008:44 ( +2 )/");

  set_differential_action_summary_mode_48e9a8(0U);
  events.clear();
  refresh_action_summary_panel_476987(record.data(), nullptr,
                                      reinterpret_cast<void*>(0x600000U));
  expect(events.find(
             "g=1382/f=3:4660/u=3/t=3:4/s=42:4660/w=1008:44 ( +2 )/") == 0U);
  for (std::int32_t id = 0x566; id <= 0x56A; ++id) {
    expect(events.find("g=" + std::to_string(id) + "/r=" +
                       std::to_string(id) + ":0:0:1/") != std::string::npos);
  }

  current_score = 255U;
  events.clear();
  refresh_action_summary_panel_476987(record.data(), nullptr,
                                      reinterpret_cast<void*>(0x600000U));
  expect(events.find("w=1008:257 ( +2 )/") != std::string::npos);

  events.clear();
  redraw_action_summary_children_476a79(
      reinterpret_cast<void*>(0x600000U));
  expect(events ==
         "g=1382/r=1382:0:0:1/g=1383/r=1383:0:0:1/"
         "g=1384/r=1384:0:0:1/g=1385/r=1385:0:0:1/"
         "g=1386/r=1386:0:0:1/");

  reset_action_summary_panel_dependencies();
  set_differential_action_summary_mode_48e9a8(0U);
  std::cout << "O\n";
  return 0;
}
