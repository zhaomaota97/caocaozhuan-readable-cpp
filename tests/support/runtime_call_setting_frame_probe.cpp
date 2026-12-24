#include "runtime_call_setting_frame_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      runtime_call_setting_frame_test_support::load_vectors(argv[1]);
  if (vectors.empty()) return 3;
  for (const auto& vector : vectors) {
    std::cout << runtime_call_setting_frame_test_support::describe(
                     vector, runtime_call_setting_frame_test_support::run(vector))
              << '\n';
  }
  return 0;
}
