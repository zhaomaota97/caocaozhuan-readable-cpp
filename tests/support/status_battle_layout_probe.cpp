#include <caocao/native/status_battle_layout.hpp>

#include <caocao/native/selector_lifecycle.hpp>

#include <array>
#include <cstdint>
#include <cstring>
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
  std::uint16_t mode;
  std::uint16_t levels;
  std::uint16_t rows;
  std::uint16_t columns;
  std::uint16_t tile_pattern;
  std::uint16_t create_pattern;
};

struct Runtime {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 0x2040> records{};
  std::uint16_t create_calls = 0U;
  std::string trace;
};

Runtime runtime;

std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size() || value > 0xffffffffULL) {
    throw std::runtime_error("bad hex value");
  }
  return static_cast<std::uint32_t>(value);
}

std::vector<std::string> split_row(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (start <= line.size()) {
    const auto end = line.find('\t', start);
    fields.push_back(line.substr(
        start, end == std::string::npos ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return fields;
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("vector file missing");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto field = split_row(line);
    if (field.size() != 7) throw std::runtime_error("bad vector row");
    vectors.push_back({
        field[0],
        static_cast<std::uint16_t>(parse_hex(field[1])),
        static_cast<std::uint16_t>(parse_hex(field[2])),
        static_cast<std::uint16_t>(parse_hex(field[3])),
        static_cast<std::uint16_t>(parse_hex(field[4])),
        static_cast<std::uint16_t>(parse_hex(field[5])),
        static_cast<std::uint16_t>(parse_hex(field[6]))});
  }
  return vectors;
}

std::string hex(std::uint32_t value, int width) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(width) << value;
  return stream.str();
}

void event(const std::string& text) {
  if (!runtime.trace.empty()) runtime.trace.push_back('/');
  runtime.trace += text;
}

std::uint32_t checksum(const void* data, std::size_t size) {
  const auto* bytes = static_cast<const std::uint8_t*>(data);
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= bytes[index];
    hash *= 16777619U;
  }
  return hash;
}

