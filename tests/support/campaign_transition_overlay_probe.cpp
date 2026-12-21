#include "campaign_transition_overlay_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector :
         campaign_transition_overlay_test_support::load_vectors(argv[1])) {
      std::cout << campaign_transition_overlay_test_support::run(vector)
                << '\n';
      std::cout << campaign_transition_overlay_test_support::run_begin(vector)
                << '\n';
      std::cout << campaign_transition_overlay_test_support::run_victory(vector)
                << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
