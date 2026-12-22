#include "support/action_option_dialogs_fixture.hpp"

int main() {
  const auto vectors = action_option_dialogs_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_option_dialogs.tsv");
  if (vectors.size() != 9U) return 1;
  for (const auto& vector : vectors) {
    (void)action_option_dialogs_test_support::run(vector);
  }
  const auto& text_dependencies =
      caocao::native::action_option_text_dialog_dependencies();
  const auto& loop_dependencies =
      caocao::native::action_option_loop_dependencies();
  return text_dependencies.construct_layout != nullptr &&
      text_dependencies.set_text != nullptr &&
      text_dependencies.open_layout_dialog != nullptr &&
      text_dependencies.destroy_layout != nullptr &&
      text_dependencies.construct_composite != nullptr &&
      text_dependencies.open_composite_dialog != nullptr &&
      text_dependencies.destroy_composite != nullptr &&
      loop_dependencies.test_mask != nullptr &&
      loop_dependencies.prompt != nullptr &&
      loop_dependencies.mark_sound != nullptr ? 0 : 2;
}
