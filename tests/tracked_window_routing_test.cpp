#include "support/tracked_window_routing_fixture.hpp"

int main() {
  const auto vectors = tracked_window_routing_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/tracked_window_routing.tsv");
  if (vectors.size() != 7U) return 1;
  for (const auto& vector : vectors) {
    (void)tracked_window_routing_test_support::run(vector);
  }
  const auto& hooks =
      caocao::native::native_object_lifecycle_dependencies();
  return hooks.lookup_window_tracker_462650 != nullptr &&
      hooks.destroy_base_object_helper_4628be != nullptr ? 0 : 2;
}
