#include <caocao/native/game_record.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

constexpr std::size_t kRecordBytes = 0x3D10;

struct Vector {
  std::string case_name;
  std::uint32_t address{};
  std::uint32_t argument0{};
  std::uint32_t argument1{};
  std::array<std::uint8_t, kRecordBytes> initial{};
};

std::vector<std::string> split_tabs(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const std::size_t tab = line.find('\t', start);
    fields.push_back(line.substr(start, tab - start));
    if (tab == std::string::npos) return fields;
    start = tab + 1;
  }
}

std::uint32_t parse_number(const std::string& text) {
  std::size_t used = 0;
  const auto value = std::stoul(text, &used, 16);
  if (used != text.size()) throw 1;
  return static_cast<std::uint32_t>(value);
}

std::array<std::uint8_t, kRecordBytes> parse_initial(
    const std::string& text) {
  std::array<std::uint8_t, kRecordBytes> bytes{};
  std::size_t start = 0;
  while (start < text.size()) {
    const std::size_t comma = text.find(',', start);
    const std::string field = text.substr(start, comma - start);
    const std::size_t equals = field.find('=');
    if (equals == text.npos) throw 1;
    const std::uint32_t offset = parse_number(field.substr(0, equals));
    const std::uint32_t value = parse_number(field.substr(equals + 1));
    if (offset >= bytes.size()) throw 1;
    bytes[offset] = static_cast<std::uint8_t>(value);
    if (comma == text.npos) break;
    start = comma + 1;
  }
  return bytes;
}
std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw 1;
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const std::vector<std::string> fields = split_tabs(line);
    if (fields.size() != 6) throw 1;
    Vector vector;
    vector.case_name = fields[0];
    vector.address = parse_number(fields[1]);
    if (parse_number(fields[2]) > 2) throw 1;
    vector.argument0 = parse_number(fields[3]);
    vector.argument1 = parse_number(fields[4]);
    vector.initial = parse_initial(fields[5]);
    vectors.push_back(vector);
  }
  return vectors;
}
std::uint32_t crc32(const std::uint8_t* bytes, std::size_t size) {
  std::uint32_t crc = 0xFFFFFFFFU;
  for (std::size_t i = 0; i < size; ++i) {
    crc ^= bytes[i];
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^ (0xEDB88320U & (0U - (crc & 1U)));
    }
  }
  return ~crc;
}
constexpr int u8 = 1;
constexpr int u16 = 2;
constexpr int u32 = 3;
constexpr int pointer = 4;
struct Invocation {
  std::uint32_t value{};
  int kind{};
};
Invocation invoke(const Vector& v, std::uint8_t* r) {
  using namespace caocao::native;
  switch (v.address) {
  case 0x4065A0: return {static_cast<std::uint32_t>(copy_record_prefix(r, r + v.argument0) - r), pointer};
  case 0x408BE3: return {static_cast<std::uint32_t>(decode_unit_record(
      r, static_cast<std::uint16_t>(v.argument0), r + 0x100,
      static_cast<std::int32_t>(v.argument1)) - r), pointer};
  case 0x40CC65: return {static_cast<std::uint32_t>(
      decode_serialized_unit_record(r, r + v.argument0) - r), pointer};
  case 0x40CF6A: return {static_cast<std::uint32_t>(
      encode_serialized_unit_record(r, r + v.argument0) - r), pointer};
  case 0x40C537: return {static_cast<std::uint32_t>(
      parse_record_header(r, nullptr, r + v.argument0) - r), pointer};
  case 0x40C674: return {scaled_state_value(
      r, nullptr, v.argument0), u8};
  case 0x40C812: return {static_cast<std::uint32_t>(
      state_value_minus_18(r, nullptr)), u32};
  case 0x40CB81:
    initialize_action_record(r);
    return {0, u32};
  case 0x40C7A9: return {unit_condition_value(r, v.argument0), u32};
  case 0x40D51B: return {unit_action_icon_main(
      r, r + 0x2000, v.argument0), u8};
  case 0x40DA45: return {adjust_record_key_or_condition(
      r, r + 0x2000, v.argument0), u8};
  case 0x4065D0: return {record_byte_2c(r), u8};
  case 0x4065F0: return {record_triple_2e(r, v.argument0), u8};
  case 0x406610: return {record_byte_2b(r), u8};
  case 0x406630: return {record_word_3d06(r), u16};
  case 0x406650: return {record_byte_2d(r), u8};
  case 0x406670: set_record_byte_0f(r, v.argument0); return {0, u32};
  case 0x406690: clear_record_bits_0d(r, v.argument0); return {0, u32};
  case 0x4066C0: set_record_bits_1e(r, v.argument0); return {0, u32};
  case 0x4066E0: return {test_record_bits_1e(r, v.argument0), u8};
  case 0x406710: return {record_byte_04_is_below_23(r) ? 1U : 0U, u32};
  case 0x406730: increment_record_byte_05_mod8(r); return {0, u32};
  case 0x406783: return {clear_record_selector_bits(v.argument0), u32};
  case 0x409500: return {record_word_mask_0fff(r), u16};
  case 0x409520: return {record_byte_14(r), u8};
  case 0x409540: return {record_byte_11(r), u8};
  case 0x409560: return {record_byte_06(r), u8};
  case 0x409580: return {record_indexed_byte_11(r, static_cast<std::int32_t>(v.argument0)), u8};
  case 0x4095A0: return {record_indexed_byte_02(r, static_cast<std::int32_t>(v.argument0)), u8};
  case 0x4095C0: return {record_indexed_byte_09(r, static_cast<std::int32_t>(v.argument0)), u8};
  case 0x4095E0: return {record_triple_2f(r, v.argument0), u8};
  case 0x409600: return {record_byte_18(r), u8};
  case 0x409620: set_record_triple_2f(r, v.argument0, v.argument1); return {0, u32};
  case 0x409650: set_record_triple_30(r, v.argument0, v.argument1); return {0, u32};
  case 0x409680: return {record_triple_30(r, v.argument0), u8};
  case 0x418C20: return {configuration_constant_zero(), u32};
  case 0x418C30: return {configuration_byte_12(r), u8};
  case 0x418C50: set_configuration_byte_02(r, v.argument0); return {0, u32};
  case 0x418C70: set_configuration_byte_06(r, v.argument0); return {0, u32};
  case 0x418C90: return {configuration_byte_0c(r), u8};
  case 0x418CB0: set_configuration_word_20(r, v.argument0); return {0, u32};
  case 0x418CD0: return {static_cast<std::uint32_t>(set_configuration_pair(r, v.argument0, v.argument1) - r), pointer};
  case 0x418D00: set_configuration_byte_12(r, v.argument0); return {0, u32};
  case 0x418D20: set_configuration_byte_04(r, v.argument0); return {0, u32};
  case 0x418D40: set_configuration_byte_11(r, v.argument0); return {0, u32};
  case 0x418D60: set_configuration_byte_07(r, v.argument0); return {0, u32};
  case 0x418D80: return {configuration_byte_2a(r), u8};
  case 0x418DA0: clear_configuration_bits_1e(r, v.argument0); return {0, u32};
  case 0x418DD0: return {static_cast<std::uint32_t>(configuration_nested_record(r, v.argument0) - r), pointer};
  case 0x418DF0: set_configuration_byte_3d0e(r, v.argument0); return {0, u32};
  default: throw 1;
  }
}
}  // namespace
int main(int argc, char** argv) {
  if (argc != 2 && argc != 4) return 2;
  std::vector<Vector> vectors = load_vectors(argv[1]);
  if (argc == 4) {
    if (std::string(argv[2]) != "--address") return 2;
    const std::uint32_t address = static_cast<std::uint32_t>(
        std::strtoul(argv[3], nullptr, 0));
    std::vector<Vector> filtered;
    for (const Vector& vector : vectors) {
      if (vector.address == address) filtered.push_back(vector);
    }
    if (filtered.empty()) return 3;
    vectors = filtered;
  }
  for (Vector vector : vectors) {
    const Invocation result = invoke(vector, vector.initial.data());
    const std::uint32_t digest = crc32(vector.initial.data(), vector.initial.size());
    std::cout << vector.case_name << '\t' << std::hex << std::setfill('0');
    std::cout << std::setw(8) << vector.address << '\t' << result.kind;
    std::cout << '\t' << std::setw(8) << result.value;
    std::cout << '\t' << std::setw(8) << digest << '\n';
  }
  return 0;
}
