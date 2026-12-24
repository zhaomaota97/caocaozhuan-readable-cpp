#include "autodll_process_notification_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      autodll_process_notification_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout << autodll_process_notification_test_support::run(vector) << '\n';
  }
  return vectors.empty() ? 1 : 0;
}
