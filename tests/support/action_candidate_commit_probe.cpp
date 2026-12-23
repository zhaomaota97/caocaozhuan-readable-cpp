#include "action_candidate_commit_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  const bool print_traces = argc == 3 &&
      std::string(argv[2]) ==
          std::string{'-', '-', 't', 'r', 'a', 'c', 'e'};
  try {
    for (const auto& vector :
         action_candidate_commit_test_support::load_vectors(argv[1])) {
      std::cout << action_candidate_commit_test_support::run(vector) << '\n';
      if (print_traces) {
        std::cerr << vector.name << ':' <<
            action_candidate_commit_test_support::context().events << '\n';
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
