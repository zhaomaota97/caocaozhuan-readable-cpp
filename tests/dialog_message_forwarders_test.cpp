#include "support/dialog_message_forwarders_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using dialog_message_forwarders_test_support::hex32;

std::string expected_output(
    const dialog_message_forwarders_test_support::Vector& vector) {
  const auto receiver = hex32(vector.receiver);
  const auto window = hex32(vector.window);
  const auto control = hex32(vector.control);
  std::string events;
  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x0046EA8EU:
    case 0x0046EB6BU:
      events = "get-dlg-item:dialog=" + window +
          ":id=00000521;dispatch:object=" +
          hex32(vector.receiver + 0x24U) + ":window=" + window +
          ":message=00000110:wparam=" + control +
          ":lparam=00000521;";
      break;
    case 0x0046F2E7U:
      if (vector.message == 0x111U) {
        events = "end-dialog:dialog=" + window + ":result=" +
            hex32(vector.wparam & 0xFFFFU) + ";";
      }
      events += "dispatch:object=" + receiver +
          ":message=" + hex32(vector.message) +
          ":wparam=" + hex32(vector.wparam) +
          ":lparam=" + hex32(vector.lparam) + ";";
      result = vector.virtual_return;
      break;
    default:
      return {};
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

}  // namespace

int main() {
  using namespace dialog_message_forwarders_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_message_forwarders.tsv");
  if (vectors.size() != 10U) return 10;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto expected = expected_output(vectors[index]);
    const auto actual = run(vectors[index]);
    if (actual == expected) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n';
    std::cerr << "expected: " << expected << '\n';
    std::cerr << "actual:   " << actual << '\n';
    return 12;
  }
  return 0;
}
