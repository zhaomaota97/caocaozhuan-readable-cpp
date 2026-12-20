#include <caocao/native/complete_action_layout.hpp>

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

using namespace caocao::native;

std::string events;
std::uint32_t width = 48;
std::uint32_t height = 40;
CompleteActionLayoutRectangle rectangle{};

void event(const std::string& text) { events += text + '/'; }

void check(bool condition) {
  static int checks = 0;
  ++checks;
  if (!condition) {
    std::cerr << "check " << checks << " failed: " << events << '\n';
    std::exit(1);
  }
}

std::uint32_t __cdecl window_value(std::uint32_t address) noexcept {
  if (address == 0x004B7508U) return 0x600000U;
  if (address == 0x004B5FD0U) return 0x810000U;
  if (address == 0x004867F8U) return width;
  return height;
}

void* __stdcall get_item(void*, std::int32_t id) noexcept {
  event("g=" + std::to_string(id));
  return reinterpret_cast<void*>(0x700000U + static_cast<std::uint32_t>(id));
}

void* __stdcall set_parent(void* child, void* parent) noexcept {
  event("N=" + std::to_string(reinterpret_cast<std::uintptr_t>(child)) + ':' +
        std::to_string(reinterpret_cast<std::uintptr_t>(parent)));
  return parent;
}

std::int32_t __cdecl client_rect(
    void* window, CompleteActionLayoutRectangle* value) noexcept {
  event("L=" + std::to_string(reinterpret_cast<std::uintptr_t>(window)));
  *value = rectangle;
  return 1;
}

std::int32_t __stdcall set_window_pos(
    void* window, void*, std::int32_t x, std::int32_t y,
    std::int32_t cx, std::int32_t cy, std::uint32_t flags) noexcept {
  event("W=" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) + ':' +
        std::to_string(x) + ':' + std::to_string(y) + ':' +
        std::to_string(cx) + ':' + std::to_string(cy) + ':' +
        std::to_string(flags));
  return 1;
}

std::int32_t __stdcall move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t cx,
    std::int32_t cy, std::int32_t repaint) noexcept {
  event("Q=" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) + ':' +
        std::to_string(x) + ':' + std::to_string(y) + ':' +
        std::to_string(cx) + ':' + std::to_string(cy) + ':' +
        std::to_string(repaint));
  return 1;
}

std::int32_t __stdcall show_window(void* window, std::int32_t command) noexcept {
  event("H=" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) + ':' +
        std::to_string(command));
  return 1;
}

void install() {
  auto& hooks = complete_action_layout_dependencies();
  hooks.get_dlg_item = &get_item;
  hooks.window_value = &window_value;
  hooks.set_parent = &set_parent;
  hooks.client_rect = &client_rect;
  hooks.set_window_pos = &set_window_pos;
  hooks.move_window = &move_window;
  hooks.show_window = &show_window;
}

}  // namespace

int main() {
  install();
  rectangle = {0, 0, 100, 100};
  events.clear();
  complete_action_layout_460863();
  check(events ==
        "g=1076/N=8454144:7341108/g=1076/L=7341108/"
        "g=1076/W=7341108:25:29:50:42:12/"
        "Q=8454144:0:0:48:40:0/H=8454144:5/");

  width = 1;
  height = 1;
  rectangle = {-10, -20, 5, 9};
  events.clear();
  complete_action_layout_460863();
  check(events.find("W=7341108:-4:-7:3:3:12/") != std::string::npos);

  width = 0xFFFFFFFFU;
  height = 0xFFFFFFFFU;
  rectangle = {static_cast<std::int32_t>(0x80000000U),
               static_cast<std::int32_t>(0x80000001U),
               static_cast<std::int32_t>(0x7FFFFFFFU),
               static_cast<std::int32_t>(0x7FFFFFFEU)};
  events.clear();
  complete_action_layout_460863();
  check(events.find("W=7341108:-1:-1:1:1:12/") !=
        std::string::npos);
  check(events.find("Q=8454144:0:0:-1:-1:0/") != std::string::npos);

  reset_complete_action_layout_dependencies();
  std::cout << "O\n";
  return 0;
}
