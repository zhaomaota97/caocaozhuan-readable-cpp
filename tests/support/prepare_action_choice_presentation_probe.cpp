#include <prepare_action_choice_presentation_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       prepare_action_choice_presentation_test_support::load_vectors(argv[1])) {
    std::cout << prepare_action_choice_presentation_test_support::run(vector)
              << '\n';
  }
  return 0;
}
