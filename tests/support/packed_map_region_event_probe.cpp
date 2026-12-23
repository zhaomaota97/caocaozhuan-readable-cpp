#include "packed_map_region_event_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       packed_map_region_event_test_support::load_vectors(argv[1])) {
    std::cout << packed_map_region_event_test_support::run(vector) << '\n';
  }
  return 0;
}
