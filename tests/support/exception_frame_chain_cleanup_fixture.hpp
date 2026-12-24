#pragma once

#include <caocao/native/exception_frame_chain_cleanup.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace exception_frame_chain_cleanup_test_support {

struct Vector {
  std::string name;
  std::int32_t initial = 0;
  std::int32_t stop = 0;
  std::int32_t count = 0;
  std::array<std::int32_t, 3> next{};
  std::array<std::uint32_t, 3> callback{};
};

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::array<std::string, 10> fields{};
    for (auto& field : fields) {
      if (!std::getline(row, field, static_cast<char>(9))) return {};
    }
    Vector vector{};
    vector.name = fields[0];
    vector.initial = static_cast<std::int32_t>(parse_word(fields[1]));
    vector.stop = static_cast<std::int32_t>(parse_word(fields[2]));
    vector.count = static_cast<std::int32_t>(parse_word(fields[3]));
    for (std::size_t index = 0; index < 3U; ++index) {
      vector.next[index] = static_cast<std::int32_t>(
          parse_word(fields[4 + index * 2]));
      vector.callback[index] = parse_word(fields[5 + index * 2]);
    }
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::array<std::uint32_t, 3> callback_counts{};

inline std::uint32_t __cdecl callback_one() noexcept {
  ++callback_counts[0];
  return 0U;
}

inline std::uint32_t __cdecl callback_two() noexcept {
  ++callback_counts[1];
  return 0U;
}

inline std::uint32_t __cdecl callback_three() noexcept {
  ++callback_counts[2];
  return 0U;
}

inline std::string run(const Vector& vector) {
  alignas(16) std::array<std::uint32_t, 4> frame{};
  std::array<caocao::native::ExceptionFrameChainEntry, 3> entries{};
  std::array<std::uint32_t, 3> callback_addresses = {
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(&callback_one)),
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(&callback_two)),
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(&callback_three)),
  };
  frame[2] = static_cast<std::uint32_t>(vector.initial);
  for (std::size_t index = 0; index < 3U; ++index) {
    entries[index].next = vector.next[index];
    entries[index].callback = vector.callback[index] != 0U
                                  ? callback_addresses[index]
                                  : 0U;
  }
  const caocao::native::ExceptionFrameChainTable table{
      0U, vector.count, entries.data()};
  callback_counts = {};
  caocao::native::cleanup_exception_frame_chain(
      frame.data(), nullptr, &table, vector.stop);
  std::ostringstream output;
  output << "name=" << vector.name << " final=" << std::hex << std::nouppercase
         << std::setfill('0') << std::setw(8) << frame[2] << " calls="
         << callback_counts[0] << ',' << callback_counts[1] << ','
         << callback_counts[2];
  return output.str();
}

}  // namespace exception_frame_chain_cleanup_test_support
