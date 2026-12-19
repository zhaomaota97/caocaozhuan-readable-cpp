#include "support/surface_creation_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace surface_creation_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/surface_creation.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto success = find("create-success");
    if (success == vectors.end()) return 10;
    const auto success_row = run(*success);
    if (!has(success_row, "result=50000002") ||
        !has(success_row, "header=0000002800000140000000d8"
                          "00080001") ||
        !has(success_row, "objects=60000001,") ||
        !has(success_row, "retained=80000001,") ||
        !has(success_row, "deltas=fffffec0,") ||
        !has(success_row,
             "events=gdc:00000000/caps:50000001:0000000c/"
             "rdc:00000000:50000001/gdc:00000000/cdc:50000001/"
             "ssbm:50000002:00000003/rdc:00000000:50000001/"
             "dib:50000002:00000000:00000000:00000000/"
             "sel:50000002:60000001/"))
      return 11;

    const auto zero = find("create-zero-height");
    if (zero == vectors.end()) return 12;
    const auto zero_row = run(*zero);
    if (!has(zero_row, "header=000000280000000100000010") ||
        !has(zero_row,
             "deltas=22227222,22227323,22227424,ffffffff,"))
      return 13;

    const auto minus16 = find("create-minus-16");
    if (minus16 == vectors.end()) return 14;
    const auto minus16_row = run(*minus16);
    if (!has(minus16_row, "header=000000280000000200000000") ||
        !has(minus16_row, "orientations=33337333,00000001,") ||
        !has(minus16_row, "deltas=33338333,fffffffe,"))
      return 15;

    const auto minus17 = find("create-minus-17");
    if (minus17 == vectors.end()) return 16;
    const auto minus17_row = run(*minus17);
    if (!has(minus17_row, "header=0000002800000003ffffffff") ||
        !has(minus17_row,
             "deltas=44449444,44449545,fffffffd,"))
      return 17;

    const auto negative_width = find("create-negative-width");
    if (negative_width == vectors.end()) return 18;
    const auto negative_width_row = run(*negative_width);
    if (!has(negative_width_row, "header=00000028fffffffe00000015") ||
        !has(negative_width_row,
             "deltas=5555a555,5555a656,5555a757,5555a858,"
             "00000002,"))
      return 19;

    const auto compatible_failure = find("compatible-failure");
    if (compatible_failure == vectors.end()) return 20;
    const auto compatible_failure_row = run(*compatible_failure);
    if (!has(compatible_failure_row, "result=00000000 header=") ||
        !has(compatible_failure_row, "objects=66668666,") ||
        !has(compatible_failure_row,
             "events=gdc:00000000/caps:50000001:0000000c/"
             "rdc:00000000:50000001/gdc:00000000/cdc:50000001/"
             "rdc:00000000:50000001/"))
      return 21;

    const auto dib_failure = find("dib-failure");
    if (dib_failure == vectors.end()) return 22;
    const auto dib_failure_row = run(*dib_failure);
    if (!has(dib_failure_row, "result=00000000") ||
        !has(dib_failure_row, "objects=77779777,") ||
        !has(dib_failure_row, "events=gdc:00000000/caps:50000001:"
                              "0000000c/rdc:00000000:50000001/"
                              "gdc:00000000/cdc:50000001/"
                              "ssbm:50000002:00000003/"
                              "rdc:00000000:50000001/"
                              "dib:50000002:00000000:00000000:00000000/"
                              "ddc:50000002/"))
      return 23;

    const auto select_null = find("select-null");
    if (select_null == vectors.end()) return 24;
    const auto select_null_row = run(*select_null);
    if (!has(select_null_row, "result=50000002") ||
        !has(select_null_row, "60000008") ||
        !has(select_null_row, "sel:50000002:60000008/"))
      return 25;
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
