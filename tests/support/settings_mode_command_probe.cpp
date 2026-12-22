#include <settings_mode_command_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       settings_mode_command_test_support::load_vectors(argv[1])) {
    const auto output = settings_mode_command_test_support::run(vector);
    std::cout << output.events << "state="
              << settings_mode_command_test_support::hex32(output.state)
              << '\n';
  }
  return 0;
}
