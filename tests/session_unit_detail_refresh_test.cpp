#include <session_unit_detail_refresh_fixture.hpp>

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       session_unit_detail_refresh_test_support::load_vectors(argv[1])) {
    const auto row = session_unit_detail_refresh_test_support::run(vector);
    const auto count = [&row](const std::string& needle) {
      std::size_t result = 0;
      std::size_t start = 0;
      while ((start = row.find(needle, start)) != std::string::npos) {
        ++result;
        start += needle.size();
      }
      return result;
    };
    const std::string separator(1U, static_cast<char>(124));
    const bool skipped = vector.window == 0U || vector.selection == 0xFFU;
    if (skipped) {
      if (row != vector.name + separator) return 1;
      continue;
    }
    if (count(separator + "H00000000,") != 1U ||
        count(separator + "H00000001,") != 1U ||
        count(separator + "J00000000,") != 1U ||
        count(separator + "J00000001,") != 1U ||
        count(separator + "V") != 1U) {
      return 2;
    }
    const auto level_reads = vector.level_0 == 0xFFU ? 1U : 3U;
    if (count(separator + "L") != level_reads) return 3;
    for (std::uint32_t index = 0; index < 5U; ++index) {
      const auto marker = separator + "U" +
          session_unit_detail_refresh_test_support::hex8(index) + ',';
      if (count(marker) != 2U) return 4;
    }
  }
  return 0;
}
