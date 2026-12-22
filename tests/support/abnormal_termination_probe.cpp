#include <caocao/native/runtime_primitives.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <intrin.h>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Vector {
  std::string name;
  std::uint32_t handler;
  std::uint32_t registration_value;
  std::uint32_t nested_value;
  std::uint32_t expected;
};

std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size() || value > 0xffffffffULL) {
    throw std::runtime_error("invalid hexadecimal vector value: " + text);
  }
  return static_cast<std::uint32_t>(value);
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");

  std::vector<Vector> vectors;
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("vector file is empty");
  }
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 5> columns;
    std::size_t start = 0;
    for (std::size_t index = 0; index < columns.size(); ++index) {
      const auto separator = line.find('\t', start);
      columns[index] = line.substr(
          start, separator == std::string::npos
                     ? std::string::npos : separator - start);
      if (index + 1U != columns.size()) {
        if (separator == std::string::npos) {
          throw std::runtime_error("malformed vector row: " + line);
        }
        start = separator + 1U;
      }
    }
    vectors.push_back({
        columns[0], parse_hex(columns[1]), parse_hex(columns[2]),
        parse_hex(columns[3]), parse_hex(columns[4])});
  }
  return vectors;
}

void print_hex(std::uint32_t value) {
  std::cout << std::hex << std::nouppercase << std::setfill('0')
            << std::setw(8) << value << std::dec;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector : load_vectors(argv[1])) {
    alignas(4) std::array<std::uint32_t, 4> registration{};
    alignas(4) std::array<std::uint32_t, 4> nested{};
    registration[1] = vector.handler;
    registration[2] = vector.registration_value;
    registration[3] = reinterpret_cast<std::uint32_t>(nested.data());
    nested[3] = vector.nested_value;

    const auto previous = __readfsdword(0);
    __writefsdword(0, reinterpret_cast<std::uint32_t>(registration.data()));
    const auto result = caocao::native::detect_abnormal_termination();
    __writefsdword(0, previous);

    std::cout << "name=" << vector.name << " result=";
    print_hex(result);
    std::cout << " expected=";
    print_hex(vector.expected);
    std::cout << '\n';
  }
  return 0;
}
