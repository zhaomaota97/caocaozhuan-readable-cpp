#include "support/dialog_purchase_message_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

constexpr const char* kBuyFormat =
    "2564b8f62573d0e8d2aa2564a1a30ad2aac2f2bdf8c2f0a3bf";
constexpr const char* kSellFormat =
    "2564b8f62573bfc9c2f42564a1a30ad2aac2f4b5f4c2f0a3bf";

}  // namespace

int main() {
  using namespace dialog_purchase_message_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_purchase_message.tsv");
  if (vectors.size() != 6U) return 10;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto& vector = vectors[index];
    std::string events;
    const std::uint32_t source = vector.mode == 0U
        ? vector.condition_value : vector.scaled_value;
    if (vector.mode == 0U) {
      events += "condition:entry=" + hex32(vector.index) +
          ":modifier=00000000;";
    } else {
      events += "scaled:entry=" + hex32(vector.index) + ";";
    }
    const auto quantity = vector.quantity & 0xffU;
    const auto amount = quantity * source;
    events += "identity:entry=" + hex32(vector.index) + ";format:object=" +
        hex32(vector.receiver) + ":format=" +
        (vector.mode == 0U ? kSellFormat : kBuyFormat) + ":quantity=" +
        hex32(quantity) + ":entry=" + hex32(vector.index) + ":amount=" +
        hex32(amount) + ";";
    const auto expected = "name=" + vector.name + " events=" + events;
    const auto actual = run(vector);
    if (actual == expected) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n';
    std::cerr << "expected: " << expected << '\n';
    std::cerr << "actual:   " << actual << '\n';
    return 12;
  }
  return 0;
}
