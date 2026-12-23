#include <dialog_action_query_fixture.hpp>

#include <iostream>
#include <string>

#ifndef CAOCAO_SOURCE_DIR
#error CAOCAO_SOURCE_DIR must be defined
#endif

int main() {
  const auto path = std::string(CAOCAO_SOURCE_DIR) +
      "/tests/vectors/dialog_action_query.tsv";
  try {
    for (const auto& vector :
         dialog_action_query_test_support::load_vectors(path)) {
      if (dialog_action_query_test_support::run(vector).empty()) return 1;
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
