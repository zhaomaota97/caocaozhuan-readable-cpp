#include "support/action_ready_check_fixture.hpp"

#include <iostream>

int main() {
  using namespace action_ready_check_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_ready_check.tsv");
  if (vectors.size() != 6U) {
    std::cerr << "unexpected vector count\n";
    return 1;
  }

  const auto& ready = run(vectors[0]);
  if (ready != "name=ready result=00000001 first=00000037 flag604=00000000 "
                "events=ratio:00000065;random:00000065;") {
    std::cerr << ready << '\n';
    return 1;
  }
  const auto& random_fails = run(vectors[1]);
  if (random_fails.find("result=00000000") == std::string::npos) {
    std::cerr << random_fails << '\n';
    return 1;
  }
  const auto& global = run(vectors[2]);
  if (global.find("result=00000000") == std::string::npos ||
      global.find("ratio:") != std::string::npos) {
    std::cerr << global << '\n';
    return 1;
  }
  const auto& byte_set = run(vectors[3]);
  if (byte_set.find("result=00000000") == std::string::npos ||
      byte_set.find("ratio:") != std::string::npos) {
    std::cerr << byte_set << '\n';
    return 1;
  }
  const auto& low = run(vectors[5]);
  if (low.find("random:00000078;") == std::string::npos) {
    std::cerr << low << '\n';
    return 1;
  }
  return 0;
}
