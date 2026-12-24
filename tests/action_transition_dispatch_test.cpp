#include <action_transition_dispatch_fixture.hpp>

#include <iostream>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

} // namespace

int main() {
  const auto vectors =
      action_transition_dispatch_test_support::load_vectors(
          CAOCAO_SOURCE_DIR "/tests/vectors/action_transition_dispatch.tsv");
  if (vectors.size() != 55U) return 10;

  const auto cancelled =
      action_transition_dispatch_test_support::run(vectors[0]);
  if (!contains(cancelled, "validate:00:05:00:00000000;") ||
      contains(cancelled, "class:") || contains(cancelled, "branch:") ||
      contains(cancelled, "terminate:") || contains(cancelled, "apply:") ||
      !contains(cancelled, "result=00000000") ||
      !contains(cancelled, "scene=99999999") ||
      !contains(cancelled, "completion=00000000")) return 11;

  const auto low_class =
      action_transition_dispatch_test_support::run(vectors[1]);
  if (!contains(low_class, "branch:candidates:40;apply:") ||
      contains(low_class, "scene:") || contains(low_class, "terminate:")) {
    return 12;
  }

  const auto high_zero =
      action_transition_dispatch_test_support::run(vectors[2]);
  if (!contains(high_zero, "scene:00000064:00000000;") ||
      !contains(high_zero, "branch:candidates:40;apply:") ||
      contains(high_zero, "terminate:")) return 13;

  const auto high_nonzero =
      action_transition_dispatch_test_support::run(vectors[3]);
  if (!contains(high_nonzero,
                "branch:candidates:40;terminate:00492788;apply:") ||
      !contains(high_nonzero, "scene=00000001")) return 14;

  const auto class_ff =
      action_transition_dispatch_test_support::run(vectors[4]);
  if (contains(class_ff, "scene:") || contains(class_ff, "terminate:") ||
      !contains(class_ff, "branch:candidates:40;")) return 15;

  for (const auto& vector : vectors) {
    const auto output = action_transition_dispatch_test_support::run(vector);
    if (!contains(output, "name=" + vector.name + " result=")) return 16;
    const auto expected_selected_class =
        action_transition_dispatch_test_support::hex8(
            vector.expected_class);
    if (!contains(output, "selected-class=" + expected_selected_class)) {
      std::cerr << vector.name << " expected selected-class="
                << expected_selected_class << "\n" << output << '\n';
      return 17;
    }
    if (vector.expected_branch.empty()) {
      if (contains(output, "branch:")) {
        std::cerr << vector.name << " unexpectedly dispatched a branch\n"
                  << output << '\n';
        return 18;
      }
      continue;
    }
    auto expected = "branch:" + vector.expected_branch + ':' +
                    action_transition_dispatch_test_support::hex8(
                        vector.expected_class);
    if (vector.expected_parameter >= 0) {
      expected += ':' + action_transition_dispatch_test_support::hex32(
                            static_cast<std::uint32_t>(
                                vector.expected_parameter));
    }
    if (!contains(output, expected + ';')) {
      std::cerr << vector.name << " expected " << expected << "\n"
                << output << '\n';
      return 19;
    }
  }
  return 0;
}
