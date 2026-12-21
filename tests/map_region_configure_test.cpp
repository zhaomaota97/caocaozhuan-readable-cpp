#include "support/map_region_configure_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <sstream>

namespace {

std::size_t count(const std::string& text, const std::string& needle) {
  std::size_t result = 0;
  std::size_t offset = 0;
  while ((offset = text.find(needle, offset)) != std::string::npos) {
    ++result;
    offset += needle.size();
  }
  return result;
}

std::string field_bytes(const map_region_configure_test_support::Vector& v) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto value : {v.x, v.y, v.width, v.height}) {
    stream << std::setw(2) << (value & 0xffU);
  }
  return stream.str();
}

}  // namespace

int main() {
  const auto vectors = map_region_configure_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_region_configure.tsv");
  if (vectors.size() < 8U) {
    std::cerr << "map-region-configure coverage is too small\n";
    return 1;
  }
  for (const auto& vector : vectors) {
    const auto output = map_region_configure_test_support::run(vector);
    const auto fields = "fields=" + field_bytes(vector) + '/';
    const auto field_match = output.find(fields) != std::string::npos;
    const auto configure_count = count(output, "configure=");
    const auto capture_count = count(output, "capture=");
    const auto lookup_count = count(output, "lookup=");
    const auto line_count = count(output, "line=");
    const auto retain_count = count(output, "retain/");
    const auto release_count = count(output, "release/");
    if (!field_match || configure_count != 5U || capture_count != 1U ||
        lookup_count != 3U || line_count != 8U || retain_count != 1U ||
        release_count != 1U) {
      std::cerr << "map-region-configure invariant mismatch: " << output
                << "\nfields=" << fields << " match=" << field_match
                << " configure=" << configure_count
                << " capture=" << capture_count << " lookup=" << lookup_count
                << " line=" << line_count << " retain=" << retain_count
                << " release=" << release_count << '\n';
      return 1;
    }
  }
  std::cout << "O\n";
  return 0;
}
