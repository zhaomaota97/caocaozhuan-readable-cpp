#include "support/action_panel_run_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace action_panel_run_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_panel_run.tsv");
  if (vectors.size() != 4U) {
    std::cerr << "unexpected vector count\n";
    return 1;
  }

  const auto& two = run(vectors[0]);
  if (two != "name=two-cycles byte608=00000002 events=init:00000003:00000005;"
                 "update:00000000;render:00000000;secondary:00000000;"
                 "ready:00000000:00000001;update:00000001;render:00000001;"
                 "secondary:00000001;ready:00000001:00000001;"
                 "finish:00000002;tail:00000002;") {
    std::cerr << two << '\n';
    return 1;
  }
  const auto& first_fails = run(vectors[1]);
  if (first_fails.find("byte608=00000000") == std::string::npos ||
      first_fails.find("update:00000001") != std::string::npos) {
    std::cerr << first_fails << '\n';
    return 1;
  }
  const auto& second_fails = run(vectors[2]);
  if (second_fails.find("byte608=00000001") == std::string::npos ||
      second_fails.find("ready:00000001:00000000") == std::string::npos) {
    std::cerr << second_fails << '\n';
    return 1;
  }
  const auto& high_ready = run(vectors[3]);
  if (high_ready.find("ready:00000000:12345678") == std::string::npos ||
      high_ready.find("tail:00000002") == std::string::npos) {
    std::cerr << high_ready << '\n';
    return 1;
  }
  caocao::native::reset_action_panel_run_dependencies();
  if (caocao::native::action_panel_run_dependencies().update_action_panel_run_dependencies ==
      nullptr) {
    std::cerr << "default 0x00405E03 dependency is missing\n";
    return 1;
  }
  return 0;
}
