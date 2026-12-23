#include <item_card_text_metric_fixture.hpp>

#include <cstdlib>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const std::string path = argv[1];
  const char marker[] = {'|', 'r', 'e', 's', 'u', 'l', 't', '=', '\0'};
  for (const auto& vector :
       item_card_text_metric_test_support::load_vectors(path)) {
    const auto row = item_card_text_metric_test_support::run(vector);
    const auto position = row.find(marker);
    if (position == std::string::npos) std::abort();
    const auto actual = item_card_text_metric_test_support::parse_hex(
        row.substr(position + 8U, 8U));
    if (actual != vector.expected) std::abort();
  }
  return 0;
}
