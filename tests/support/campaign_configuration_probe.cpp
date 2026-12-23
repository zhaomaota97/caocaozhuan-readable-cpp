#include "campaign_configuration_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       campaign_configuration_test_support::load_vectors(argv[1])) {
    std::cout << campaign_configuration_test_support::run(vector).line
              << '\n';
  }
  return 0;
}
