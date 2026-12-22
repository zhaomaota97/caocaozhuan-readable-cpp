#include <quantity_dialog_input_fixture.hpp>

#include <cstdint>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::uint8_t byte_at(
    const quantity_dialog_input_test_support::UpdateOutput& output,
    std::size_t offset) {
  return output.buffer[offset];
}

}  // namespace

int main() {
  using namespace quantity_dialog_input_test_support;
  const auto update_vectors = load_update_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/quantity_dialog_value_update.tsv");
  const auto route_vectors = load_route_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/quantity_dialog_window_route.tsv");
  if (update_vectors.size() != 8U || route_vectors.size() != 8U) return 1;

  for (std::size_t index = 0; index < update_vectors.size(); ++index) {
    const auto& vector = update_vectors[index];
    const auto output = run_update(vector);
    const auto remainder = vector.value % vector.multiplier;
    const bool accepted = vector.translated != 0 &&
        static_cast<std::int32_t>(remainder) > 0;
    if (!accepted) {
      if (byte_at(output, 0x40U) != 0U) return 10 + static_cast<int>(index);
      if (!contains(output.events, "text=004b6928;") ||
          !contains(output.events, "enable:window=" + fixed(vector.item_window) +
                       ":enabled=00000000;")) return 20 + static_cast<int>(index);
      if (vector.mode == 0U) {
        if (!contains(output.events, "condition:entry=") ||
            !contains(output.events, ":modifier=00000000;") ||
            !contains(output.events, "format=00486dc0:")) return 30 + static_cast<int>(index);
      } else {
        if (!contains(output.events, "scaled:entry=") ||
            !contains(output.events, "format=00486da8:")) return 40 + static_cast<int>(index);
      }
    } else {
      auto quantity = remainder;
      while (vector.factor < static_cast<std::int32_t>(quantity)) {
        quantity -= vector.multiplier / 10U;
      }
      if (byte_at(output, 0x40U) != static_cast<std::uint8_t>(quantity)) {
        return 50 + static_cast<int>(index);
      }
      if (!contains(output.events, ":value=" + fixed(quantity) +
                       ":signed=00000000;") ||
          !contains(output.events, ":message=000000b1:wparam=" +
                       fixed(vector.digits) + ":lparam=" + fixed(vector.digits) + ";") ||
          !contains(output.events, "purchase;") ||
          !contains(output.events, ":enabled=00000001;")) {
        return 60 + static_cast<int>(index);
      }
    }
  }

  if (!contains(run_update(update_vectors[0]).events,
                "senditem:window=50000010:control=0000059d:message=000000b1:"
                "wparam=00000001:lparam=00000001;")) return 70;
  if (!contains(run_update(update_vectors[2]).events,
                "condition:entry=004a11a4:modifier=00000000;")) return 71;

  for (std::size_t index = 0; index < route_vectors.size(); ++index) {
    const auto& vector = route_vectors[index];
    const auto output = run_route(vector);
    if (output.result != vector.dispatch_result) return 80 + static_cast<int>(index);
    if (!contains(output.events,
                  "dispatch:object=51000000:message=" + fixed(vector.message) +
                  ":wparam=" + fixed(vector.wparam))) return 90 + static_cast<int>(index);
    const bool notify = vector.message == 0x4EU && vector.notification_code == 0x100U;
    const bool command = vector.message == 0x111U &&
        (vector.wparam & 0xFFFFU) == 0x59DU && (vector.wparam >> 16U) == 0x300U;
    const bool scroll = vector.message == 0x115U;
    if (notify != contains(output.events, "hide:window=610000")) {
      return 100 + static_cast<int>(index);
    }
    if ((command || scroll) != contains(output.events, "getint:")) {
      return 110 + static_cast<int>(index);
    }
    if ((command || scroll) != contains(output.events, "update:object=51000000:")) {
      return 130 + static_cast<int>(index);
    }
  }
  if (!contains(run_route(route_vectors[2]).events,
                "update:object=51000000:value=00000025:translated=00000001;")) {
    return 140;
  }
  return 0;
}
