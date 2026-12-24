#include <randomized_action_candidate_presentation_fixture.hpp>

#include <iostream>

int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  namespace support = randomized_action_candidate_presentation_test_support;
  const auto vectors = support::load_vectors(argv[1]);
  if (vectors.size() != 24U)
    return 1;
  for (const auto &vector : vectors)
    std::cout << support::run(vector) << '\n';
  return 0;
}
