#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/status_records.hpp>

#include <array>
#include <cstdint>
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
  std::uint16_t match_index;
  std::uint16_t inactive_index;
  std::uint16_t active_value;
  std::uint16_t record_state;
  std::uint16_t x;
  std::uint16_t y;
  std::uint16_t first_value;
  std::uint16_t second_value;
  std::uint16_t selected_word;
  std::uint16_t table_encoded;
  std::uint8_t table_byte;
};

std::uint32_t render_calls = 0U;

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 0));
}

std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex;
  output << std::setfill('0');
  output << std::setw(8);
  output << value;
  return output.str();
}

std::uint32_t __cdecl render_status_map() noexcept {
  ++render_calls;
  return 0U;
}

void seed_record(std::uint16_t index, std::uint16_t identifier,
                 std::uint16_t active, std::uint16_t state,
                 std::uint16_t x, std::uint16_t y) {
  if (index >= 0x80U) return;
  const auto base = 0x0049cf68U + static_cast<std::uint32_t>(index) * 0x40U;
  set_differential_game_status_word(base + 0x28U, active);
  set_differential_game_status_word(base + 0x3aU, identifier);
  set_differential_game_status_word(base + 0x2eU, state);
  set_differential_game_status_word(base + 0x1eU, x);
  set_differential_game_status_word(base + 0x20U, y);
}

std::uint32_t records_hash() {
  const auto snapshot = game_status_snapshot();
  std::uint32_t hash = 2166136261U;
  for (const auto value : snapshot.objects_49cf68) {
    hash ^= value;
    hash *= 16777619U;
  }
  return hash;
}

Vector parse_vector(const std::string& line) {
  std::array<std::string, 14> fields;
  std::size_t start = 0U;
  for (std::size_t index = 0; index < fields.size(); ++index) {
    const auto end = line.find('\t', start);
    fields[index] = line.substr(
        start, end == std::string::npos ? std::string::npos : end - start);
    start = end == std::string::npos ? line.size() : end + 1U;
  }
  return {fields[0], parse_hex(fields[1]),
          static_cast<std::uint16_t>(parse_hex(fields[2])),
          static_cast<std::uint16_t>(parse_hex(fields[3])),
          static_cast<std::uint16_t>(parse_hex(fields[4])),
          static_cast<std::uint16_t>(parse_hex(fields[5])),
          static_cast<std::uint16_t>(parse_hex(fields[6])),
          static_cast<std::uint16_t>(parse_hex(fields[7])),
          static_cast<std::uint16_t>(parse_hex(fields[8])),
          static_cast<std::uint16_t>(parse_hex(fields[9])),
          static_cast<std::uint16_t>(parse_hex(fields[10])),
          static_cast<std::uint16_t>(parse_hex(fields[11])),
          static_cast<std::uint16_t>(parse_hex(fields[12])),
          static_cast<std::uint8_t>(parse_hex(fields[13]))};
}

std::string run_vector(const Vector& vector) {
  seed_differential_game_status_state(0U, 0U);
  if (vector.function == 0x00428C1EU) {
    if (vector.match_index < 0x80U) {
      set_differential_game_status_word(
          0x0049cf68U + static_cast<std::uint32_t>(vector.match_index) *
              0x40U + 0x28U,
          vector.active_value);
    }
  } else {
    seed_record(vector.inactive_index, vector.identifier, 0x0001U,
                0U, 0U, 0U);
    seed_record(vector.match_index, vector.identifier, vector.active_value,
                vector.record_state, vector.x, vector.y);
  }
  set_selected_status_record_word_49cee4(
      vector.function == 0x00428C1EU ? 0x1234U : vector.selected_word);
  set_differential_byte_table_byte(
      vector.table_encoded, 1U, vector.table_byte);
  status_record_dependencies().render_status_map_428b05 =
      &render_status_map;
  render_calls = 0U;
  const auto pre_hash = records_hash();

  const std::uint16_t identifier[2] = {vector.identifier, 0U};
  std::uint32_t result = 0U;
  std::string return_kind = "value";
  if (vector.function == 0x0042896AU) {
    result = lookup_status_record_42896a(
        static_cast<std::int16_t>(vector.identifier));
  } else if (vector.function == 0x004289F8U) {
    const auto* pointer = status_record_coordinates_4289f8(identifier);
    return_kind = pointer == nullptr
                      ? "null"
                      : (pointer == status_record_coordinates_49ced8()
                             ? "coordinates"
                             : "other");
  } else if (vector.function == 0x00428A69U) {
    result = classify_status_record_428a69(identifier);
  } else if (vector.function == 0x00428B22U) {
    result = clear_status_record_428b22(
        static_cast<std::int16_t>(vector.identifier));
  } else if (vector.function == 0x00428B87U) {
    result = configure_status_record_428b87(
        static_cast<std::int16_t>(vector.identifier),
        static_cast<std::int16_t>(vector.first_value),
        static_cast<std::int16_t>(vector.second_value));
  } else if (vector.function == 0x00428C1EU) {
    result = initialize_status_record_428c1e(
        vector.identifier, vector.record_state, vector.x, vector.y,
        vector.first_value, vector.second_value, vector.selected_word,
        vector.inactive_index, vector.table_encoded,
        status_record_object_426aa8(vector.match_index));
  }

  const auto snapshot = game_status_snapshot();
  std::string output_line = "case=" + vector.name;
  output_line = output_line + " result=" + hex32(result);
  output_line = output_line + " return=" + return_kind;
  output_line = output_line + " records=" + hex32(records_hash());
  output_line = output_line + " pre=" + hex32(pre_hash);
  output_line = output_line + " x=" + hex32(snapshot.coordinate_x_49ced8);
  output_line = output_line + " y=" + hex32(snapshot.coordinate_y_49cedc);
  output_line = output_line + " selected=" +
      hex32(snapshot.selected_word_49cee4);
  output_line = output_line + " render=" + std::to_string(render_calls);
  return output_line;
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
