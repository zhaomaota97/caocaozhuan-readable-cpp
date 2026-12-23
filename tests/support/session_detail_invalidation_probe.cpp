#include <session_detail_invalidation_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (auto& vector : session_detail_invalidation_test_support::load_vectors(
           argv[1])) {
    std::cout << session_detail_invalidation_test_support::run(vector) << '\n';
  }
  return 0;
}
