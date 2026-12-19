#include "support/palette_rebuild_fixture.hpp"

#include <algorithm>
#include <string>

namespace {

bool contains(const std::string& value, const std::string& needle) noexcept {
  return value.find(needle) != std::string::npos;
}

std::size_t event_count(const std::string& prefix) noexcept {
  std::size_t count = 0;
  for (const auto& event : palette_rebuild_test_support::events) {
    if (event.starts_with(prefix)) ++count;
  }
  return count;
}

}  // namespace

int main() {
  using namespace palette_rebuild_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/palette_rebuild.tsv");
    ScopedEntries entries;

    const auto system = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "system-palette-middle";
    });
    if (system == vectors.end()) return 10;
    const auto system_row = run(*system);
    if (!contains(system_row, "return=00770000") ||
        !contains(system_row, "events=g:00000000:01000000|"
                              "v:01000000:00000018|"
                              "y:01000000:00000000:00000100|"
                              "x:00000000:01000000|"
                              "c:")) return 11;

    const auto black = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "black-reserved-palette";
    });
    if (black == vectors.end()) return 12;
    const auto black_row = run(*black);
    if (!contains(black_row, "return=00000000") ||
        event_count("c:") != 1 || event_count("s:") != 2 ||
        event_count("r:") != 1 || event_count("z:") != 1 ||
        event_count("x:") != 1) return 13;

    const auto zero = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "rebuild-zero-palette";
    });
    if (zero == vectors.end()) return 14;
    const auto zero_row = run(*zero);
    if (!contains(zero_row, "events=none") || !contains(zero_row, "palette=00000000")) {
      return 15;
    }

    const auto legacy = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "rebuild-legacy-realize";
    });
    if (legacy == vectors.end()) return 16;
    const auto legacy_row = run(*legacy);
    if (event_count("d:") != 2 || event_count("i:") != 1 ||
        event_count("u:") != 1 || !contains(legacy_row, "range=00000015,00000008")) {
      return 17;
    }

    const auto modern = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "rebuild-modern-realize-zero";
    });
    if (modern == vectors.end()) return 18;
    const auto modern_row = run(*modern);
    if (event_count("d:") != 0 || event_count("i:") != 0 ||
        event_count("u:") != 0 || !contains(modern_row, "range=00000020,00000010")) {
      return 19;
    }

    const auto initialize = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "initialize-palette-pattern-a";
    });
    if (initialize == vectors.end()) return 21;
    const auto initialize_row = run(*initialize);
    if (event_count("c:") != 2 || event_count("p:") != 1 ||
        event_count("y:") != 1 || event_count("d:") != 0 ||
        !contains(initialize_row, "palette=00770000") ||
        !contains(initialize_row, "range=00000000,00000100")) {
      return 22;
    }
  } catch (const std::exception&) {
    return 20;
  }
  return 0;
}
