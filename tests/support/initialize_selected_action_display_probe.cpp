#include <initialize_selected_action_display_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       initialize_selected_action_display_test_support::
           load_vectors(argv[1])) {
    std::cout << initialize_selected_action_display_test_support::
                     run(vector)
              << '\n';
  }
  return 0;
}
