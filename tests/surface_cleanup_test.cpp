#include "support/surface_cleanup_fixture.hpp"

#include <algorithm>
#include <string>

namespace {

bool contains(const std::string& value, const std::string& needle) noexcept {
  return value.find(needle) != std::string::npos;
}

std::size_t event_count(const std::string& prefix) noexcept {
  std::size_t count = 0;
  for (const auto& event : surface_cleanup_test_support::events) {
    if (event.starts_with(prefix)) ++count;
  }
  return count;
}

}  // namespace

int main() {
  using namespace surface_cleanup_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/surface_cleanup.tsv");
    ScopedEntries entries;

    const auto full = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "cleanup-three-mixed";
    });
    if (full == vectors.end()) return 10;
    const auto full_row = run(*full);
    if (!contains(full_row, "surfaces=00000000,00000000,00000000,") ||
        !contains(full_row, "palette=00000000") ||
        event_count("select:") != 4 || event_count("object:") != 5 ||
        event_count("setmap:") != 1 || event_count("dc:") != 3) return 11;

    const auto release = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "release-valid";
    });
    if (release == vectors.end()) return 12;
    const auto release_row = run(*release);
    if (event_count("select:") != 1 || event_count("object:") != 1 ||
        event_count("dc:") != 1 || !contains(release_row, "palette=")) return 13;

    const auto skip_surface = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "release-skip-missing-surface";
    });
    if (skip_surface == vectors.end()) return 14;
    const auto skip_surface_row = run(*skip_surface);
    if (event_count("select:") != 0 ||
        !contains(skip_surface_row, "events=none")) return 15;

    const auto skip_retained = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "release-skip-missing-retained";
    });
    if (skip_retained == vectors.end()) return 16;
    const auto skip_retained_row = run(*skip_retained);
    if (event_count("select:") != 0 ||
        !contains(skip_retained_row, "events=none")) return 17;

    const auto palette = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "cleanup-empty-surfaces-palette-only";
    });
    if (palette == vectors.end()) return 18;
    const auto palette_row = run(*palette);
    if (event_count("object:") != 1 ||
        !contains(palette_row, "palette=00000000")) return 19;

    const auto empty = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "cleanup-empty";
    });
    if (empty == vectors.end()) return 20;
    const auto empty_row = run(*empty);
    if (event_count("select:") != 0 ||
        !contains(empty_row, "events=none")) return 21;
  } catch (const std::exception&) {
    return 22;
  }
  return 0;
}
