#include <caocao/native/action_unit_panel.hpp>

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
std::uint16_t status_id = 0;
std::array<std::uint8_t, 5> selectors{};
bool counts_visible = true;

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
  return reinterpret_cast<void*>(0x700000U);
}

std::uint32_t __stdcall set_int(
    void*, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  event("i=" + std::to_string(id) + ':' + std::to_string(value) + ':' +
        std::to_string(signed_value));
  return 1;
}

std::uint32_t __stdcall set_text(
    void*, std::int32_t id, const char* text) noexcept {
  event("w=" + std::to_string(id) + ':' + text);
  return 1;
}

std::uint8_t __fastcall selector_zero(
    const void*, void*, std::uint32_t doubled) noexcept {
  event("q0=" + std::to_string(doubled));
  return selectors[0];
}

std::uint8_t __fastcall selector_one(
    const void*, void*, std::uint32_t doubled) noexcept {
  event("q1=" + std::to_string(doubled));
  return selectors[1];
}

std::uint8_t __fastcall selector_two(
    const void*, void*, std::uint32_t doubled) noexcept {
  event("q2=" + std::to_string(doubled));
  return selectors[2];
}

std::uint8_t __fastcall selector_three(
    const void*, void*, std::uint32_t doubled) noexcept {
  event("q3=" + std::to_string(doubled));
  return selectors[3];
}

std::uint8_t __fastcall selector_four(
    const void*, void*, std::uint32_t doubled) noexcept {
  event("q4=" + std::to_string(doubled));
  return selectors[4];
}

std::uint16_t __fastcall selected_status(
    const void*, void*) noexcept {
  event("u=" + std::to_string(status_id));
  return status_id;
}

void __cdecl format_status(
    char* output, std::uint32_t value) noexcept {
  event("f=" + std::to_string(value));
  std::snprintf(output, 8, "S%02X", static_cast<unsigned int>(value));
}

bool __cdecl configuration_is_clear(std::uint32_t value) noexcept {
  event("c=" + std::to_string(value));
  return counts_visible;
}

void install_hooks() {
  auto& hooks = action_unit_panel_dependencies();
  hooks.get_dlg_item = &get_item;
  hooks.set_dlg_item_int = &set_int;
  hooks.set_dlg_item_text = &set_text;
  hooks.selector_zero = &selector_zero;
  hooks.selector_two = &selector_two;
  hooks.selector_one = &selector_one;
  hooks.selector_three = &selector_three;
  hooks.selector_four = &selector_four;
  hooks.status_id = &selected_status;
  hooks.format_status = &format_status;
  hooks.configuration_is_clear = &configuration_is_clear;
}

}  // namespace

int main() {
  install_hooks();
  std::array<std::uint8_t, 0x48> record{};
  record[0x27] = 0xFEU;
  record[0x29] = 0x0AU;

  present = false;
  events.clear();
  refresh_action_unit_panel_4783c1(
      record.data(), nullptr, reinterpret_cast<void*>(0x600000U));
  check(events == "g=1446/");

  present = true;
  status_id = 0xADU;
  selectors = {0x12U, 0x34U, 0x56U, 0x78U, 0x9AU};
  counts_visible = true;
  events.clear();
  refresh_action_unit_panel_4783c1(
      record.data(), nullptr, reinterpret_cast<void*>(0x600000U));
  check(events ==
        "g=1446/q0=1/i=1018:18:0/q2=1/i=1377:86:0/"
        "q1=1/i=1009:52:0/q3=1/i=1378:120:0/"
        "q4=1/i=1379:154:0/u=173/f=173/w=1446:SAD/"
        "c=173/w=1486:\xB3\xF6\xD5\xF3\xCA\xFD 254  "
        "\xB3\xB7\xCD\xCB\xCA\xFD 10/");

  status_id = 0xAEU;
  counts_visible = true;
  events.clear();
  refresh_action_unit_panel_4783c1(
      record.data(), nullptr, reinterpret_cast<void*>(0x600000U));
  check(events.find("f=") == std::string::npos);
  check(events.find("w=1446:/") != std::string::npos);
  check(events.find("c=174/") != std::string::npos);

  status_id = 0xAFU;
  counts_visible = false;
  events.clear();
  refresh_action_unit_panel_4783c1(
      record.data(), nullptr, reinterpret_cast<void*>(0x600000U));
  check(events.find("w=1446:/") != std::string::npos);
  check(events.find("c=175/w=1486:/") != std::string::npos);

  reset_action_unit_panel_dependencies();
  std::cout << "O\n";
  return 0;
}
