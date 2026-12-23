#include "support/action_growth_request_fixture.hpp"

#include <iostream>
#include <string>

namespace {

int failures = 0;

void check(bool condition, const std::string& message) {
  if (condition) return;
  std::cerr << "FAILED: " << message << '\n';
  failures += 1;
}

}  // namespace

int main() {
  using namespace action_growth_request_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_growth_request.tsv");
  check(vectors.size() == 17U, "expected seventeen growth request vectors");
  if (vectors.size() != 17U) return 1;

  const auto prepare = run(vectors[1]);
  check(prepare.find("configuration=1;prepare=1:00000001:00000000;"
                     "toggle=00000005;") != std::string::npos,
        "index zero prepares the requested row and refreshes the action");

  const auto fill = run(vectors[4]);
  check(fill.find("fill=1:00000002;toggle=00000007;") !=
        std::string::npos,
        "index one forwards only the low selector byte to the fill path");

  const auto select = run(vectors[7]);
  check(select.find("select=1:00000001:00000033:000000ef;"
                    "toggle=0000000a;") != std::string::npos,
        "selection forwards the full index and low requested byte");

  const auto last_index = run(vectors[6]);
  check(last_index.find("select=1:00000002:00000067:00000002;") !=
        std::string::npos,
        "index 0x67 remains accepted");

  const auto index_68 = run(vectors[8]);
  check(index_68.find(" result=00000000 events= controller=0000000b") !=
        std::string::npos,
        "index 0x68 is rejected before observing the controller");

  const auto index_ff = run(vectors[9]);
  check(index_ff.find("result=00000000") != std::string::npos,
        "index 0xFF is rejected");

  const auto selector = run(vectors[12]);
  check(selector.find("events= controller=0000000f") != std::string::npos,
        "the selector check uses only its low byte");

  const auto configuration = run(vectors[13]);
  check(configuration.find("configuration=1;") != std::string::npos &&
        configuration.find("select=") == std::string::npos,
        "zero configuration stops after the configuration lookup");

  const auto action_ffff = run(vectors[15]);
  check(action_ffff.find("configuration=1;") != std::string::npos &&
        action_ffff.find("select=") == std::string::npos,
        "action index 0xFFFF is rejected after configuration");

  const auto high_action = run(vectors[16]);
  check(high_action.find("toggle=00010000;") != std::string::npos,
        "the complete action index reaches the selection refresh");

  if (failures != 0) return 1;
  std::cout << "action growth request tests passed\n";
  return 0;
}
