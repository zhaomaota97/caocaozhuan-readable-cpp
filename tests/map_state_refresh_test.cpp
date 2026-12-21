#include "support/map_state_refresh_fixture.hpp"

#include <algorithm>
#include <exception>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace map_state_refresh_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/map_state_refresh.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto positive = find("region-positive");
    if (positive == vectors.end() || !has(run(*positive),
        "trace=region:00000000:00000000:00000061:00000005/")) return 10;

    const auto negative = find("region-negative");
    if (negative == vectors.end() || !has(run(*negative),
        "trace=region:00000000:00000000:fffffffb:00000003/")) return 11;

    const auto subregion = find("subregion-byte");
    if (subregion == vectors.end() || !has(run(*subregion),
        "trace=region:000000fe:000000ff:00000001:00000002/")) return 12;

    const auto skip = find("state-skip");
    if (skip == vectors.end() || !has(run(*skip), "trace= fields=00000000")) {
      return 13;
    }

    const auto refresh = find("state-refresh");
    if (refresh == vectors.end() || !has(run(*refresh),
        "trace=frame+/region:00000001:00000002:00000003:00000004/frame-/ fields=00000000")) {
      return 14;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
