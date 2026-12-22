#include <caocao/native/grid_tables.hpp>

#include <array>
#include <cstdint>
#include <cstring>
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

void print_words(const std::uint8_t* bytes, std::size_t word_count) {
  for (std::size_t index = 0; index < word_count; ++index) {
    std::uint16_t word = 0;
    std::memcpy(&word, bytes + index * sizeof(word), sizeof(word));
    std::cout << std::hex << std::nouppercase << std::setfill('0')
              << std::setw(4) << word;
  }
  std::cout << std::dec;
}

void print_state(const caocao::native::MapGridStateSnapshot& state) {
  const std::array<std::uint16_t, 13> words{
      state.value_map_grid_state_snapshot_slot_3,
      state.value_map_grid_state_snapshot_slot_4,
      state.value_map_grid_state_snapshot_slot_5,
      state.value_map_grid_state_snapshot_slot_6,
      state.value_map_grid_state_snapshot_slot_7,
      state.value_map_grid_state_snapshot_slot_1,
      state.value_map_grid_state_snapshot_slot_2,
      state.value_map_grid_state_snapshot_slot_8,
      state.value_map_grid_state_snapshot_slot_9,
      static_cast<std::uint16_t>(state.pointer_word_offset_map_grid_state_snapshot_slot_1),
      static_cast<std::uint16_t>(state.pointer_word_offset_map_grid_state_snapshot_slot_2),
      static_cast<std::uint16_t>(state.pointer_word_offset_map_grid_state_snapshot_slot_3),
      static_cast<std::uint16_t>(state.pointer_word_offset_map_grid_state_snapshot_slot_4)};
  for (const auto word : words) {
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
      caocao::native::initialize_map_grid();
      print_grid(caocao::native::map_grid_snapshot());
    } else if (vector.function == 0x00427789U) {
      for (std::size_t index = 0;
           index < caocao::native::kMapGridWords; ++index) {
        caocao::native::set_differential_map_grid_flag_word(
            index, static_cast<std::uint16_t>(index * 13U + 7U));
      }
      caocao::native::or_map_grid_rectangle(
          vector.argument0, vector.argument1, vector.argument2,
          vector.argument3, vector.argument4);
      print_grid(caocao::native::map_grid_flags_snapshot());
    } else if (vector.function == 0x004297caU) {
      for (std::size_t index = 0;
           index < caocao::native::kMapGridWords; ++index) {
        caocao::native::set_differential_map_grid_flag_word(
            index, static_cast<std::uint16_t>(index * 13U + 7U));
      }
      for (std::size_t offset = 0;
           offset < caocao::native::kMapGridStorageBytes; ++offset) {
        caocao::native::set_differential_map_grid_storage_byte(
            offset, static_cast<std::uint8_t>(offset * 29U + 11U));
      }
      caocao::native::set_differential_map_grid_state_word(
          0x00498050U, 0x1111U);
      caocao::native::set_differential_map_grid_state_word(
          0x00498054U, 0x2222U);
      caocao::native::set_differential_map_grid_state_word(
          0x0049CEF0U, 0x3333U);
      caocao::native::set_differential_map_grid_state_word(
          0x0049CEB0U, 0x4444U);
      caocao::native::set_differential_map_grid_state_word(
          0x0049CEB2U, 0x5555U);
      caocao::native::set_differential_map_grid_state_word(
          0x0049CEB4U, 0x6666U);
      caocao::native::set_differential_map_grid_state_word(
          0x0049CEB6U, 0x7777U);
      caocao::native::set_differential_map_grid_state_word(
          0x0049CEB8U, 0x8888U);
      caocao::native::set_differential_map_grid_state_word(
          0x0049CEBAU, 0x9999U);
      caocao::native::set_differential_map_grid_pointer_offset(0x20U);
      caocao::native::reset_map_grid_state();
      const auto state = caocao::native::map_grid_state_snapshot();
      print_grid(state.flags);
      std::cout << " storage=";
      print_words(state.storage.data(), state.storage.size() / 2U);
      std::cout << " state=";
      print_state(state);
    } else {
      throw std::runtime_error("unknown grid function");
    }
    std::cout << '\n';
  }
  return 0;
}
