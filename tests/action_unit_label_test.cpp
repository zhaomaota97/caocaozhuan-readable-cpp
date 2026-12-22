#include "support/action_unit_label_fixture.hpp"

int main() {
  using namespace action_unit_label_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_unit_label.tsv");
  if (vectors.empty()) return 1;
  for (const auto& vector : vectors) (void)run(vector);
  caocao::native::reset_action_unit_label_dependencies();
  const auto& dependencies = caocao::native::action_unit_label_dependencies();
  return dependencies.active_40c76e != nullptr &&
      dependencies.format_label_461ef3 != nullptr ? 0 : 1;
}
