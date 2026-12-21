#pragma once

#include <caocao/native/status_records.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace status_record_stream_test_support {

struct Vector {
  std::string name;
  std::uint16_t current = 0;
  std::uint16_t index = 0;
  std::uint16_t stream_id = 0;
  std::uint16_t stream_offset = 0;
  std::uint16_t state = 0;
  std::vector<std::uint8_t> commands;
  std::vector<std::uint8_t> sizes;
  std::string expected_kind;
};

struct Context {
  const Vector* vector = nullptr;
  std::size_t sequence = 0;
  std::string events;
  std::array<std::uint8_t, 1> stream{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty()
             ? 0U
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& value) {
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index + 1U < value.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(
        parse_hex(value.substr(index, 2U))));
  }
  return result;
}

inline std::vector<std::string> split(const std::string& value, char delimiter) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (start <= value.size()) {
    const auto end = value.find(delimiter, start);
    fields.push_back(value.substr(start, end == std::string::npos
                                             ? std::string::npos
                                             : end - start));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return fields;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto columns = split(line, '\t');
    if (columns.size() != 9U) return {};
    vectors.push_back({
        columns[0],
        static_cast<std::uint16_t>(parse_hex(columns[1])),
        static_cast<std::uint16_t>(parse_hex(columns[2])),
        static_cast<std::uint16_t>(parse_hex(columns[3])),
        static_cast<std::uint16_t>(parse_hex(columns[4])),
        static_cast<std::uint16_t>(parse_hex(columns[5])),
        parse_bytes(columns[6]),
        parse_bytes(columns[7]),
        columns[8],
    });
  }
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t digest(const std::uint8_t* bytes, std::size_t size) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= bytes[index];
    hash *= 16777619U;
  }
  return hash;
}

inline std::uint32_t __cdecl scripted_container(
    void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  context().events += "container:" + std::to_string(offset) + ":" +
      std::to_string(first) + ":" + std::to_string(count) + ";";
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      context().stream.data()));
}

inline std::uint8_t __cdecl scripted_read(
    const std::uint8_t*, std::uint16_t* size) noexcept {
  const auto& vector = *context().vector;
  const auto sequence = context().sequence;
  if (sequence >= vector.commands.size()) return 0xefU;
  const auto command = vector.commands[sequence];
  const auto entry_size = sequence < vector.sizes.size()
      ? vector.sizes[sequence] : 0U;
  *size = static_cast<std::uint16_t>(entry_size);
  context().events += "read:" + std::to_string(command) + ":" +
      std::to_string(entry_size) + ";";
  return command;
}

inline std::uintptr_t __cdecl scripted_advance(
    const std::uint8_t* stream) noexcept {
  ++context().sequence;
  context().events += "advance;";
  return reinterpret_cast<std::uintptr_t>(stream);
}

inline bool __fastcall scripted_step(
    void*, void*, std::uint16_t direction) noexcept {
  context().events += "step:" + std::to_string(direction) + ";";
  return true;
}

inline std::string return_kind(std::uint32_t value, const void* record) {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  if ((value & 0xffffU) == 0U &&
      (value >> 16U) == ((address >> 16U) & 0xffffU)) {
    return "index";
  }
  if (value == 0xffffU) return "ffff";
  if (value == 0U) return "zero";
  return "other-" + hex32(value);
}

inline std::string run(const Vector& vector) {
  context() = Context{};
  context().vector = &vector;
  auto& dependencies = caocao::native::status_record_dependencies();
  dependencies.container_extent_47fa40 = &scripted_container;
  dependencies.read_stream_byte_427f04 = &scripted_read;
  dependencies.advance_stream_byte_427f2e = &scripted_advance;
  dependencies.advance_status_record_42a4f5 = &scripted_step;

  std::array<std::uint8_t, 0x40> record{};
  for (std::size_t index = 0; index < record.size(); ++index) {
    record[index] = static_cast<std::uint8_t>(0x31U + index * 7U);
  }
  auto store = [&record](std::size_t offset, std::uint16_t value) {
    std::memcpy(record.data() + offset, &value, sizeof(value));
  };
  store(0x00U, vector.current);
  store(0x02U, vector.index);
  store(0x2eU, vector.state);
  store(0x3cU, vector.stream_id);
  store(0x3eU, vector.stream_offset);

  const auto result = caocao::native::process_status_stream_42a361(
      record.data());
  const auto kind = return_kind(result, record.data());
  caocao::native::reset_status_record_dependencies();
  return "name=" + vector.name + " kind=" + kind +
      " record=" + hex32(digest(record.data(), record.size())) +
      " events=" + context().events;
}

}  // namespace status_record_stream_test_support
