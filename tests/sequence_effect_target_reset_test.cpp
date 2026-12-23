#include <sequence_effect_target_reset_fixture.hpp>

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    const auto vectors =
        sequence_effect_target_reset_test_support::load_vectors(argv[1]);
    for (const auto& vector : vectors) {
      if (sequence_effect_target_reset_test_support::run(vector).empty()) return 1;
    }
    std::cout << "PASS: " << vectors.size()
              << " sequence effect target reset vectors execute\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
