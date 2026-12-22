#pragma once

#include <caocao/native/action_record_refresh.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_record_refresh_test_support {

struct Vector {
  std::string name;
  std::uint32_t function{0};
  std::int32_t index{0};
  std::array<std::uint8_t, 16> slots{};
  std::uint32_t evaluate_bias{0};
  std::uint32_t predicate_result{0};
  std::uint32_t measure{0};
  std::uint32_t current_value{0};
};

struct SelectionVector {
  std::string name;
  std::int32_t index{0};
  std::uint32_t record{0};
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<SelectionVector> load_selection_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<SelectionVector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto first = line.find('\t');
    const auto second = line.find('\t', first + 1);
    if (first == std::string::npos || second == std::string::npos) return {};
    result.push_back({
        line.substr(0, first),
        static_cast<std::int32_t>(parse_hex(
            line.substr(first + 1, second - first - 1))),
        parse_hex(line.substr(second + 1)),
    });
  }
  return result;
}

inline std::array<std::uint8_t, 16> parse_slots(const std::string& value) {
  std::array<std::uint8_t, 16> result{};
  if (value.size() != result.size() * 2U) return result;
  for (std::size_t index = 0; index < result.size(); ++index) {
    result[index] = static_cast<std::uint8_t>(
        parse_hex(value.substr(index * 2U, 2U)));
  }
  return result;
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
    if (fields.size() != 8U) return {};
    result.push_back({fields[0], parse_hex(fields[1]),
                      static_cast<std::int32_t>(parse_hex(fields[2])),
                      parse_slots(fields[3]), parse_hex(fields[4]),
                      parse_hex(fields[5]), parse_hex(fields[6]),
                      parse_hex(fields[7])});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline const Vector* current = nullptr;
inline const SelectionVector* current_selection = nullptr;
inline std::string events;
inline std::array<std::uint8_t, 4> selected_record{};
inline const void* receiver = nullptr;

inline void append(const std::string& text) { events += text + ';'; }

inline std::uint32_t __fastcall controller_field(
    const void* object, void*) noexcept {
  append(std::string("field20:") +
         (object == reinterpret_cast<const void*>(0x60606060U) ? "1" : "0") +
         ":33333333");
  return 0x33333333U;
}

inline std::uint32_t __fastcall evaluate(
    const void* controller, void*, std::uint32_t action) noexcept {
  const auto value = (current->evaluate_bias + action) & 0xFFFFFFFFU;
  append("evaluate:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(controller))) + ":" +
      hex32(action) + ":" + hex32(value));
  return value;
}

inline void __fastcall notify(void* object, void*) noexcept {
  append(std::string("notify:") + (object == receiver ? "1" : "0"));
}

inline std::uint32_t __fastcall select(
    void* object, void*, std::int32_t index) noexcept {
  selected_record[0] = current->slots[0];
  append(std::string("select:") + (object == receiver ? "1" : "0") + ":" +
         hex32(static_cast<std::uint32_t>(index)) + ":" +
         hex32(current->slots[0]));
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(selected_record.data()));
}

inline std::uint32_t __fastcall predicate(
    void* object, void*, std::int32_t index) noexcept {
  append(std::string("predicate:") + (object == receiver ? "1" : "0") + ":" +
         hex32(static_cast<std::uint32_t>(index)) + ":" +
         hex32(current->predicate_result));
  return current->predicate_result;
}

inline std::uint32_t __fastcall measure(
    const void* object, void*) noexcept {
  append(std::string("measure:") +
         (object == reinterpret_cast<const void*>(
             0x004A1140U + static_cast<std::uintptr_t>(current->slots[0]) *
                               0x19U) ? "1" : "0") +
         ":" + hex32(current->measure));
  return current->measure;
}

inline std::uint32_t __fastcall current_value(
    const void* object, void*) noexcept {
  append(std::string("current:") +
         (object == reinterpret_cast<const void*>(0x004B0770U) ? "1" : "0") +
         ":" + hex32(current->current_value));
  return current->current_value;
}

inline void __fastcall selection_reset(void* object, void*) noexcept {
  append("reset:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))));
}

inline void* __fastcall selection_select(
    void* object, void*, std::int32_t index) noexcept {
  append("select:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ":" +
      hex32(static_cast<std::uint32_t>(index)));
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(current_selection->record));
}

inline void __fastcall selection_apply(
    void* object, void*, void* record) noexcept {
  append("apply:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ":" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(record))));
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  std::uint8_t object[0x100]{};
  receiver = object;
  const std::uint32_t nested = 0x60606060U;
  std::memcpy(object + 0x50, &nested, sizeof(nested));
  for (std::size_t index = 0; index < 16U; ++index) {
    const auto offset = 0x54U + index * 8U;
    object[offset] = vector.slots[index];
    const auto cached = static_cast<std::uint32_t>(0xA1000000U + index);
    std::memcpy(object + offset + 4U, &cached, sizeof(cached));
  }

  caocao::native::action_record_condition_dependencies() = {
      &controller_field, &evaluate, &notify, &select, &predicate, &measure,
      &current_value};
  std::uint32_t result = 0;
  if (vector.function == 0x0046871CU) {
    caocao::native::refresh_action_record_condition_values(object, nullptr);
  } else {
    result = caocao::native::action_record_is_affordable(
        object, nullptr, vector.index);
  }
  caocao::native::reset_action_record_condition_dependencies();

  std::string cache;
  if (vector.function == 0x0046871CU) {
    for (std::size_t index = 0; index < 16U; ++index) {
      std::uint32_t value = 0;
      std::memcpy(&value, object + 0x54U + index * 8U + 4U, sizeof(value));
      if (!cache.empty()) cache += ',';
      cache += hex32(value);
    }
  }
  receiver = nullptr;
  current = nullptr;
  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" + events + " cache=" + cache;
}

inline std::string run(const SelectionVector& vector) {
  current_selection = &vector;
  events.clear();
  constexpr std::uintptr_t kReceiver = 0x12340000U;
  auto* object = reinterpret_cast<void*>(kReceiver);
  caocao::native::action_record_refresh_dependencies() = {
      &selection_reset, &selection_select, &selection_apply};
  caocao::native::refresh_selected_action_record(
      object, nullptr, vector.index);
  caocao::native::reset_action_record_refresh_dependencies();
  current_selection = nullptr;
  return events;
}

}  // namespace action_record_refresh_test_support
