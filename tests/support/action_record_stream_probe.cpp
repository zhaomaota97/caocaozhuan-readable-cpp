#include <caocao/native/action_record_stream.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Vector {
  std::string name;
  std::uint32_t operation{};
  std::uint32_t seed{};
};

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::vector<Vector> load(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open action-record stream vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector;
    std::string field;
    if (!std::getline(row, vector.name, '\t') ||
        !std::getline(row, field, '\t')) {
      throw std::runtime_error("incomplete action-record stream row");
    }
    vector.operation = number(field);
    if (!std::getline(row, field, '\t')) throw std::runtime_error("missing seed");
    vector.seed = number(field);
    result.push_back(vector);
  }
  return result;
}

template <std::size_t Size>
void fill_pattern(std::array<std::uint8_t, Size>& bytes,
                  std::uint32_t seed, std::uint32_t stride) {
  for (std::uint32_t index = 0; index < Size; ++index) {
    bytes[index] = static_cast<std::uint8_t>(seed + index * stride);
  }
}

template <std::size_t Size>
std::string hex(const std::array<std::uint8_t, Size>& bytes) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (const auto value : bytes) {
    stream << std::setw(2) << static_cast<std::uint32_t>(value);
  }
  return stream.str();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector : load(argv[1])) {
      std::array<std::uint8_t, 0x60> record{};
      std::array<std::uint8_t, 0x60> buffer{};
      std::uint32_t result = 0xFFFFFFFFU;
      if (vector.operation == 0x00408F2EU) {
        fill_pattern(record, vector.seed, 13U);
        buffer.fill(0xCCU);
        const auto* end = caocao::native::serialize_action_record_408f2e(
            record.data(), nullptr, buffer.data());
        result = static_cast<std::uint32_t>(end - buffer.data());
      } else if (vector.operation == 0x00409188U) {
        record.fill(0xCCU);
        fill_pattern(buffer, vector.seed, 29U);
        const auto* end = caocao::native::deserialize_action_record_409188(
            record.data(), nullptr, buffer.data());
        result = static_cast<std::uint32_t>(end - buffer.data());
      }
      std::cout << "name=" << vector.name
                << " result=" << std::hex << std::setfill('0')
                << std::setw(8) << result
                << " record=" << hex(record)
                << " buffer=" << hex(buffer) << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
