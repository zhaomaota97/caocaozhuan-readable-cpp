#include "support/action_unit_message_fixture.hpp"

int main() {
  using namespace action_unit_message_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_unit_message.tsv");
  if (vectors.empty()) return 1;
  for (const auto& vector : vectors) (void)run(vector);
  caocao::native::reset_action_unit_message_dependencies();
  const auto& dependencies =
      caocao::native::action_unit_message_dependencies();
  return dependencies.class_byte_action_unit_message_dependencies != nullptr &&
      dependencies.random_modulo != nullptr &&
      dependencies.load_record_action_unit_message_dependencies != nullptr ? 0 : 1;
}
