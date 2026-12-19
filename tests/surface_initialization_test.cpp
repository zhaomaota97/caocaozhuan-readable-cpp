#include "support/surface_initialization_fixture.hpp"

#include <algorithm>
#include <string>

namespace {

bool contains(const std::string& value, const std::string& needle) noexcept {
  return value.find(needle) != std::string::npos;
}

std::size_t event_count(const std::string& prefix) noexcept {
  std::size_t count = 0;
  for (const auto& event : surface_initialization_test_support::events) {
    if (event.starts_with(prefix)) ++count;
  }
  return count;
}

}  // namespace

int main() {
  using namespace surface_initialization_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/surface_initialization.tsv");
    ScopedEntries entries;

    const auto three = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "initialize-three-selected-middle";
    });
    if (three == vectors.end()) return 10;
    const auto three_row = run(*three);
    if (!contains(three_row, "count=00000003") ||
        !contains(three_row, " draw=b1 ") ||
        !contains(three_row, "state=00000000,00000000") ||
        !contains(three_row, "queue=00000000,00000000,00000000") ||
        event_count("o:") != 4 || event_count("show:") != 1 ||
        !contains(three_row, "show:00400000:00000005")) {
      return 11;
    }

    const auto outside = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "initialize-one-selected-outside";
    });
    if (outside == vectors.end()) return 12;
    const auto outside_row = run(*outside);
    if (!contains(outside_row, " draw=b0 ") || event_count("o:") != 1 ||
        event_count("show:") != 1) return 13;

    const auto zero = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "initialize-zero-surfaces";
    });
    if (zero == vectors.end()) return 14;
    const auto zero_row = run(*zero);
    if (!contains(zero_row, "count=00000000") ||
        !contains(zero_row, " draw=00abcdef ") || event_count("o:") != 0 ||
        event_count("show:") != 1 ||
        !contains(zero_row, "state=00000000,00000000") ||
        !contains(zero_row, "queue=00000000,00000000,00000000")) return 15;

    const auto mode_seven = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "refresh-mode-seven";
    });
    if (mode_seven == vectors.end()) return 16;
    const auto mode_row = run(*mode_seven);
    if (!contains(mode_row, "events=none") ||
        !contains(mode_row, "index=00000000")) return 17;

    const auto zero_width = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "refresh-zero-width";
    });
    if (zero_width == vectors.end()) return 18;
    const auto zero_width_row = run(*zero_width);
    if (!contains(zero_width_row, "events=none") ||
        !contains(zero_width_row, "index=00000002")) return 19;
  } catch (const std::exception&) {
    return 20;
  }
  return 0;
}