std::uint16_t read_word(const void* object, std::size_t offset) {
  std::uint16_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void write_word(void* object, std::size_t offset, std::uint16_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::string pointer_label(const void* object) {
  const auto* pointer = static_cast<const std::uint8_t*>(object);
  const auto* table = caocao::native::selector_entries();
  if (pointer >= table && pointer < table + 0x70U) {
    return "t" + hex(static_cast<std::uint32_t>(pointer - table), 2);
  }
  if (pointer >= runtime.records.data() &&
      pointer < runtime.records.data() + runtime.records.size()) {
    return "r" + hex(static_cast<std::uint32_t>(
                         pointer - runtime.records.data()), 4);
  }
  return "x" + hex(static_cast<std::uint32_t>(
                       reinterpret_cast<std::uintptr_t>(pointer)), 8);
}

std::uint16_t tile_value_for(
    const Vector& vector, std::uint16_t column, std::uint16_t row,
    std::uint16_t layer) {
  static constexpr std::uint16_t kCodes[] = {
      0xF100U, 0xF200U, 0xF300U, 0xF400U, 0xF500U, 0xF600U, 0xF700U,
      0xF800U, 0xF900U, 0xF000U, 0xFA00U};
  switch (vector.tile_pattern) {
    case 0U: return 0xF100U;
    case 1U: return 0xF900U;
    case 2U:
      return kCodes[(column * 3U + row * 5U + layer * 7U) %
                    (sizeof(kCodes) / sizeof(kCodes[0]))];
    case 3U:
      return static_cast<std::uint16_t>(
          0xF100U + ((column + row * 2U + layer * 3U) & 7U) * 0x100U);
    case 4U:
      return static_cast<std::uint16_t>(
          0xF000U + ((column + row * 2U + layer * 3U) & 1U) * 0xA00U);
    case 5U: return 0xF3FFU;
    default: return 0xFFFFU;
  }
}

void __cdecl fill_bytes(
    std::uint8_t* output, std::uint32_t count,
    std::uint8_t value) noexcept {
  event("fill:" + pointer_label(output) + ":" + hex(count, 4) + ":" +
        hex(value, 2));
  std::memset(output, value, count);
}

std::uint16_t __cdecl read_map_word(std::uint32_t offset) noexcept {
  std::uint16_t value = 0U;
  if (offset == 6U) value = runtime.vector->levels;
  else if (offset == 4U) value = runtime.vector->rows;
  else if (offset == 2U) value = runtime.vector->columns;
  else value = static_cast<std::uint16_t>(offset * 17U + 3U);
  event("mapword:" + hex(offset, 2) + ":" + hex(value, 4));
  return value;
}

std::uint16_t __cdecl map_tile_value(
    std::uint16_t column, std::uint16_t row,
    std::uint16_t layer) noexcept {
  const auto value = tile_value_for(*runtime.vector, column, row, layer);
  event("tile:" + hex(column, 2) + ":" + hex(row, 2) + ":" +
        hex(layer, 2) + ":" + hex(value, 4));
  return value;
}

void* __cdecl create_record(
    std::uint16_t identifier, std::uint16_t type) noexcept {
  const auto call = runtime.create_calls++;
  void* record = runtime.records.data() +
      static_cast<std::size_t>(call % 0x80U) * 0x40U;
  if (runtime.vector->create_pattern == 1U ||
      (runtime.vector->create_pattern == 2U && call == 1U)) {
    record = runtime.records.data() + 0x80U * 0x40U;
  }
  event("create:" + hex(identifier, 4) + ":" + hex(type, 2) + ":" +
        pointer_label(record));
  return record;
}

void* __cdecl record_at(std::uint16_t index) noexcept {
  auto* const record = runtime.records.data() +
      static_cast<std::size_t>(index) * 0x40U;
  event("record:" + hex(index, 2) + ":" + pointer_label(record));
  return record;
}

std::uint32_t __cdecl initialize_record(
    std::uint16_t identifier, std::uint16_t column, std::uint16_t row,
    std::uint16_t layer, std::uint16_t field_0a,
    std::uint16_t field_0c, std::uint16_t field_0e,
    std::uint16_t field_2e, std::uint16_t template_index,
    void* record) noexcept {
  event("init:" + hex(identifier, 4) + ":" + hex(column, 2) + ":" +
        hex(row, 2) + ":" + hex(layer, 2) + ":" + hex(field_0a, 2) +
        ":" + hex(field_0c, 2) + ":" + hex(field_0e, 2) + ":" +
        hex(field_2e, 2) + ":" + hex(template_index, 2) + ":" +
        pointer_label(record));
  return 0x77U;
}

void __cdecl transform_coordinates(
    std::uint16_t* first, std::uint16_t* second,
    std::uint16_t argument) noexcept {
  const auto original_first = *first;
  const auto original_second = *second;
  *first = static_cast<std::uint16_t>(
      original_first * 3U + original_second + argument);
  *second = static_cast<std::uint16_t>(
      original_first + original_second * 2U - argument);
  event("transform:" + hex(original_first, 4) + ":" +
        hex(original_second, 4) + ":" + hex(argument, 2) + ":" +
        hex(*first, 4) + ":" + hex(*second, 4));
}

void __fastcall set_word_bits(
    void* object, void*, std::uint32_t value,
    std::uint32_t mask) noexcept {
  const auto original = read_word(object, 0U);
  const auto updated = static_cast<std::uint16_t>(
      (original & ~mask) | (value & mask));
  write_word(object, 0U, updated);
  event("bits:" + pointer_label(object) + ":" + hex(value, 4) + ":" +
        hex(mask, 4));
}

void store_word(
    const char* name, void* object, std::size_t offset,
    std::uint32_t value) noexcept {
  const auto normalized = static_cast<std::uint16_t>(value & 0xFFFFU);
  write_word(object, offset, normalized);
  event(std::string(name) + ":" + pointer_label(object) + ":" +
        hex(normalized, 4));
}

void __fastcall store_status_battle_layout_dependencies_slot_1(
    void* object, void*, std::uint32_t value) noexcept {
  store_word("2ac50", object, 0x02U, value);
}
void __fastcall store_status_battle_layout_dependencies_slot_2(
    void* object, void*, std::uint32_t value) noexcept {
  store_word("2ad90", object, 0x04U, value);
}
void __fastcall store_status_battle_layout_dependencies_slot_3(
    void* object, void*, std::uint32_t value) noexcept {
  store_word("2adb0", object, 0x06U, value);
}
void __fastcall store_status_battle_layout_dependencies_slot_4(
    void* object, void*, std::uint32_t value) noexcept {
  store_word("2aa40", object, 0x08U, value);
}
void __fastcall store_status_battle_layout_dependencies_slot_5(
    void* object, void*, std::uint32_t value) noexcept {
  store_word("2acd0", object, 0x0AU, value);
}
void __fastcall store_status_battle_layout_dependencies_slot_6(
    void* object, void*, std::uint32_t value) noexcept {
  store_word("2aa60", object, 0x0CU, value);
}

std::uint16_t __fastcall read_word_status_battle_layout_dependencies(
    void* object, void*) noexcept {
  const auto value = read_word(object, 0U);
  event("read:" + pointer_label(object) + ":" + hex(value, 4));
  return value;
}

void run_case(const Vector& vector) {
  using namespace caocao::native;
  runtime = {};
  runtime.vector = &vector;
  for (std::size_t index = 0; index < runtime.records.size(); ++index) {
    runtime.records[index] = static_cast<std::uint8_t>(index * 13U + 9U);
  }
  auto* const table = selector_entries();
  for (std::size_t index = 0; index < 0x70U; ++index) {
    table[index] = static_cast<std::uint8_t>(index * 17U + 5U);
  }

  reset_status_battle_layout_dependencies();
  auto& hooks = status_battle_layout_dependencies();
  hooks.fill_bytes_status_battle_layout_dependencies = &fill_bytes;
  hooks.read_map_word = &read_map_word;
  hooks.map_tile_value = &map_tile_value;
  hooks.create_record = &create_record;
  hooks.record_at = &record_at;
  hooks.initialize_record = &initialize_record;
  hooks.transform_coordinates = &transform_coordinates;
  hooks.set_word_bits = &set_word_bits;
  hooks.store_status_battle_layout_dependencies_slot_1 = &store_status_battle_layout_dependencies_slot_1;
  hooks.store_status_battle_layout_dependencies_slot_2 = &store_status_battle_layout_dependencies_slot_2;
  hooks.store_status_battle_layout_dependencies_slot_3 = &store_status_battle_layout_dependencies_slot_3;
  hooks.store_status_battle_layout_dependencies_slot_4 = &store_status_battle_layout_dependencies_slot_4;
  hooks.store_status_battle_layout_dependencies_slot_5 = &store_status_battle_layout_dependencies_slot_5;
  hooks.store_status_battle_layout_dependencies_slot_6 = &store_status_battle_layout_dependencies_slot_6;
  hooks.read_word_status_battle_layout_dependencies = &read_word_status_battle_layout_dependencies;

  switch_status_mode(vector.mode);

  std::cout << "case=" << vector.name
            << " table=" << hex(checksum(table, 0x70U), 8)
            << " records=" << hex(checksum(runtime.records.data(),
                                           runtime.records.size()), 8)
            << " trace=" << runtime.trace << static_cast<char>(10);
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector : load_vectors(argv[1])) run_case(vector);
  } catch (const std::exception& error) {
    std::cerr << error.what() << static_cast<char>(10);
    return 1;
  }
  return 0;
}
