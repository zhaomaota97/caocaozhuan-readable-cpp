#include <caocao/native/game_globals.hpp>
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
  std::array<std::uint32_t, 6> arguments;
  std::uint32_t map_offset;
  std::uint32_t map_value;
  std::uint32_t meta_width;
  std::uint32_t meta_height;
  std::uint32_t meta_layers;
  std::uint32_t camera_x;
  std::uint32_t camera_y;
};

std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size() || value > 0xffffffffULL) {
    throw std::runtime_error("invalid hexadecimal value");
  }
  return static_cast<std::uint32_t>(value);
}

std::string hex16(std::uint16_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(4) << value;
  return output.str();
}

std::uint32_t grid_digest() {
  std::uint32_t hash = 2166136261U;
  for (const auto value : caocao::native::map_grid_flags_snapshot()) {
    for (const auto byte : {static_cast<std::uint8_t>(value),
                            static_cast<std::uint8_t>(value >> 8U)}) {
      hash ^= byte;
      hash *= 16777619U;
    }
  }
  return hash;
}

std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

void write_byte(std::size_t offset, std::uint8_t value) {
  caocao::native::set_differential_map_grid_byte(offset, value);
}

void write_word(std::size_t offset, std::uint16_t value) {
  write_byte(offset, static_cast<std::uint8_t>(value));
  write_byte(offset + 1U, static_cast<std::uint8_t>(value >> 8U));
}

void prepare_map(const Vector& vector) {
  using namespace caocao::native;
  for (std::size_t index = 0; index < kMapGridStorageBytes; ++index) {
    write_byte(index, static_cast<std::uint8_t>(index * 7U + 3U));
  }
  write_word(2, static_cast<std::uint16_t>(vector.meta_width));
  write_word(4, static_cast<std::uint16_t>(vector.meta_height));
  write_word(6, static_cast<std::uint16_t>(vector.meta_layers));
  write_word(vector.map_offset & 0xffffU,
             static_cast<std::uint16_t>(vector.map_value));
  set_differential_global_value(0x0049ceb4U, vector.camera_x);
  set_differential_global_value(0x0049ceb6U, vector.camera_y);
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 2;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 15> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto end = line.find('\t', start);
      fields[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      start = end == std::string::npos ? line.size() : end + 1U;
    }
    const Vector vector{
        fields[0],
        parse_hex(fields[1]),
        {parse_hex(fields[2]), parse_hex(fields[3]), parse_hex(fields[4]),
         parse_hex(fields[5]), parse_hex(fields[6]), parse_hex(fields[7])},
        parse_hex(fields[8]), parse_hex(fields[9]), parse_hex(fields[10]),
        parse_hex(fields[11]), parse_hex(fields[12]), parse_hex(fields[13]),
        parse_hex(fields[14])};
    prepare_map(vector);

    std::cout << "case=" << vector.name;
    if (vector.function == 0x004272C5U) {
      auto x = static_cast<std::uint16_t>(vector.arguments[0]);
      auto y = static_cast<std::uint16_t>(vector.arguments[1]);
      caocao::native::transform_map_coordinates_4272c5(
          &x, &y, vector.arguments[2]);
      std::cout << " x=" << hex16(x) << " y=" << hex16(y);
    } else if (vector.function == 0x004281C7U ||
               vector.function == 0x0042830AU) {
      auto x = static_cast<std::uint16_t>(vector.arguments[0]);
      auto y = static_cast<std::uint16_t>(vector.arguments[1]);
      const auto result = vector.function == 0x004281C7U
                              ? caocao::native::place_map_footprint_4281c7(
                                    &x, &y, vector.arguments[2],
                                    vector.arguments[3], vector.arguments[4])
                              : caocao::native::validate_map_footprint_42830a(
                                    &x, &y, vector.arguments[2],
                                    vector.arguments[3], vector.arguments[4]);
      std::cout << " x=" << hex16(x) << " y=" << hex16(y)
                << " result=" << hex16(static_cast<std::uint16_t>(result));
    } else if (vector.function == 0x0042789DU) {
      for (std::size_t index = 0;
           index < caocao::native::kMapGridWords; ++index) {
        caocao::native::set_differential_map_grid_flag_word(
            index, static_cast<std::uint16_t>(index * 13U + 7U));
      }
      const auto result = caocao::native::clip_and_mark_viewport_42789d(
          vector.arguments[0], vector.arguments[1],
          vector.arguments[2], vector.arguments[3]);
      std::cout << " result=" << hex16(result)
                << " grid=" << hex32(grid_digest());
    } else {
      std::uint16_t result = 0;
      if (vector.function == 0x00426BB6U) {
        result = caocao::native::read_map_container_word_426bb6(
            vector.arguments[0]);
      } else if (vector.function == 0x004270D3U) {
        result = caocao::native::map_tile_value_4270d3(
            vector.arguments[0], vector.arguments[1],
            vector.arguments[2]);
      } else if (vector.function == 0x004271C7U) {
        result = caocao::native::probe_map_rectangle_4271c7(
            vector.arguments[0], vector.arguments[1],
            vector.arguments[2], vector.arguments[3],
            vector.arguments[4], vector.arguments[5]);
      } else {
        throw std::runtime_error("unknown map query function");
      }
      std::cout << " result=" << hex16(result);
    }
    std::cout << '\n';
  }
  return 0;
}
