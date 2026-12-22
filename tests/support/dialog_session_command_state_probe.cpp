#include "dialog_session_command_state_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       dialog_session_command_state_test_support::load_vectors(argv[1])) {
    std::cout << dialog_session_command_state_test_support::format(
        dialog_session_command_state_test_support::run(vector)) << '\n';
  }
  return 0;
}
