#include "support/action_commit_sequence_fixture.hpp"

#include <cstddef>
#include <iostream>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  const auto vectors = action_commit_sequence_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_commit_sequence.tsv");
  if (vectors.size() != 12U) return 10;

  const auto early = action_commit_sequence_test_support::run(vectors[0]);
  if (!contains(early, "events=object=") ||
      contains(early, "store-byte0c")) return 11;

  const auto first = action_commit_sequence_test_support::run(vectors[1]);
  if (!contains(first, "align:map:unit=00000004:selection=00000000;") ||
      !contains(first, "form:object:mode=01;") ||
      !contains(first, "refresh-map:object;refresh-action-map:object;") ||
      !contains(first, "store-byte0c:object:value=03;") ||
      !contains(first, "unit-status:unit:01:result=04;") ||
      !contains(first, "unit-status:unit:01:result=04;") ||
      !contains(first, "unit-status:unit:02:result=02;") ||
      !contains(first, "unit-status:unit:72:result=00;")) return 12;

  const auto clear = action_commit_sequence_test_support::run(vectors[3]);
  if (!contains(clear, "restore-action:index=00000007;") ||
      !contains(clear, "align:map:unit=00000004:selection=00000000;") ||
      !contains(clear, "sound:sound:sound=00000010:restart=00000001;") ||
      !contains(clear, "form:object:mode=00;") ||
      !contains(clear, "action-clear:index=00000007:result=01;") ||
      !contains(clear, "store-byte29:") ||
      !contains(clear, "store-byte0c:object:value=03;")) return 13;

  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto output = action_commit_sequence_test_support::run(vectors[index]);
    if (!contains(output, "name=" + vectors[index].name + " events=")) return 14;
  }
  return 0;
}
