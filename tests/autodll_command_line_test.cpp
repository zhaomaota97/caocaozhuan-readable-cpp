#include "support/command_line_tokenizer_fixture.hpp"

#include <caocao/native/autodll_command_line.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      command_line_tokenizer_test_support::load_vectors(argv[1]);
  if (vectors.size() != 27U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 27;
  }
  for (const auto& vector : vectors) {
    const auto actual = command_line_tokenizer_test_support::run_with(
        vector, &caocao::native::parse_autodll_command_line);
    if (actual.empty()) return 28;
  }
  return 0;
}
