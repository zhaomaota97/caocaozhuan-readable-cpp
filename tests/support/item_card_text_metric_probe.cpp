#include <item_card_text_metric_fixture.hpp>

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2 && argc != 3) return 2;
  const std::string filter = argc == 3 ? argv[2] : std::string();
  for (const auto& vector :
       item_card_text_metric_test_support::load_vectors(argv[1])) {
    if (!filter.empty() && vector.name != filter) continue;
    std::cout << item_card_text_metric_test_support::run(vector) << '\n';
  }
  return 0;
}
