#include <caocao/native/action_window_exit.hpp>

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {
using namespace caocao::native;
std::string events;
void __cdecl initialize() noexcept { events += "i"; }
void __cdecl register_exit() noexcept { events += "r"; }
void __fastcall destroy(void* object) noexcept {
  events += object != nullptr ? "d" : "?";
}
void check(bool condition) {
  if (!condition) {
    std::cerr << "check failed; events=" << events << '\n';
    std::exit(1);
  }
}
}  // namespace

int main() {
  auto& hooks = action_window_lifecycle_dependencies();
  hooks.initialize_action_window_lifecycle_dependencies = &initialize;
  hooks.register_exit_action_window_lifecycle_dependencies = &register_exit;
  hooks.destroy_windows = &destroy;
  initialize_action_window();
  check(events == "ir");
  events.clear();
  destroy_action_window_main();
  check(events == "d");
  reset_action_window_lifecycle_dependencies();
  std::cout << "O\n";
  return 0;
}
