#include <caocao/native/action_panel_redraw.hpp>

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

using namespace caocao::native;

std::string events;
void event(const std::string& text) { events += text + '/'; }

void check(bool condition) {
  static int checks = 0;
  ++checks;
  if (!condition) {
    std::cerr << "check " << checks << " failed: " << events << '\n';
    std::exit(1);
  }
}

void* __stdcall get_item(void* dialog, std::int32_t id) noexcept {
  event("g=" + std::to_string(reinterpret_cast<std::uintptr_t>(dialog)) +
        ':' + std::to_string(id));
  return reinterpret_cast<void*>(0x700000U + static_cast<std::uint32_t>(id));
}

std::int32_t __stdcall redraw(
    void* window, const void* rectangle, void* region,
    std::uint32_t flags) noexcept {
  event("R=" + std::to_string(reinterpret_cast<std::uintptr_t>(window)) +
        ':' + std::to_string(reinterpret_cast<std::uintptr_t>(rectangle)) +
        ':' + std::to_string(reinterpret_cast<std::uintptr_t>(region)) + ':' +
        std::to_string(flags));
  return 1;
}

}  // namespace

int main() {
  auto& hooks = action_panel_redraw_dependencies();
  hooks.get_dlg_item = &get_item;
  hooks.redraw_window = &redraw;
  redraw_action_panel_controls_47963c(
      reinterpret_cast<void*>(0x600000U));
  check(events ==
        "g=6291456:1376/R=7341408:0:0:1/"
        "g=6291456:1380/R=7341412:0:0:1/"
        "g=6291456:1381/R=7341413:0:0:1/");
  reset_action_panel_redraw_dependencies();
  std::cout << "O\n";
  return 0;
}
