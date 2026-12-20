#include <caocao/native/action_dialog_lifecycle.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

using namespace caocao::native;

std::string events;
void event(const char* value) { events += value; }

void check(bool condition) {
  if (!condition) std::exit(1);
}

std::int32_t __stdcall is_window(void* window) noexcept {
  event("i");
  return window == reinterpret_cast<void*>(0x61000000U) ? 1 : 0;
}
std::intptr_t __stdcall create_dialog(
    void*, const char*, void*, void*, std::intptr_t) noexcept {
  event("c");
  return 0x77000000;
}
std::int32_t __stdcall show_window(void*, std::int32_t) noexcept {
  event("s");
  return 1;
}
void __cdecl prepare() noexcept { event("p"); }
void __cdecl close() noexcept { event("x"); }
void __cdecl reset() noexcept { event("r"); }

}  // namespace

int main() {
  auto& hooks = action_dialog_lifecycle_dependencies();
  hooks.is_window = &is_window;
  hooks.create_dialog = &create_dialog;
  hooks.show_window = &show_window;
  hooks.prepare_dialog_4607ff = &prepare;
  hooks.close_session_47645e = &close;
  hooks.reset_game_status_426c32 = &reset;

  set_program_instance_handle_4b6a60(0x40000000U);
  set_game_window_handle_4b6a68(0x40100000U);
  set_secondary_window_handle_4b7508(0U);
  set_selected_action_list_index_4b7504(7U);
  check(open_action_dialog_479b59() == 1U);
  check(events == "ics");
  check(selected_action_list_index_4b7504() == 0U);
  check(auxiliary_window_snapshot().secondary_window_4b7508 == 0x77000000U);

  events.clear();
  set_secondary_window_handle_4b7508(0x61000000U);
  check(initialize_action_dialog_479bbd());
  check(events == "isp");

  events.clear();
  close_action_dialog_479bd9();
  check(events == "sx");

  events.clear();
  set_popup_window_handle_4b5fd8(0x62000000U);
  set_auxiliary_window_handle_4b5fdc(0x63000000U);
  hide_action_dialog_479bf1();
  check(events == "sssr");
  const auto menu = menu_reset_values_48bae0();
  check(menu[0] == 0xffffU && menu[1] == 0xffffU && menu[2] == 0xffffU);

  reset_action_dialog_lifecycle_dependencies();
  std::cout << "O\n";
  return 0;
}
