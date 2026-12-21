#include "support/composite_constructors_fixture.hpp"

#include <string>

int main() {
  using namespace composite_constructors_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/composite_constructors.tsv");
  if (vectors.size() != 34U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (vector.operation != 0x00472B80U &&
        vector.operation != 0x0043E3A0U &&
        vector.operation != 0x0045F720U &&
        vector.operation != 0x00472DE0U &&
        vector.operation != 0x004726A0U &&
        vector.operation != 0x00472600U &&
        vector.operation != 0x004726D0U &&
        vector.operation != 0x00472750U &&
        vector.operation != 0x004729C0U &&
        row.find(" result=object object=") == std::string::npos) {
      return 11;
    }
    if (vector.operation == 0x00472B80U &&
        row.find(" events=windows=00000024;cleanup=0000000c;") ==
            std::string::npos) {
      return 12;
    }
    if (vector.operation == 0x0043E3A0U &&
        row.find(" events=windows=00000024;cleanup=0000000c;") ==
            std::string::npos) {
      return 21;
    }
    if (vector.operation == 0x0045F720U &&
        row.find(" events=cleanup=0000000c;") == std::string::npos) {
      return 22;
    }
    if (vector.operation == 0x00472DE0U &&
        row.find(" events=small=00000e8c;windows=00000db4;"
                 "windows=0000005c;base=00000000;") ==
            std::string::npos) {
      return 13;
    }
    if (vector.operation == 0x004726A0U &&
        row.find(" events=small=000000b8;small=000000a4;"
                 "small=00000090;") == std::string::npos) {
      return 14;
    }
    if (vector.operation == 0x00472600U &&
        row.find(" events=small=00000758;small=00000744;"
                 "small=00000730;windows=00000008;") ==
            std::string::npos) {
      return 15;
    }
    if (vector.operation == 0x004726D0U &&
        row.find(" events=small=0000027c;small=00000268;"
                 "small=00000254;small=00000240;windows=000000e0;"
                 "windows=0000000c;") == std::string::npos) {
      return 16;
    }
    if (vector.operation == 0x00472750U &&
        row.find(" events=small=00000778;windows=000006a0;"
                 "windows=0000000c;") == std::string::npos) {
      return 17;
    }
    if (vector.operation == 0x00473110U &&
        row.find(" result=object object=") == std::string::npos) {
      return 18;
    }
    if (vector.operation == 0x00473110U && vector.flags == 1U &&
        row.find(" events=cleanup=00000000;free=00000000;") ==
            std::string::npos) {
      return 19;
    }
    if (vector.operation == 0x004729C0U &&
        row.find(" events=small=00002028;base=00000000;") ==
            std::string::npos) {
      return 20;
    }
  }
  return 0;
}
