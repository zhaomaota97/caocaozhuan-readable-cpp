#include "command_line_tokenizer_fixture.hpp"

#include <caocao/native/autodll_command_line.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       command_line_tokenizer_test_support::load_vectors(argv[1])) {
    std::cout << command_line_tokenizer_test_support::run_with(
        vector, &caocao::native::parse_autodll_command_line) << '\n';
  }
  return 0;
}
