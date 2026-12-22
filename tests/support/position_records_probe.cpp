#include <caocao/native/game_status.hpp>
#include <caocao/native/status_records.hpp>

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

using namespace caocao::native;

struct RecordSeed {
  std::uint16_t index;
  std::uint16_t active;
  std::uint16_t x;
  std::uint16_t y;
};

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint16_t mode;
  std::vector<std::uint16_t> random_values;
  std::vector<std::uint16_t> validation_values;
  std::array<RecordSeed, 2> records;
};

std::vector<std::uint16_t> active_random_values;
std::vector<std::uint16_t> active_validation_values;
std::size_t random_count = 0U;
std::size_t validation_count = 0U;
bool callback_error = false;

std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0U;
  const auto value = std::stoull(text, &consumed, 0);
  if (consumed != text.size() || value > 0xffffffffULL) {
    throw std::runtime_error("invalid numeric field");
  }
  return static_cast<std::uint32_t>(value);
}

std::vector<std::uint16_t> parse_list(const std::string& text) {
  std::vector<std::uint16_t> result;
  if (text.empty() || text == "-") return result;
  std::size_t start = 0U;
  while (start <= text.size()) {
    const auto end = text.find('|', start);
    result.push_back(static_cast<std::uint16_t>(parse_hex(
        text.substr(start, end == std::string::npos
                               ? std::string::npos : end - start))));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return result;
}

std::uint32_t __cdecl render_status_map() noexcept {
  return 0U;
}

std::uint32_t __cdecl scripted_random(std::uint32_t limit) noexcept {
  if (limit != 100U || random_count >= active_random_values.size()) {
    callback_error = true;
    return 0U;
  }
  return active_random_values[random_count++];
}

std::uint16_t __cdecl scripted_validation(
    std::uint16_t* x, std::uint16_t* y, std::uint32_t width,
    std::uint32_t height, std::uint32_t direction) noexcept {
  if (x == nullptr || y == nullptr || width != 3U || height != 3U ||
      direction != 4U || validation_count >= active_validation_values.size()) {
    callback_error = true;
    return 0U;
  }
  return active_validation_values[validation_count++];
}

void seed_record(const RecordSeed& record) {
  if (record.index >= 0x80U) return;
  const auto base = 0x0049cf68U + static_cast<std::uint32_t>(record.index) *
      0x40U;
  set_differential_game_status_word(base + 0x28U, record.active);
  set_differential_game_status_word(base + 0x04U, record.x);
  set_differential_game_status_word(base + 0x06U, record.y);
}

std::string records_hash() {
  const auto snapshot = game_status_snapshot();
  std::uint32_t hash = 2166136261U;
  for (const auto value : snapshot.objects_game_status_snapshot) {
    hash ^= value;
    hash *= 16777619U;
  }
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << hash;
  return output.str();
}

std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

void run_vector(const Vector& vector) {
  seed_differential_game_status_state(0U, 0U);
  for (const auto& record : vector.records) seed_record(record);
  active_random_values = vector.random_values;
  active_validation_values = vector.validation_values;
  random_count = 0U;
  validation_count = 0U;
  callback_error = false;
  status_record_dependencies().render_status_map_status_record_dependencies =
      &render_status_map;
  status_record_dependencies().random_modulo = &scripted_random;
  status_record_dependencies().validate_map_footprint =
      &scripted_validation;

  std::uint16_t x = 0xffffU;
  std::uint16_t y = 0xffffU;
  if (vector.function != 0x00428DABU) {
    throw std::runtime_error("unsupported function");
  }
  choose_free_record_position(&x, &y, vector.mode);
  std::cout << "case=" << vector.name << " result=00000000"
            << " x=" << hex32(x) << " y=" << hex32(y)
            << " rng=" << random_count
            << " validation=" << validation_count
            << " callbacks=" << (callback_error ? 1 : 0)
            << " records=" << records_hash() << '\n';
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 3;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 13> fields;
    std::size_t start = 0U;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto end = line.find('\t', start);
      fields[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      start = end == std::string::npos ? line.size() : end + 1U;
    }
    const Vector vector{
        fields[0], parse_hex(fields[1]),
        static_cast<std::uint16_t>(parse_hex(fields[2])),
        parse_list(fields[3]), parse_list(fields[4]),
        {{{static_cast<std::uint16_t>(parse_hex(fields[5])),
           static_cast<std::uint16_t>(parse_hex(fields[6])),
           static_cast<std::uint16_t>(parse_hex(fields[7])),
           static_cast<std::uint16_t>(parse_hex(fields[8]))},
          {static_cast<std::uint16_t>(parse_hex(fields[9])),
           static_cast<std::uint16_t>(parse_hex(fields[10])),
           static_cast<std::uint16_t>(parse_hex(fields[11])),
           static_cast<std::uint16_t>(parse_hex(fields[12]))}}}};
    run_vector(vector);
  }
  reset_status_record_dependencies();
  return 0;
}
