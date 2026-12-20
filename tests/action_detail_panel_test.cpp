#include <caocao/native/action_detail_panel.hpp>

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

using namespace caocao::native;

std::string events;
bool present = true;
std::array<std::uint8_t, 3> units{};
std::array<std::uint8_t, 3> values{};
std::array<std::uint8_t, 3> colors{};

void check(bool condition) {
  static int checks = 0;
  ++checks;
  if (!condition) {
    std::cerr << "check " << checks << " failed: " << events << '\n';
    std::exit(1);
  }
}

void event(const std::string& text) { events += text + '/'; }

std::uintptr_t control(std::int32_t id) {
  return 0x700000U + static_cast<std::uint32_t>(id) * 4U;
}

void* __stdcall get_item(void*, std::int32_t id) noexcept {
  event("g=" + std::to_string(id));
  if (id == 0x56F && !present) return nullptr;
  return reinterpret_cast<void*>(control(id));
}

std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  const auto id = (reinterpret_cast<std::uintptr_t>(window) - 0x700000U) / 4U;
  event("s=" + std::to_string(id) + ':' + std::to_string(command));
  return 1;
}

std::uint32_t __stdcall set_text(
    void*, std::int32_t id, const char* text) noexcept {
  event("w=" + std::to_string(id) + ':' + text);
  return 1;
}

std::int32_t __stdcall set_window_text(
    void* window, const char* text) noexcept {
  const auto id = (reinterpret_cast<std::uintptr_t>(window) - 0x700000U) / 4U;
  event("n=" + std::to_string(id) + ':' + text);
  return 1;
}

std::uint32_t __stdcall set_int(
    void*, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  event("i=" + std::to_string(id) + ':' + std::to_string(value) + ':' +
        std::to_string(signed_value));
  return 1;
}

std::int32_t __stdcall redraw(
    void* window, const void*, void*, std::uint32_t flags) noexcept {
  const auto id = (reinterpret_cast<std::uintptr_t>(window) - 0x700000U) / 4U;
  event("r=" + std::to_string(id) + ':' + std::to_string(flags));
  return 1;
}

std::uint8_t __fastcall record_unit(
    const void*, void*, std::uint32_t index) noexcept {
  return units[index];
}

std::uint8_t __fastcall record_value(
    const void*, void*, std::uint32_t index) noexcept {
  return values[index];
}

void* __fastcall resolve_entry(const void* entry, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(entry);
  const auto unit = (address - 0x004A1140U) / 0x19U;
  return reinterpret_cast<void*>(0x610000U + unit * 0x20U);
}

void __cdecl format_entry(
    char* output, const char* format, const void* entry) noexcept {
  const auto pointer = reinterpret_cast<std::uintptr_t>(entry);
  if (pointer >= 0x610000U && pointer < 0x610000U + 0x68U * 0x20U) {
    std::snprintf(output, 256, format, "E0");
    return;
  }
  std::snprintf(output, 256, format, static_cast<const char*>(entry));
}

void __fastcall format_unit(
    void*, void*, char* output, std::uint32_t unit,
    std::uint32_t value) noexcept {
  (void)unit;
  output[0] = value < 10U ? static_cast<char>('0' + value) : 'X';
  output[1] = '\0';
}

std::uint8_t __fastcall color_field(
    const void* entry, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(entry);
  const auto unit = (address - 0x004A1140U) / 0x19U;
  return colors[unit];
}

void __fastcall set_color(
    void* object, void*, std::uint32_t value) noexcept {
  event("k=" + std::to_string(
      reinterpret_cast<std::uintptr_t>(object)) + ':' +
      std::to_string(value));
}

void install_hooks() {
  auto& hooks = action_detail_panel_dependencies();
  hooks.get_dlg_item = &get_item;
  hooks.show_window = &show_window;
  hooks.set_window_text = &set_window_text;
  hooks.set_dlg_item_text = &set_text;
  hooks.set_dlg_item_int = &set_int;
  hooks.redraw_window = &redraw;
  hooks.record_unit = &record_unit;
  hooks.record_value = &record_value;
  hooks.resolve_entry = &resolve_entry;
  hooks.format_entry_text = &format_entry;
  hooks.format_unit_text = &format_unit;
  hooks.color_field = &color_field;
  hooks.set_color = &set_color;
}

}  // namespace

int main() {
  install_hooks();
  std::array<std::uint8_t, 0x48> record{};

  present = false;
  events.clear();
  refresh_action_detail_panel_476eab(
      record.data(), nullptr, reinterpret_cast<void*>(0x600000U));
  check(events == "g=1391/");

  present = true;
  units = {0xFFU, 0xFFU, 0xFFU};
  events.clear();
  refresh_action_detail_panel_476eab(
      record.data(), nullptr, reinterpret_cast<void*>(0x600000U));
  check(events.find("n=1391:") != std::string::npos);
  check(events.find("s=1422:0") != std::string::npos);
  check(events.find("w=1401:") != std::string::npos);

  units = {0U, 1U, 2U};
  values = {1U, 2U, 3U};
  colors = {0x2AU, 0x68U, 0xFFU};
  events.clear();
  refresh_action_detail_panel_476eab(
      record.data(), nullptr, reinterpret_cast<void*>(0x600000U));
  check(events.find("i=1392:1:0/") != std::string::npos);
  check(events.find("r=1422:1/") != std::string::npos);
  check(events.find("s=1422:5/") != std::string::npos);
  check(events.find("w=1401:1/") != std::string::npos);
  check(events.find("i=1395:2:0/") != std::string::npos);
  check(events.find("r=1423:1/") != std::string::npos);
  check(events.find("s=1423:5/") != std::string::npos);
  check(events.find("w=1400:2/") != std::string::npos);
  check(events.find("w=1402:3/") != std::string::npos);
  check(events.find("k=4943064:42/") != std::string::npos);

  reset_action_detail_panel_dependencies();
  std::cout << "O\n";
  return 0;
}
