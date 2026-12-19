#include <caocao/native/runtime_primitives.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Vector {
  std::string name;
  std::array<std::uint32_t, 6> fields;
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
    std::array<std::string, 8> columns;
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
    Vector vector;
    vector.name = columns[0];
    for (std::size_t index = 0; index < vector.fields.size(); ++index) {
      vector.fields[index] = parse_hex(columns[index + 1U]);
    }
    vector.expected = parse_hex(columns[7]);
    vectors.push_back(vector);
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
    alignas(4) std::array<std::uint32_t, 16> record{};
    record.fill(0xa5a5a5a5U);
    record[0] = vector.fields[0];
    record[4] = vector.fields[1];
    record[5] = vector.fields[2];
    record[6] = vector.fields[3];
    record[7] = vector.fields[4];
    record[8] = vector.fields[5];
    void* pointer = record.data();
    const auto result = caocao::native::is_cpp_exception_record_482430(
        &pointer);
    std::cout << "name=" << vector.name << " result=";
    print_hex(result);
    std::cout << " expected=";
    print_hex(vector.expected);
    std::cout << '\n';
  }
  return 0;
}
