#pragma once

#include <caocao/native/bounded_parameters.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace bounded_parameters_test_support {

struct Vector {
  std::string name;
  std::uint32_t selector;
  std::uint32_t value;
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
    std::string selector;
    std::string value;
    if (!(row >> vector.name >> selector >> value)) continue;
    vector.selector = parse_hex(selector);
    vector.value = parse_hex(value);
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

inline std::array<std::uint8_t, 0x24> initial_object() {
  std::array<std::uint8_t, 0x24> object{};
  for (std::size_t index = 0; index < object.size(); ++index) {
    object[index] = static_cast<std::uint8_t>(0x60U + index);
  }
  return object;
}

inline std::string run(const Vector& input) {
  auto object = initial_object();
  caocao::native::store_bounded_parameter_406f54(
      object.data(), nullptr, input.selector, input.value);
  return "name=" + input.name + " selector=" + hex32(input.selector) +
      " value=" + hex32(input.value) + " after=" +
      hex_bytes(object.data(), object.size());
}

}  // namespace bounded_parameters_test_support
