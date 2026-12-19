#include <caocao/native/status_records.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint16_t identifier;
  std::string text;
  std::uint8_t seed;
};

std::array<std::uint8_t, 0x48> source_record{};

std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 0));
}

std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (std::size_t index = 0U; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

Vector parse_vector(const std::string& line) {
  std::array<std::string, 5> fields{};
  std::size_t start = 0U;
  for (std::size_t index = 0U; index < fields.size(); ++index) {
    const auto end = line.find('\t', start);
    fields[index] = line.substr(
        start, end == std::string::npos ? std::string::npos : end - start);
    start = end == std::string::npos ? line.size() : end + 1U;
  }
  return {fields[0], parse_hex(fields[1]),
          static_cast<std::uint16_t>(parse_hex(fields[2])), fields[3],
          static_cast<std::uint8_t>(parse_hex(fields[4]))};
}

void* __cdecl source_callback(std::uint16_t) noexcept {
  return source_record.data();
}

std::string run_vector(const Vector& vector) {
  for (std::size_t index = 0U; index < source_record.size(); ++index) {
    source_record[index] = static_cast<std::uint8_t>(vector.seed + index);
  }
  if (vector.text == "0") {
    source_record[0x08U] = 0U;
  } else {
    const auto count = std::min<std::size_t>(
        vector.text.size(), source_record.size() - 0x09U);
    std::memcpy(source_record.data() + 0x08U, vector.text.data(), count);
    source_record[0x08U + count] = 0U;
  }

  status_record_dependencies().source_record_4268cc = &source_callback;
  std::uint32_t pointer = 0U;
  if (vector.function == 0x004268CCU) {
    pointer = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        status_source_object_4268cc(vector.identifier)));
  } else if (vector.function == 0x00426923U) {
    release_status_source_426923(vector.identifier);
    pointer = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        status_source_object_4268cc(vector.identifier)));
  } else {
    return "unsupported";
  }

  return "case=" + vector.name + " pointer=" + hex32(pointer) +
         " record=" + hex_bytes(source_record.data(), source_record.size());
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 3;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty()) std::cout << run_vector(parse_vector(line)) << '\n';
  }
  reset_status_record_dependencies();
  return 0;
}
