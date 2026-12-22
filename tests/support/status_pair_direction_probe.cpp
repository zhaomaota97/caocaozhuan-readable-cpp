#include <caocao/native/status_occupancy.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

struct Vector {
  std::string name;
  std::uint16_t first_x;
  std::uint16_t first_y;
  std::uint16_t first_state;
  std::uint16_t second_x;
  std::uint16_t second_y;
  std::uint16_t second_state;
};

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

void store_u16(std::uint8_t* object, std::size_t offset,
               std::uint16_t value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

std::string trace;
std::uint16_t first_state = 0;

std::uint16_t __fastcall read_state(void* object, void*) noexcept {
  std::uint16_t value = 0;
  std::memcpy(&value, static_cast<std::uint8_t*>(object) + 0x2e, 2U);
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(4) << value;
  trace = "state=" + output.str();
  return first_state;
}

std::uint16_t __cdecl classify(
    std::uint16_t first_x, std::uint16_t first_y,
    std::uint16_t second_x, std::uint16_t second_y) noexcept {
  std::ostringstream output;
  output << std::hex << std::setfill('0')
         << "classify=" << std::setw(4) << first_x
         << ':' << std::setw(4) << first_y
         << ':' << std::setw(4) << second_x
         << ':' << std::setw(4) << second_y;
  trace = output.str();
  return 0x1234U;
}

std::string run(const Vector& vector) {
  auto& dependencies = caocao::native::status_occupancy_dependencies();
  dependencies.read_word_status_occupancy_dependencies = &read_state;
  dependencies.classify_direction = &classify;
  trace.clear();
  first_state = vector.first_state;

  std::array<std::uint8_t, 0x40> first{};
  std::array<std::uint8_t, 0x40> second{};
  store_u16(first.data(), 0x04, vector.first_x);
  store_u16(first.data(), 0x06, vector.first_y);
  store_u16(first.data(), 0x2e, vector.first_state);
  store_u16(second.data(), 0x04, vector.second_x);
  store_u16(second.data(), 0x06, vector.second_y);
  store_u16(second.data(), 0x2e, vector.second_state);

  caocao::native::classify_status_pair_direction(
      first.data(), second.data());
  caocao::native::reset_status_occupancy_dependencies();
  return "name=" + vector.name + " " + trace;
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
    std::array<std::string, 7> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto end = line.find('\t', start);
      fields[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      start = end == std::string::npos ? line.size() : end + 1U;
    }
    std::cout << run({fields[0],
                      static_cast<std::uint16_t>(parse_hex(fields[1])),
                      static_cast<std::uint16_t>(parse_hex(fields[2])),
                      static_cast<std::uint16_t>(parse_hex(fields[3])),
                      static_cast<std::uint16_t>(parse_hex(fields[4])),
                      static_cast<std::uint16_t>(parse_hex(fields[5])),
                      static_cast<std::uint16_t>(parse_hex(fields[6]))})
              << '\n';
  }
  return 0;
}
