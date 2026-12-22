#include <action_dialog_selection_commit_fixture.hpp>

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::size_t position(const std::string& text, const std::string& part) {
  return text.find(part);
}

}  // namespace

int main() {
  using namespace action_dialog_selection_commit_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_selection_commit.tsv");
  if (vectors.size() != 10U) return 1;

  const auto negative = run(vectors[0]);
  if (!negative.events.empty()) return 2;

  const auto invalid = run(vectors[1]);
  if (!contains(invalid.events, "validate:44000020:01") ||
      contains(invalid.events, "fill:")) return 3;

  const auto commit_first = run(vectors[2]);
  if (position(commit_first.events, "commit:") >
      position(commit_first.events, "delete:")) return 4;
  if (!contains(commit_first.events,
                "fill:004b0770:22") ||
      !contains(commit_first.events, "delete:000022ff")) return 5;
  if (record_hex(commit_first.record.data()) != "ff22000055667788") return 6;

  const auto delete_first = run(vectors[3]);
  if (position(delete_first.events, "delete:") >
      position(delete_first.events, "commit:")) return 7;
  if (position(delete_first.events, "virtual10") >
      position(delete_first.events, "virtual30:89abcdef")) return 8;

  const auto equal = run(vectors[4]);
  if (position(equal.events, "delete:") >
      position(equal.events, "commit:")) return 9;

  const auto signed_primary = run(vectors[5]);
  if (position(signed_primary.events, "commit:") >
      position(signed_primary.events, "delete:")) return 10;

  const auto signed_secondary = run(vectors[6]);
  if (position(signed_secondary.events, "delete:") >
      position(signed_secondary.events, "commit:")) return 11;

  const auto ff_action = run(vectors[7]);
  if (!contains(ff_action.events, "validate:44000020:ff") ||
      !contains(ff_action.events, "commit:ff000000aabbccdd")) return 12;

  const auto nonzero_validation = run(vectors[8]);
  if (!contains(nonzero_validation.events, "commit:")) return 13;

  const auto zero_equal = run(vectors[9]);
  if (position(zero_equal.events, "delete:") >
      position(zero_equal.events, "commit:")) return 14;
  return 0;
}
