#include <action_record_delta_selection_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       action_record_delta_selection_test_support::load_vectors(argv[1])) {
    const auto output =
        action_record_delta_selection_test_support::run(vector);
    std::cout << output.events << "state="
              << action_record_delta_selection_test_support::hex32(
                     output.state)
              << '\n';
  }
  return 0;
}
