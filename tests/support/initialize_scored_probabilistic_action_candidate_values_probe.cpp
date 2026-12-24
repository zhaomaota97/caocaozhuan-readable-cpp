#include <initialize_scored_probabilistic_action_candidate_values_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       initialize_scored_probabilistic_action_candidate_values_test_support::
           load_vectors(argv[1])) {
    std::cout <<
        initialize_scored_probabilistic_action_candidate_values_test_support::
            run(vector)
              << '\n';
  }
  return 0;
}
