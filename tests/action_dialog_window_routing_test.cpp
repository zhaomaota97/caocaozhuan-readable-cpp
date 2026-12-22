#include <action_dialog_window_routing_fixture.hpp>

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace action_dialog_window_routing_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_window_routing.tsv");
  if (vectors.size() != 10U) return 1;

  const auto initialize = run(vectors[0]);
  if (!contains(initialize.events, "initialize;primary:0000000c:00000110") ||
      !contains(initialize.events, "secondary:000006a0:00000110") ||
      !contains(initialize.events, ":000005b1:") ||
      !contains(initialize.events, ":000003eb:") ||
      !contains(initialize.events, "store:0000000c:000006a0") ||
      !contains(initialize.events, "toggle:00000000") ||
      initialize.result != 0U) return 2;

  const auto primary = run(vectors[1]);
  if (!contains(primary.events, "primary:0000000c") ||
      contains(primary.events, "secondary:") || primary.result != 1U) return 3;

  const auto secondary = run(vectors[2]);
  if (!contains(secondary.events, "primary:0000000c") ||
      !contains(secondary.events, "secondary:000006a0") ||
      secondary.result != 1U) return 4;

  const auto device = run(vectors[4]);
  if (!contains(device.events, "send:52000010:0000130b:00000000:00000000") ||
      !contains(device.events, "toggle:00000001")) return 5;
  if (!contains(run(vectors[5]).events, "toggle:000000ff")) return 6;
  if (contains(run(vectors[6]).events, "send:")) return 7;

  const auto close = run(vectors[7]);
  if (!contains(close.events, "end:00000020:00000000") ||
      close.result != 0U) return 8;
  if (contains(run(vectors[8]).events, "end:")) return 9;
  const auto short_circuit = run(vectors[9]);
  if (!contains(short_circuit.events, "primary:") ||
      contains(short_circuit.events, "secondary:") ||
      contains(short_circuit.events, "end:") || short_circuit.result != 1U) {
    return 10;
  }
  return 0;
}
