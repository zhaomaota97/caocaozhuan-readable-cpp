#include <action_target_selection_fixture.hpp>

#include <iostream>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  const auto vectors = action_target_selection_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_target_selection.tsv");
  if (vectors.size() != 21U) return 1;

  const auto mode_zero = action_target_selection_test_support::run(vectors[0]);
  if (!contains(mode_zero, "result=00000000") ||
      !contains(mode_zero, "sound:01:01;") ||
      contains(mode_zero, "message:")) return 2;
  const auto mode_zero_nonempty =
      action_target_selection_test_support::run(vectors[1]);
  if (!contains(mode_zero_nonempty, "sound:02:01;") ||
      !contains(mode_zero_nonempty, "message:02:0048DFD8;")) return 3;
  const auto mode_one = action_target_selection_test_support::run(vectors[3]);
  if (!contains(mode_one, "sound:02:01;") ||
      !contains(mode_one, "message:02:0048DFE8;")) return 3;
  const auto mode_five = action_target_selection_test_support::run(vectors[5]);
  if (!contains(mode_five, "message:02:0048DFF8;")) return 4;
  const auto mode_six = action_target_selection_test_support::run(vectors[7]);
  if (!contains(mode_six, "message:02:0048E00C;")) return 5;
  const auto cancel = action_target_selection_test_support::run(vectors[9]);
  if (!contains(cancel, "selected:ff00;") || !contains(cancel, "sound:01:01;") ||
      !contains(cancel, "result=00000000")) return 6;
  const auto adjacent = action_target_selection_test_support::run(vectors[10]);
  if (!contains(adjacent, "result=00000001") ||
      !contains(adjacent, "source=0504") ||
      !contains(adjacent, "bits=04")) return 7;
  const auto same_side = action_target_selection_test_support::run(vectors[13]);
  if (!contains(same_side, "sound:00:01;") || contains(same_side, "dispatch:")) return 8;
  const auto dispatch = action_target_selection_test_support::run(vectors[14]);
  if (!contains(dispatch, "dispatch:0504:00000000:00000000;") ||
      !contains(dispatch, "sound:00:01;")) return 9;
  const auto invalid = action_target_selection_test_support::run(vectors[16]);
  if (!contains(invalid, "message:02:0048DFC8;")) return 10;
  const auto invalid_cell =
      action_target_selection_test_support::run(vectors[17]);
  if (!contains(invalid_cell, "message:02:0048DFC8;")) return 15;
  const auto blocked = action_target_selection_test_support::run(vectors[18]);
  if (!contains(blocked, "message:02:0048DFA8;")) return 11;
  const auto multi = action_target_selection_test_support::run(vectors[11]);
  if (!contains(multi, "source=0503") || !contains(multi, "advance:source:00;")) return 12;
  const auto invalid_neighbor =
      action_target_selection_test_support::run(vectors[20]);
  if (!contains(invalid_neighbor, "source=0100") ||
      !contains(invalid_neighbor, "neighbor:ff00:04;") ||
      !contains(invalid_neighbor, "neighbor:0100:01;")) return 14;

  for (const auto& vector : vectors) {
    const auto output = action_target_selection_test_support::run(vector);
    if (!contains(output, "name=" + vector.name + " result=")) {
      std::cerr << vector.name << " malformed output\n" << output << '\n';
      return 13;
    }
  }
  return 0;
}
