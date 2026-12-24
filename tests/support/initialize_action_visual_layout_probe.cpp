#include <initialize_action_visual_layout_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       initialize_action_visual_layout_test_support::load_vectors(argv[1])) {
    std::cout << initialize_action_visual_layout_test_support::run(vector)
              << '\n';
  }
  return 0;
}
