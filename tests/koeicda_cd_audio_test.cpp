#include "support/koeicda_cd_audio_fixture.hpp"

#include <caocao/native/audio_output.hpp>

#include <iostream>

int main() {
  using namespace koeicda_cd_audio_test_support;
  caocao::native::set_audio_output_muted(false);
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/koeicda_cd_audio.tsv");
  if (vectors.empty()) return 2;
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << "\nactual:   " << actual
                << "\nexpected: " << vector.expected << '\n';
      return 1;
    }
  }

  Vector muted_missing;
  muted_missing.name = "muted-missing-helper";
  muted_missing.operations = "find;play:00000009;resume";
  caocao::native::set_audio_output_muted(true);
  const auto muted_missing_result = run(muted_missing);
  if (muted_missing_result.find("returns=00000000,00000001,00000001") ==
          std::string::npos ||
      muted_missing_result.find("create-process:") != std::string::npos ||
      muted_missing_result.find("post:") != std::string::npos) {
    std::cerr << "Muted missing-helper behavior failed:\n"
              << muted_missing_result << '\n';
    return 2;
  }

  Vector muted_existing;
  muted_existing.name = "muted-existing-helper";
  muted_existing.helper_window = 0x44440077U;
  muted_existing.operations = "play:00000009;resume;pause;stop";
  const auto muted_existing_result = run(muted_existing);
  if (muted_existing_result.find(
          "post:window=44440077:message=00001980:word=00000000") ==
          std::string::npos ||
      muted_existing_result.find("message=00001979:") != std::string::npos ||
      muted_existing_result.find("message=00001983:") != std::string::npos) {
    std::cerr << "Muted existing-helper behavior failed:\n"
              << muted_existing_result << '\n';
    return 3;
  }

  caocao::native::set_audio_output_muted(false);
  std::cout << "Koeicda CD audio tests passed\n";
  return 0;
}
