#include "support/action_candidate_aggregate_fixture.hpp"

#include <caocao/native/action_range_scoring.hpp>

#include <iostream>

int main() {
  try {
    using namespace caocao::native;
    reset_action_candidate_aggregate_dependencies();
    reset_action_range_selection_state();
    auto& defaults = action_candidate_aggregate_dependencies();
    defaults.store_candidate(0x42U);
    defaults.store_action(0x24U);
    const auto& shared = action_range_selection_state();
    if (shared.aggregate_candidate != 0x42U ||
        shared.aggregate_action != 0x24U) return 1;
    const auto vectors =
        action_candidate_aggregate_test_support::load_vectors(
            CAOCAO_SOURCE_DIR "/tests/vectors/action_candidate_aggregate.tsv");
    for (const auto& vector : vectors) {
      const auto observed = action_candidate_aggregate_test_support::run(vector);
      const auto expected = "name=" + vector.name + " result=" +
          action_candidate_aggregate_test_support::detail::hex8(vector.expected) +
          " candidate=" +
          action_candidate_aggregate_test_support::detail::hex8(vector.expected_candidate) +
          " action=" +
          action_candidate_aggregate_test_support::detail::hex8(vector.expected_action) +
          " events=";
      if (observed.compare(0, expected.size(), expected) != 0 ||
          observed.find("missing") != std::string::npos) {
        std::cerr << vector.name << ": expected " << expected
                  << ", observed " << observed << '\n';
        return 1;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
