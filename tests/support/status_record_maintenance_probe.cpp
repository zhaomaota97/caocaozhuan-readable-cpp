#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/status_records.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

constexpr std::size_t kRecordBytes = 0x40U;
constexpr std::size_t kRecordCount = 0x80U;

struct Vector {
  std::string name;
  std::uint32_t variant;
  std::uint32_t active_mode;
  std::uint32_t state_mode;
  std::uint32_t process_mode;
  std::uint32_t mask;
};

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

void store_u16(std::uint8_t* record, std::size_t offset,
               std::uint16_t value) {
  std::memcpy(record + offset, &value, sizeof(value));
}

bool is_active(const Vector& vector, std::size_t index) {
  switch (vector.active_mode) {
    case 1: return true;
    case 2: return (index & 1U) == 0U;
    case 3: return index == 0U || index + 1U == kRecordCount;
    case 4:
      return ((index * 37U + vector.variant) & 3U) == 0U;
    default: return false;
  }
}

std::uint16_t record_state(const Vector& vector, std::size_t index) {
  switch (vector.state_mode) {
    case 1: return (index & 1U) == 0U ? 2U : 3U;
    case 2: return 3U;
    case 3:
      return ((index * 19U + vector.variant) & 1U) == 0U ? 2U : 3U;
    default: return 2U;
  }
}

bool finishes_stream(const Vector& vector, std::size_t index) {
  if (vector.process_mode == 1U) return true;
  if (vector.process_mode == 2U) return (index & 1U) != 0U;
  return false;
}

std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t size) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= bytes[index];
    hash *= 16777619U;
  }
  return hash;
}

std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

std::string run(const Vector& vector) {
  auto* bytes = static_cast<std::uint8_t*>(
      caocao::native::status_record_object(0U));
  for (std::size_t record_index = 0; record_index < kRecordCount;
       ++record_index) {
    auto* record = bytes + record_index * kRecordBytes;
    for (std::size_t offset = 0; offset < kRecordBytes; ++offset) {
      record[offset] = static_cast<std::uint8_t>(
          vector.variant + record_index * 17U + offset * 13U);
    }
    const auto state = record_state(vector, record_index);
    store_u16(record, 0x28,
              is_active(vector, record_index) ? 0x8000U : 0U);
    store_u16(record, 0x30, state);
    if (state == 2U) {
      if (finishes_stream(vector, record_index)) {
        store_u16(record, 0x00, 0U);
        store_u16(record, 0x02, 0U);
        store_u16(record, 0x3c, 0xffffU);
      } else {
        store_u16(record, 0x00, 5U);
        store_u16(record, 0x02, 2U);
        store_u16(record, 0x3c,
                  static_cast<std::uint16_t>(record_index));
      }
    }
  }

  caocao::native::set_differential_global_value(0x00498070U, vector.mask);
  caocao::native::maintain_status_records();
  const auto mask = caocao::native::global_state_snapshot().value_global_state_snapshot_slot_27;
  std::ostringstream output;
  output << "name=" << vector.name
         << " records=" << hex32(fnv1a(bytes, kRecordCount * kRecordBytes))
         << " mask=" << hex32(mask);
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
    std::array<std::string, 6> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto end = line.find('\t', start);
      fields[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      start = end == std::string::npos ? line.size() : end + 1U;
    }
    std::cout << run({fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
                      parse_hex(fields[3]), parse_hex(fields[4]),
                      parse_hex(fields[5])})
              << '\n';
  }
  return 0;
}
