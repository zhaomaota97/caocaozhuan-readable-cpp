#include <caocao/native/action_adjacent_unit_effect.hpp>
#include <caocao/native/action_availability.hpp>
#include <caocao/native/action_commands.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <iostream>

int main() {
  caocao::native::reset_action_availability_dispatch_dependencies();
  const auto& defaults =
      caocao::native::action_availability_dispatch_dependencies();
  const bool wired =
      defaults.special_action ==
          &caocao::native::animate_action_adjacent_unit_effect &&
      defaults.availability == &caocao::native::action_availability_value &&
      defaults.random_below == &caocao::native::random_less_than &&
      defaults.saturating_subtract ==
          &caocao::native::byte_saturating_subtract &&
      defaults.update_action == &caocao::native::apply_action_command;
  if (!wired) {
    std::cerr << "action availability production defaults are disconnected\n";
    return 1;
  }
  std::cout << "PASS: action availability production defaults\n";
  return 0;
}
