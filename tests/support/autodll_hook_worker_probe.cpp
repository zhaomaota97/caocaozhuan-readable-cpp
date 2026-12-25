#include "autodll_hook_worker_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      autodll_hook_worker_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout << autodll_hook_worker_test_support::run(vector) << '\n';
  }
  std::cout << autodll_hook_worker_test_support::run_callback_probe() << '\n';
  std::cout << autodll_hook_worker_test_support::run_worker_probe() << '\n';
  return vectors.empty() ? 1 : 0;
}
