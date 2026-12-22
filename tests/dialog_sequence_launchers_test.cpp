#include "support/dialog_sequence_launchers_fixture.hpp"

int main() {
  const auto vectors =
      dialog_sequence_launchers_test_support::load_vectors(
          CAOCAO_SOURCE_DIR "/tests/vectors/dialog_sequence_launchers.tsv");
  if (vectors.size() != 8U) return 1;
  for (const auto& vector : vectors) {
    (void)dialog_sequence_launchers_test_support::run(vector);
  }
  const auto& hooks =
      caocao::native::dialog_sequence_launcher_dependencies();
  return hooks.construct_primary_dialog != nullptr &&
      hooks.open_primary_dialog != nullptr &&
      hooks.destroy_primary_dialog != nullptr &&
      hooks.construct_low_mode_dialog != nullptr &&
      hooks.open_low_mode_dialog != nullptr &&
      hooks.destroy_low_mode_dialog != nullptr &&
      hooks.construct_high_mode_dialog != nullptr &&
      hooks.open_high_mode_dialog != nullptr &&
      hooks.destroy_high_mode_dialog != nullptr ? 0 : 2;
}
