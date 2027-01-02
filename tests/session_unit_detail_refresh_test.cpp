#include <session_unit_detail_refresh_fixture.hpp>

#include <array>
#include <cstring>
#include <iostream>
#include <string>

namespace {

// The native session detail panel (0x0045C697) hands the general's
// 0x48-byte record straight to the five direct action-score routines
// (0x00407126, 0x00407188, 0x00407157, 0x004071B9, 0x004071EA). The first
// dword of such a record is not an index (Cao Cao's record begins with
// 0x00CA1000), so wiring these hooks to unit_stat_default_unit_stat_*
// dereferences a wild pointer. With no class entries present the direct
// routines return the record's base stat byte unchanged.
bool default_refresh_wiring_matches_native() {
  std::array<std::uint8_t, 0x48> record{};
  const std::uint32_t wild_index = 0x00CA1000U;
  std::memcpy(record.data(), &wild_index, sizeof(wild_index));
  for (std::size_t index = 0; index < 3U; ++index) {
    record[0x2E + index * 3U] = 0xFFU;
  }
  record[0x15] = 11U;
  record[0x16] = 22U;
  record[0x17] = 33U;
  record[0x18] = 44U;
  record[0x19] = 55U;
  caocao::native::reset_session_unit_detail_refresh_dependencies();
  const auto& hooks =
      caocao::native::session_unit_detail_refresh_dependencies();
  return hooks.unit_stat_1(record.data(), nullptr) == 11U &&
      hooks.unit_stat_2(record.data(), nullptr) == 33U &&
      hooks.unit_stat_3(record.data(), nullptr) == 22U &&
      hooks.unit_stat_4(record.data(), nullptr) == 44U &&
      hooks.unit_stat_5(record.data(), nullptr) == 55U;
}

}  // namespace

int main(int argc, char** argv) {
  if (!default_refresh_wiring_matches_native()) return 5;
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
