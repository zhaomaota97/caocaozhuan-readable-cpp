#include <item_card_text_metric_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const std::string path = argv[1];
  try {
    for (const auto& vector :
         item_card_text_metric_test_support::load_vectors(path)) {
      if (item_card_text_metric_test_support::run(vector).empty()) return 1;
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
