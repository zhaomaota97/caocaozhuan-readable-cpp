#include <randomized_action_candidate_presentation_fixture.hpp>

#include <iostream>

int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  namespace support = randomized_action_candidate_presentation_test_support;
  for (const auto &vector : support::load_vectors(argv[1])) {
    std::cout << support::run(vector) << '\n';
  }
  return 0;
}
