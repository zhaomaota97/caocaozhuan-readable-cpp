#include <caocao/native/game_status.hpp>
#include <caocao/native/status_occupancy.hpp>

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
  std::uint16_t x;
  std::uint16_t y;
  std::uint16_t width;
  std::uint16_t height;
  std::uint16_t base;
  std::uint16_t valid_mask;
  std::array<std::uint16_t, 4> costs;
  std::uint16_t initial;
  std::uint16_t columns;
};

std::array<std::uint16_t, 256> cost_table{};
std::uint16_t current_mask = 0U;
std::uint16_t current_columns = 0U;
std::string trace;

std::uint16_t parse_hex(const std::string& value) {
  return static_cast<std::uint16_t>(
      std::stoul(value, nullptr, 16));
}

std::string hex4(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(4) << (value & 0xffffU);
  return output.str();
}

void append(const std::string& text) {
  trace += text;
  trace += ';';
}

std::uint32_t __fastcall query_container(
    void*, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  append("query=" + hex4(offset) + ":" + hex4(first) + ":" +
         hex4(count));
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      cost_table.data()));
}

std::uint16_t __cdecl read_map_word(std::uint32_t offset) noexcept {
  append("word=" + hex4(offset));
  return current_columns;
}

std::uint16_t __cdecl validate(
    std::uint16_t* x, std::uint16_t* y, std::uint32_t width,
    std::uint32_t height, std::uint32_t direction) noexcept {
  append("validate=" + hex4(*x) + ":" + hex4(*y) + ":" +
         hex4(width) + ":" + hex4(height) + ":" + hex4(direction));
  *x = static_cast<std::uint16_t>(direction + 1U);
  *y = 1U;
  return ((current_mask >> direction) & 1U) != 0U ? 0U : 0xffffU;
}

std::string run(const Vector& vector) {
  cost_table.fill(0U);
  cost_table[static_cast<std::size_t>(vector.y) * vector.columns +
             vector.x] = vector.initial;
  current_mask = vector.valid_mask;
  current_columns = vector.columns;
  trace.clear();
  auto& dependencies =
      caocao::native::status_occupancy_dependencies();
  dependencies.query_container_47fa40 = &query_container;
  dependencies.read_map_word_426bb6 = &read_map_word;
  dependencies.validate_footprint_42830a = &validate;
  caocao::native::set_status_direction_word_498058(vector.base);
  for (std::uint16_t direction = 0U; direction < 4U; ++direction) {
    cost_table[static_cast<std::size_t>(vector.columns) + direction + 1U] =
        vector.costs[direction];
  }
  const auto result = caocao::native::select_status_direction_42836e(
      vector.x, vector.y, vector.width, vector.height);
  caocao::native::reset_status_occupancy_dependencies();
  return "name=" + vector.name + " result=" + hex4(result) + " " + trace;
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
    std::array<std::string, 13> fields;
    std::size_t start = 0U;
    for (std::size_t index = 0U; index < fields.size(); ++index) {
      const auto end = line.find('\t', start);
      fields[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      start = end == std::string::npos ? line.size() : end + 1U;
    }
    std::cout << run({fields[0],
                      parse_hex(fields[1]), parse_hex(fields[2]),
                      parse_hex(fields[3]), parse_hex(fields[4]),
                      parse_hex(fields[5]), parse_hex(fields[6]),
                      {parse_hex(fields[7]), parse_hex(fields[8]),
                       parse_hex(fields[9]), parse_hex(fields[10])},
                      parse_hex(fields[11]), parse_hex(fields[12])})
              << '\n';
  }
  return 0;
}
