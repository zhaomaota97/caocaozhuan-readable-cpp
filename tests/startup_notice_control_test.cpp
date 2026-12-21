#include "support/startup_notice_control_fixture.hpp"

int main() {
  using namespace startup_notice_control_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_notice_control.tsv");
  if (vectors.size() != 18U) return 10;

  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.empty()) return 11;
    if (output.find("name=" + vector.name) == std::string::npos) return 12;
    if (vector.operation == 0x0040BB48U &&
        output.find("notice=0047650f") == std::string::npos) return 13;
    if (vector.operation == 0x0040BB78U &&
        output.find("notice=00476612") == std::string::npos) return 14;
    if (vector.operation == 0x0040BBA8U &&
        output.find("transition=" + hex32(vector.transition_after)) ==
            std::string::npos) return 15;
    if (vector.operation == 0x0044C601U) {
      const auto has_iteration =
          static_cast<std::int32_t>(vector.count) > 0 &&
          !vector.poll_sequence.empty();
      if (has_iteration &&
          (output.find("event=004180c1") == std::string::npos ||
           output.find(":argument=00000000") == std::string::npos ||
           output.find("pump=0047eac4") == std::string::npos)) return 16;
      if (!has_iteration &&
          output.find("event=004180c1") != std::string::npos) return 17;
    }
  }
  return 0;
}
