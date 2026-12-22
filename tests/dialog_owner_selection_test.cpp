#include <dialog_owner_selection_fixture.hpp>

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::size_t count(const std::string& text, const std::string& part) {
  std::size_t total = 0;
  std::size_t start = 0;
  while ((start = text.find(part, start)) != std::string::npos) {
    ++total;
    start += part.size();
  }
  return total;
}

}  // namespace

int main() {
  using namespace dialog_owner_selection_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_owner_selection.tsv");
  if (vectors.size() != 13U) return 1;

  for (std::size_t index = 0; index < 5U; ++index) {
    const auto output = run(vectors[index]);
    if (output.result != 1 || output.cursor != kReceiverLabel ||
        output.linked_child != 0xDEADBEEFU ||
        contains(output.events, "attach:") || contains(output.events, "allocate:")) {
      return 10 + static_cast<int>(index);
    }
  }
  for (std::size_t index = 5; index < 7U; ++index) {
    const auto output = run(vectors[index]);
    if (output.result != 1 || output.cursor != vectors[index].alloc_sequence[0] ||
        output.linked_child != vectors[index].alloc_sequence[0] ||
        output.child_window != vectors[index].cursor_window ||
        count(output.events, "attach:") != 1U ||
        count(output.events, "allocate:size=00000018;") != 1U ||
        count(output.events, "construct:") != 1U) {
      return 20 + static_cast<int>(index);
    }
  }

  const auto null_selection = run(vectors[7]);
  if (null_selection.selection != 0xDEADBEEFU || !null_selection.events.empty()) {
    return 30;
  }

  const auto owner = run(vectors[8]);
  if (owner.selection != vectors[8].selection ||
      count(owner.events, "nodewindow:") != 3U ||
      !contains(owner.events, "attach:object=51000000:window=54000016;")) {
    return 31;
  }

  const auto direct = run(vectors[9]);
  if (direct.selection != vectors[9].selection ||
      !contains(direct.events, "attach:object=51000000:window=54000020;") ||
      contains(direct.events, "enum:")) return 32;

  const auto no_qualify = run(vectors[10]);
  if (no_qualify.selection != vectors[10].selection ||
        count(no_qualify.events, "parent:") != 5U ||
      !contains(no_qualify.events, "attach:object=51000000:window=55000034;") ||
      contains(no_qualify.events, "allocate:")) return 33;

  const auto two = run(vectors[11]);
  if (two.selection != vectors[11].selection ||
      count(two.events, "allocate:size=00000018;") != 2U ||
      count(two.events, "attach:") != 3U ||
      !contains(two.events, "attach:object=51000000:window=54000041;") ||
      !contains(two.events, "attach:object=53000010:window=54000042;") ||
      !contains(two.events, "attach:object=53000020:window=55000044;")) return 34;

  const auto skips = run(vectors[12]);
  if (skips.selection != vectors[12].selection ||
      count(skips.events, "find:") < 3U ||
      !contains(skips.events, "attach:object=51000000:window=55000055;") ||
      contains(skips.events, "allocate:")) return 35;

  return 0;
}
