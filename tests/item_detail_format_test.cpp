#include "support/item_detail_format_fixture.hpp"

int main() {
  const auto vectors = item_detail_format_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/item_detail_format.tsv");
  if (vectors.size() != 14U) return 1;
  for (const auto& vector : vectors) {
    (void)item_detail_format_test_support::run(vector);
  }
  const auto& hooks = caocao::native::item_detail_label_dependencies();
  return hooks.copy_text != nullptr && hooks.classify_category != nullptr &&
      hooks.band_below_two != nullptr && hooks.scaled_count != nullptr &&
      hooks.format_quantity != nullptr && hooks.format_item_label != nullptr &&
      hooks.format_count != nullptr &&
      hooks.format_prefixed_count != nullptr &&
      hooks.format_empty != nullptr ? 0 : 2;
}
