#pragma once

#include <caocao/native/unit_order_sort.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace unit_order_sort_test_support {

struct Coordinate {
  std::uint8_t unit{0};
  std::uint8_t x{0};
  std::uint8_t y{0};
};

struct Vector {
  std::string name;
  std::vector<std::uint8_t> order;
  std::vector<Coordinate> coordinates;
  std::string expected_trace;
};

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  std::vector<std::uint8_t> bytes;
  for (std::size_t offset = 0; offset + 1U < text.size(); offset += 2U) {
    bytes.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(offset, 2), nullptr, 16)));
  }
  return bytes;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    std::istringstream fields(line);
    std::array<std::string, 4> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    const auto coordinate_bytes = parse_bytes(text[2]);
    std::vector<Coordinate> coordinates;
    for (std::size_t offset = 0; offset + 2U < coordinate_bytes.size();
         offset += 3U) {
      coordinates.push_back({coordinate_bytes[offset],
                             coordinate_bytes[offset + 1U],
                             coordinate_bytes[offset + 2U]});
    }
    vectors.push_back(
        {text[0], parse_bytes(text[1]), coordinates, text[3]});
  }
  return vectors;
}

namespace detail {

inline const Vector* current = nullptr;
inline std::array<std::array<std::uint8_t, 2>, 256> positions{};

inline std::uintptr_t __fastcall initialize_coordinate(
    const void* coordinate, void*) noexcept {
  return reinterpret_cast<std::uintptr_t>(coordinate);
}

inline std::uint8_t* __fastcall copy_coordinate(
    void* destination, void*, const std::uint8_t* source) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(destination);
  bytes[0] = source[0];
  bytes[1] = source[1];
  return bytes;
}

inline std::uint8_t* __fastcall record_position(
    void* record, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  const auto index = static_cast<std::size_t>(
      (address - static_cast<std::uintptr_t>(0x004B2C50U)) / 0x24U);
  return positions[index].data();
}

inline caocao::native::UnitOrderSortDependencies dependencies() {
  return {&initialize_coordinate, &copy_coordinate, &record_position};
}

inline std::string hex_byte(std::uint8_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(2)
         << static_cast<unsigned>(value);
  return stream.str();
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x700> receiver;
  receiver.fill(0xa5U);
  detail::positions.fill({0U, 0U});
  for (const auto& coordinate : vector.coordinates) {
    detail::positions[coordinate.unit] = {coordinate.x, coordinate.y};
  }
  for (std::size_t index = 0; index < vector.order.size(); ++index) {
    receiver[0x0cU + index] = vector.order[index];
    receiver[0x254U + index] = static_cast<std::uint8_t>(0x40U + index);
    *reinterpret_cast<std::uint32_t*>(
        receiver.data() + 0x80U + index * 4U) =
        0x80000000U + static_cast<std::uint32_t>(index);
    *reinterpret_cast<std::uint32_t*>(
        receiver.data() + 0x2d4U + index * 4U) =
        0x40000000U + static_cast<std::uint32_t>(index);
  }

  detail::current = &vector;
  using namespace caocao::native;
  sort_unit_order_by_position_with_hooks(
      receiver.data(), nullptr, detail::dependencies());
  detail::current = nullptr;

  std::ostringstream output;
  output << "name=" << vector.name << " order=";
  std::size_t count = 0;
  // The vector starts with the untouched receiver +0x0C byte. Sorting begins
  // at +0x0D, with at most sixteen units before the 0xFF terminator.
  while (receiver[0x0cU + count] != 0xffU && count < 18U) ++count;
  for (std::size_t index = 0; index < count; ++index) {
    output << detail::hex_byte(receiver[0x0cU + index]);
  }
  output << " aux=";
  for (std::size_t index = 0; index < count; ++index) {
    output << detail::hex_byte(receiver[0x254U + index]);
  }
  output << " first=";
  for (std::size_t index = 0; index < count; ++index) {
    output << std::hex << std::setfill('0') << std::setw(8)
           << *reinterpret_cast<std::uint32_t*>(
                  receiver.data() + 0x80U + index * 4U);
  }
  output << " second=";
  for (std::size_t index = 0; index < count; ++index) {
    output << std::hex << std::setfill('0') << std::setw(8)
           << *reinterpret_cast<std::uint32_t*>(
                  receiver.data() + 0x2d4U + index * 4U);
  }
  return output.str();
}

}  // namespace unit_order_sort_test_support
