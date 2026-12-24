#include <caocao/native/koeicda_command_line.hpp>

#include "command_line_tokenizer_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors = command_line_tokenizer_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout << command_line_tokenizer_test_support::run_with(
        vector, &caocao::native::parse_koeicda_command_line) << '\n';
  }
  return vectors.empty() ? 1 : 0;
}
