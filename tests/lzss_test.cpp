#include "support/lzss_fixture.hpp"

#include <algorithm>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace lzss_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/lzss.tsv");
    const auto run_named = [&](const char* name) {
      const auto found = std::find_if(
          vectors.begin(), vectors.end(), [name](const auto& vector) {
            return vector.name == name;
          });
      return found == vectors.end() ? std::string{} : run(*found);
    };

    const auto fill = run_named("fill-partial-and-eof");
    if (!has(fill, "results=00000041,00000042,00000043,ffffffff") ||
        !has(fill, "remaining=00000000") ||
        !has(fill, "cursor=00000001")) {
      return 10;
    }
    const auto bits = run_named("bits-msb-cross-byte");
    if (!has(bits, "results=00000001,00000000,00000004,000000a7,00000000,ffffffff") ||
        !has(bits, "bit_count=00000000")) {
      return 11;
    }
    const auto codes = run_named("variable-codes");
    if (!has(codes, "results=00000041,00000000,000000ff")) return 12;
    const auto literals = run_named("decode-literals");
    if (!has(literals, "output=4100ff")) return 13;
    const auto reference = run_named("decode-overlap");
    if (!has(reference, "output=41414141414141")) return 14;
    const auto primary = run_named("open-primary");
    if (!has(primary, "result=00000001") ||
        !has(primary, "open:4:primary.dat:00000001/") ||
        !has(primary, "seek:00000010:0/read:256:00000100/")) {
      return 15;
    }
    const auto secondary = run_named("open-secondary");
    if (!has(secondary, "open:0:secondary.dat:00000001/")) return 16;
    const auto failed = run_named("open-failure");
    if (!has(failed, "result=00000000") ||
        !has(failed, "diag:0:File%sOpenErr:missing.dat/")) {
      return 17;
    }
    const auto direct = run_named("decompress-direct");
    if (!has(direct, "result=00000007 output=01020304050607")) return 18;
    const auto compressed = run_named("decompress-lzss");
    if (!has(compressed, "result=00000007 output=41414141414141")) {
      return 19;
    }
    const auto null_output = run_named("decompress-null");
    if (!has(null_output, "result=00000007 output=cccccccccccccc") ||
        has(null_output, "seek:00000080:0/")) {
      return 20;
    }
  } catch (...) {
    return 40;
  }
  return 0;
}
