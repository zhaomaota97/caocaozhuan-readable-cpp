#include "support/action_range_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  try {
    const auto vectors = action_range_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/action_range.tsv");
    if (vectors.size() < 35U) {
      std::cerr << "action-range vector coverage is too small\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto output = action_range_test_support::run(vector);
      const auto expected = "result=" +
          action_range_test_support::detail::hex8(vector.expected);
      if (output.find(expected) == std::string::npos) {
        std::cerr << "action-range mismatch: " << output << '\n';
        return 1;
      }
    }
    action_range_test_support::detail::Vector default_branch;
    default_branch.name = "default-unit-action-class";
    default_branch.operation = "default-branch";
    default_branch.action_index = 7;
    default_branch.class_input = 0x2AU;
    default_branch.expected = 0x2AU;
    const auto output = action_range_test_support::run(default_branch);
    if (output.find("result=0000002a") == std::string::npos) {
      std::cerr << "default action-range branch mismatch: " << output << '\n';
      return 1;
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
