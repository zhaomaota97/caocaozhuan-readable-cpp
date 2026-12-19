#include <caocao/native/grid_tables.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint32_t argument0;
  std::uint32_t argument1;
  std::uint32_t argument2;
  std::uint32_t argument3;
  std::uint32_t argument4;
  std::uint32_t pointer_offset;
};

std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size() || value > 0xffffffffULL) {
    throw std::runtime_error("invalid hexadecimal value");
  }
  return static_cast<std::uint32_t>(value);
}

void print_grid(const caocao::native::MapGridSnapshot& grid) {
  for (const auto word : grid) {
    std::cout << std::hex << std::nouppercase << std::setfill('0')
              << std::setw(4) << word;
  }
  std::cout << std::dec;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 2;
  std::string header;
  std::getline(stream, header);
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 8> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto end = line.find('\t', start);
      fields[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      start = end == std::string::npos ? line.size() : end + 1U;
    }
    const Vector vector{
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7])};

    std::cout << "case=" << vector.name << " grid=";
    if (vector.function == 0x004276f3U) {
      caocao::native::set_differential_map_grid_pointer_offset(
          vector.pointer_offset);
      for (std::size_t index = 0;
           index < caocao::native::kMapGridWords; ++index) {
        caocao::native::set_differential_map_grid_word(
            index, static_cast<std::uint16_t>(index * 7U + 3U));
      }
      caocao::native::initialize_map_grid_4276f3();
      print_grid(caocao::native::map_grid_snapshot());
    } else if (vector.function == 0x00427789U) {
      for (std::size_t index = 0;
           index < caocao::native::kMapGridWords; ++index) {
        caocao::native::set_differential_map_grid_flag_word(
            index, static_cast<std::uint16_t>(index * 13U + 7U));
      }
      caocao::native::or_map_grid_rectangle_427789(
          vector.argument0, vector.argument1, vector.argument2,
          vector.argument3, vector.argument4);
      print_grid(caocao::native::map_grid_flags_snapshot());
    } else {
      throw std::runtime_error("unknown grid function");
    }
    std::cout << '\n';
  }
  return 0;
}
