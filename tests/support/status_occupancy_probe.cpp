#include <caocao/native/game_status.hpp>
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
  std::uint16_t x;
  std::uint16_t y;
  std::uint16_t width;
  std::uint16_t height;
  std::uint32_t check;
  std::uint32_t probe_mode;
  std::uint32_t active_mode;
  std::uint32_t position_mode;
  std::uint16_t selected;
  std::uint16_t cursor;
};

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

void store_u16(std::uint8_t* object, std::size_t offset,
               std::uint16_t value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

std::string trace;
std::uint32_t probe_mode = 0;

std::uint16_t __cdecl probe_map(
    std::uint32_t x, std::uint32_t y, std::uint32_t layer,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t layers) noexcept {
  std::ostringstream output;
  output << std::hex << std::setfill('0')
         << "probe=" << std::setw(4) << (x & 0xffffU)
         << ':' << std::setw(4) << (y & 0xffffU)
         << ':' << std::setw(4) << (layer & 0xffffU)
         << ':' << std::setw(4) << (width & 0xffffU)
         << ':' << std::setw(4) << (height & 0xffffU)
         << ':' << std::setw(4) << (layers & 0xffffU);
  trace = output.str();
  if (probe_mode == 1U) return 1U;
  if (probe_mode == 2U &&
      (x & 0xffffU) == 0x15U && (y & 0xffffU) == 0x16U &&
      (layer & 0xffffU) == 0U && (width & 0xffffU) == 4U &&
      (height & 0xffffU) == 5U && (layers & 0xffffU) == 1U) {
    return 0U;
  }
  return probe_mode == 2U ? 0xffffU : 0U;
}

bool active(const Vector& vector, std::size_t index) {
  if (vector.active_mode == 1U) return true;
  if (vector.active_mode == 2U) return index == 0U;
  return false;
}

void position(const Vector& vector, std::size_t index,
              std::uint16_t& x, std::uint16_t& y) {
  if (vector.position_mode == 0U) {
    x = 20U;
    y = 20U;
    return;
  }
  if (index != 0U) {
    x = 50U;
    y = 50U;
    return;
  }
  x = vector.position_mode == 3U ? 7U : 20U;
  if (vector.position_mode == 4U) x = 91U;
  y = 20U;
}

std::string run(const Vector& vector) {
  auto& dependencies = caocao::native::status_occupancy_dependencies();
  probe_mode = vector.probe_mode;
  trace.clear();
  dependencies.probe_map_rectangle_4271c7 = &probe_map;

  auto* bytes = static_cast<std::uint8_t*>(
      caocao::native::status_record_object_426aa8(0U));
  for (std::size_t index = 0; index < 0x80U; ++index) {
    auto* record = bytes + index * 0x40U;
    store_u16(record, 0x28, active(vector, index) ? 0x8000U : 0U);
    std::uint16_t x = 0U;
    std::uint16_t y = 0U;
    position(vector, index, x, y);
    store_u16(record, 0x04, x);
    store_u16(record, 0x06, y);
  }
  caocao::native::set_selected_status_record_word_49cee4(vector.selected);
  caocao::native::set_status_record_cursor_498078(vector.cursor);

  const auto result = caocao::native::check_status_occupancy_4295a6(
      vector.x, vector.y, vector.width, vector.height, vector.check);
  caocao::native::reset_status_occupancy_dependencies();
  std::ostringstream output;
  output << "name=" << vector.name << " result="
         << std::hex << std::setfill('0') << std::setw(4) << result
         << ' ' << trace;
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
    std::array<std::string, 11> fields;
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
                      parse_hex(fields[5]), parse_hex(fields[6]),
                      parse_hex(fields[7]), parse_hex(fields[8]),
                      static_cast<std::uint16_t>(parse_hex(fields[9])),
                      static_cast<std::uint16_t>(parse_hex(fields[10]))})
              << '\n';
  }
  return 0;
}
