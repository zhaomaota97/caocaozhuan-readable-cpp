#include "support/program_exit_fixture.hpp"

#include <algorithm>

int main() {
  using namespace program_exit_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/program_exit.tsv");
  const auto find = [&](const char* name) {
    return std::find_if(vectors.begin(), vectors.end(), [name](const auto& row) {
      return row.name == name;
    });
  };
  const auto skipped = find("state-nonzero");
  if (skipped == vectors.end() ||
      run(*skipped) !=
          "name=state-nonzero result=00000000 events=") {
    return 10;
  }
  const auto rejected = find("confirmation-rejected");
  if (rejected == vectors.end() ||
      run(*rejected) !=
          "name=confirmation-rejected result=00000000 "
          "events=confirm=0048e878:0048e860:00000001;") {
    return 11;
  }
  const auto accepted = find("confirmation-accepted");
  if (accepted == vectors.end() ||
      run(*accepted) !=
          "name=confirmation-accepted result=00000000 "
          "events=confirm=0048e878:0048e860:00000001;hide;destroy;") {
    return 12;
  }
  const auto full_register = find("confirmation-full-register");
  if (full_register == vectors.end() ||
      run(*full_register) !=
          "name=confirmation-full-register result=00000000 "
          "events=confirm=0048e878:0048e860:00000001;hide;destroy;") {
    return 13;
  }
  return 0;
}
