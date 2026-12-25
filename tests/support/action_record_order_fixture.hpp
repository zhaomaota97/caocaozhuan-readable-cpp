#pragma once

#include <caocao/native/action_record_order.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

namespace action_record_order_test_support {

constexpr std::size_t kOrderCount = 0x19U;
constexpr std::size_t kRecordCount = 0x1AU;
constexpr std::size_t kRecordStride = 0x48U;
constexpr std::size_t kRankOffset = 0x27U;

struct Vector {
  std::string name;
  std::array<std::uint8_t, kOrderCount> ranks;
};

inline std::uint8_t parse_byte(const std::string& text,
                               std::size_t offset) {
  const auto field = text.substr(offset * 2U, 2U);
  return static_cast<std::uint8_t>(std::stoul(field, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto separator = line.find('\t');
    if (separator == std::string::npos) return {};
    Vector vector{line.substr(0U, separator), {}};
    const auto ranks = line.substr(separator + 1U);
    if (ranks.size() != kOrderCount * 2U) return {};
    for (std::size_t index = 0U; index < kOrderCount; ++index) {
      vector.ranks[index] = parse_byte(ranks, index);
    }
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, kRecordCount * kRecordStride> records{};
  std::array<std::uint32_t, kOrderCount> order{};
  std::uint32_t start_sentinel = 0xdeadbeefU;
  std::uint32_t end_sentinel = 0xdeadbeefU;
  for (std::size_t index = 0U; index < records.size(); ++index) {
    records[index] = static_cast<std::uint8_t>((index * 37U + 11U) & 0xffU);
  }
  for (std::size_t index = 0U; index < kOrderCount; ++index) {
    records[(index + 1U) * kRecordStride + kRankOffset] =
        vector.ranks[index];
    order[index] = 0xa5000000U + static_cast<std::uint32_t>(index);
  }

  auto& hooks = caocao::native::action_record_order_dependencies();
  hooks.records = records.data();
  hooks.order = order.data();
  hooks.start_sentinel = &start_sentinel;
  hooks.end_sentinel = &end_sentinel;
  caocao::native::sort_action_record_order();
  caocao::native::reset_action_record_order_dependencies();

  std::ostringstream stream;
  stream << "name=" << vector.name << " start=" << hex32(start_sentinel)
         << " end=" << hex32(end_sentinel) << " order=";
  for (const auto value : order) stream << hex32(value);
  return stream.str();
}

inline std::string expected(const Vector& vector) {
  std::array<std::uint32_t, kOrderCount> order{};
  std::iota(order.begin(), order.end(), 1U);
  std::stable_sort(order.begin(), order.end(), [&](std::uint32_t first,
                                                   std::uint32_t second) {
    return vector.ranks[first - 1U] > vector.ranks[second - 1U];
  });

  std::ostringstream stream;
  stream << "name=" << vector.name << " start=00000000 end=00000000"
         << " order=";
  for (const auto value : order) stream << hex32(value);
  return stream.str();
}

}  // namespace action_record_order_test_support
