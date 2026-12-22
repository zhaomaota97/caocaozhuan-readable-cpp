#pragma once

#include <caocao/native/action_record_removal.hpp>

#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_record_removal_test_support {

struct Vector {
  std::string name;
  std::uint32_t action{0};
  std::uint8_t first{0};
  std::uint8_t second_read{0};
  std::uint8_t second{0};
  std::uint8_t third{0};
  std::uint8_t scan_result{0};
  std::uint32_t function{0};
  std::uint32_t selected{0};
  std::uint32_t validate_result{0};
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t offset = 0;
    while (true) {
      const auto tab = line.find('\t', offset);
      fields.push_back(line.substr(offset, tab - offset));
      if (tab == std::string::npos) break;
      offset = tab + 1;
    }
    if (fields.size() != 10U) return {};
    result.push_back({
        fields[0],
        parse_hex(fields[1]),
        static_cast<std::uint8_t>(parse_hex(fields[2])),
        static_cast<std::uint8_t>(parse_hex(fields[3])),
        static_cast<std::uint8_t>(parse_hex(fields[4])),
        static_cast<std::uint8_t>(parse_hex(fields[5])),
        static_cast<std::uint8_t>(parse_hex(fields[6])),
        parse_hex(fields[7]),
        parse_hex(fields[8]),
        parse_hex(fields[9]),
    });
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(2)
         << (value & 0xFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline const Vector* current = nullptr;
inline std::string events;
inline int first_calls = 0;
inline const void* current_receiver = nullptr;

inline void append(const std::string& text) { events += text + ';'; }

inline std::uint8_t first(const void* object, std::uint32_t action) noexcept {
  const auto value = first_calls++ == 0 ? current->first
                                        : current->second_read;
  append("first:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' + hex8(action) + ':' +
      hex8(value));
  return value;
}

inline std::uint8_t second(const void* object, std::uint32_t action) noexcept {
  append("second:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' + hex8(action) + ':' +
      hex8(current->second));
  return current->second;
}

inline std::uint8_t third(const void* object, std::uint32_t action) noexcept {
  append("third:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' + hex8(action) + ':' +
      hex8(current->third));
  return current->third;
}

inline std::uint8_t scan(void* controller, const std::uint8_t* fields) noexcept {
  append("scan:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(controller))) + ':' + hex8(fields[0]) +
      ':' + hex8(fields[2]) + ':' + hex8(fields[3]) + ':' +
      hex8(current->scan_result));
  return current->scan_result;
}

inline void store(
    void* object, std::uint32_t action, std::uint32_t first_value,
    std::uint32_t second_value, std::uint32_t third_value) noexcept {
  append("store:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' + hex8(action) + ':' +
      hex8(first_value) + ':' + hex8(second_value) + ':' +
      hex8(third_value));
}

inline const std::uint8_t* __fastcall resolve(
    void* receiver, void*, std::int32_t index) noexcept {
  append(std::string("resolve:receiver=") +
         (receiver == current_receiver ? "1" : "0") + ":index=" +
         hex32(static_cast<std::uint32_t>(index)));
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(current->selected));
}

inline std::uint32_t __fastcall validate(
    void* receiver, void*, const std::uint8_t* record) noexcept {
  append(std::string("validate:receiver=") +
         (receiver == current_receiver ? "1" : "0") + ":record=" +
         hex32(static_cast<std::uint32_t>(
             reinterpret_cast<std::uintptr_t>(record))));
  return current->validate_result;
}

inline std::uint32_t __fastcall commit(
    void* controller, void*, const std::uint8_t* record) noexcept {
  append("commit:controller=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(controller))) + ":record=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(record))));
  return 1U;
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  first_calls = 0;
  std::uint8_t receiver[0x58]{};
  const std::uint32_t source = 0x33333333U;
  const std::uint32_t controller = 0x44444444U;
  const std::uint32_t submit_controller = 0x55555555U;
  std::memcpy(receiver + 0x20, &source, sizeof(source));
  std::memcpy(receiver + 0x24, &controller, sizeof(controller));
  std::memcpy(receiver + 0x50, &submit_controller,
              sizeof(submit_controller));
  current_receiver = receiver;
  caocao::native::action_record_removal_dependencies() = {
      &first, &second, &third, &scan, &store,
      &resolve, &validate, &commit};
  std::uint32_t result = 0U;
  if (vector.function == 0x00468834U) {
    caocao::native::submit_action_record_468834(
        receiver, nullptr, static_cast<std::int32_t>(vector.action));
  } else {
    result = caocao::native::remove_action_record_468cdc(
        receiver, nullptr, vector.action);
  }
  caocao::native::reset_action_record_removal_dependencies();
  current_receiver = nullptr;
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

}  // namespace action_record_removal_test_support
