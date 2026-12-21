#pragma once

#include <caocao/native/record_stream_codecs.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace record_stream_codecs_test_support {

struct Vector {
  std::string name;
  std::uint32_t fill;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    std::string fill;
    if (!(row >> vector.name >> fill)) continue;
    vector.fill = parse_hex(fill);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t size) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    stream << std::setw(2) << static_cast<std::uint32_t>(bytes[index]);
  }
  return stream.str();
}

template <std::size_t Size>
inline std::array<std::uint8_t, Size> seed_object(std::uint8_t fill) {
  std::array<std::uint8_t, Size> result{};
  for (std::size_t index = 0; index < result.size(); ++index) {
    result[index] = static_cast<std::uint8_t>(fill + index * 3U);
  }
  return result;
}

template <std::size_t Size>
inline std::array<std::uint8_t, Size> seed_stream(std::uint8_t fill) {
  std::array<std::uint8_t, Size> result{};
  for (std::size_t index = 0; index < result.size(); ++index) {
    result[index] = static_cast<std::uint8_t>(fill + index * 5U);
  }
  return result;
}

inline std::uint32_t address_of(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::string run(const Vector& input) {
  using namespace caocao::native;
  const auto fill = static_cast<std::uint8_t>(input.fill);
  std::string result = "name=" + input.name + " ";

  {
    auto object = seed_object<0x520>(fill);
    auto stream = seed_stream<0x500>(fill);
    auto* const end = write_unit_state_44f153(
        object.data(), nullptr, stream.data());
    result += "unit-write:result=" +
        hex32(address_of(end) - address_of(stream.data())) +
        ":stream=" + hex_bytes(stream.data(), 0x4F2U) + ";";
  }

  {
    auto object = seed_object<0x520>(fill);
    auto stream = seed_stream<0x500>(fill);
    auto* const end = read_unit_state_44f384(
        object.data(), nullptr, stream.data());
    result += "unit-read:result=" +
        hex32(address_of(end) - address_of(stream.data())) +
        ":object=" + hex_bytes(object.data(), object.size()) + ";";
  }

  {
    auto object = seed_object<0x24>(fill);
    auto stream = seed_stream<0x20>(fill);
    auto* const end = write_class_state_442bf6(
        object.data(), nullptr, stream.data());
    result += "class-write:result=" +
        hex32(address_of(end) - address_of(stream.data())) +
        ":stream=" + hex_bytes(stream.data(), 0x1AU) + ";";
  }

  {
    auto object = seed_object<0x24>(fill);
    auto stream = seed_stream<0x20>(fill);
    auto* const end = read_class_state_442e26(
        object.data(), nullptr, stream.data());
    result += "class-read:result=" +
        hex32(address_of(end) - address_of(stream.data())) +
        ":object=" + hex_bytes(object.data(), object.size()) + ";";
  }

  return result;
}

}  // namespace record_stream_codecs_test_support
