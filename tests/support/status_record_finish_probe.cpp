#include <caocao/native/game_globals.hpp>
#include <caocao/native/status_records.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

struct Vector {
  std::string name;
  std::uint32_t seed;
  std::uint16_t slot;
  std::uint32_t mask;
};

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t size) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= bytes[index];
    hash *= 16777619U;
  }
  return hash;
}

std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x40> record{};
  for (std::size_t index = 0; index < record.size(); ++index) {
    record[index] = static_cast<std::uint8_t>(vector.seed + index * 13U);
  }
  record[0x3c] = static_cast<std::uint8_t>(vector.slot);
  record[0x3d] = static_cast<std::uint8_t>(vector.slot >> 8U);

  caocao::native::set_differential_global_value(0x00498070U, vector.mask);
  caocao::native::retire_status_record(record.data());

  const auto mask = caocao::native::global_state_snapshot().value_global_state_snapshot_slot_27;
  std::ostringstream output;
  output << "name=" << vector.name
         << " record=" << hex32(fnv1a(record.data(), record.size()))
         << " mask=" << hex32(mask);
  return output.str();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream input(argv[1]);
  if (!input) return 2;

  std::string header;
  std::getline(input, header);
  std::string line;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::array<std::string, 4> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto end = line.find('\t', start);
      fields[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      start = end == std::string::npos ? line.size() : end + 1U;
    }
    std::cout << run({fields[0], parse_hex(fields[1]),
                      static_cast<std::uint16_t>(parse_hex(fields[2])),
                      parse_hex(fields[3])})
              << '\n';
  }
  return 0;
}
