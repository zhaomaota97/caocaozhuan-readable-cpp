#include <text_dialog_confirmation_fixture.hpp>

#include <string>

namespace {

std::size_t count(const std::string& text, const std::string& part) {
  std::size_t total = 0;
  std::size_t offset = 0;
  while ((offset = text.find(part, offset)) != std::string::npos) {
    ++total;
    offset += part.size();
  }
  return total;
}

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace text_dialog_confirmation_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/text_dialog_confirmation.tsv");
  if (vectors.size() != 8U) return 1;

  const auto rejected = run(vectors[0]);
  if (rejected != "gate:object=53000000:value=00000007;") return 10;

  const auto zero_declined = run(vectors[1]);
  if (!contains(zero_declined, "sound:object=53000000;") ||
      !contains(zero_declined, "confirm-zero:") ||
      contains(zero_declined, "confirm-nonzero:") ||
      contains(zero_declined, "end:")) return 11;

  const auto zero_accepted = run(vectors[2]);
  if (!contains(zero_accepted, "confirm-zero:") ||
      count(zero_accepted, "end:") != 1U ||
      !contains(zero_accepted, "end:window=61000009:result=00000009;")) {
    return 12;
  }

  const auto nonzero_declined = run(vectors[3]);
  if (!contains(nonzero_declined, "confirm-nonzero:") ||
      contains(nonzero_declined, "confirm-zero:") ||
      contains(nonzero_declined, "end:")) return 13;

  const auto nonzero_accepted = run(vectors[4]);
  if (!contains(nonzero_accepted, "confirm-nonzero:") ||
      count(nonzero_accepted, "end:") != 1U) return 14;

  const auto wrapped = run(vectors[6]);
  if (!contains(wrapped, "gate:object=53000000:value=ffffffff;") ||
      !contains(wrapped, "end:window=ffffffff:result=ffffffff;")) return 15;
  return 0;
}
