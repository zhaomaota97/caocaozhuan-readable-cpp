#include "support/display_capability_state_fixture.hpp"

#include <iostream>

int main() {
  using namespace display_capability_state_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/display_capability_state.tsv");
  if (vectors.size() != 10U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 10;
  }

  const auto baseline = run(vectors[0]);
  if (baseline.find("return=00000000;") == std::string::npos ||
      baseline.find("caps=00000a16;selected=00000001;") ==
          std::string::npos) return 11;
  if (baseline.find("rebuild=00000000;initialize-format;") ==
          std::string::npos ||
      baseline.find("format=0000001a:00000001;source=00000001;") ==
          std::string::npos) return 12;

  const auto exact = run(vectors[2]);
  if (exact.find("return=00000001;") == std::string::npos ||
      exact.find("caps=00000e16;selected=00000002;") ==
          std::string::npos) return 13;

  const auto mixed = run(vectors[3]);
  if (mixed.find("install=00480580:12345678;") == std::string::npos ||
      mixed.find("finalize=00480593:00000001;") == std::string::npos ||
      mixed.find("caps=00003816;") == std::string::npos) return 14;

  const auto late = run(vectors[5]);
  if (late.find("selected=00000007;") == std::string::npos ||
      late.find("results=0005") == std::string::npos) return 15;

  const auto truncation = run(vectors[7]);
  if (truncation.find("results=0000ff") == std::string::npos ||
      truncation.find("selected=00000007;") == std::string::npos) return 16;

  const auto callback = run(vectors[8]);
  if (callback.find("callback_result=deadbeef;") == std::string::npos ||
      callback.find("caps=00002416;") == std::string::npos) return 17;
  return 0;
}
