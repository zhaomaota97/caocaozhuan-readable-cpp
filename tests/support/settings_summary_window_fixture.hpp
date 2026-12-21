#pragma once

#include <caocao/native/settings_summary_window.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace settings_summary_window_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t message = 0;
  std::uint32_t selected = 0;
  std::uint32_t record_index = 0;
  std::uint32_t unit_index = 0;
  std::uint32_t control_id = 0;
  std::uint32_t window = 0;
  std::uint32_t device_context = 0;
  std::uint32_t target = 0;
  std::array<std::int32_t, 4> rectangle{};
  std::array<std::uint32_t, 5> action_values{};
  std::array<std::uint32_t, 5> statuses{};
  std::array<std::uint32_t, 5> unit_values{};
};

inline const Vector* current = nullptr;
inline std::string events;
inline std::uint8_t* record_base = nullptr;

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uint32_t record_offset(const void* record) {
  return static_cast<std::uint32_t>(
      static_cast<const std::uint8_t*>(record) - record_base);
}

inline void append_event(const std::string& event) {
  events += event;
  events += ';';
}

inline void __fastcall refresh_summary(
    void* record, void*, void* window) noexcept {
  append_event("refresh=" + hex32(record_offset(record)) + ':' +
               hex32(pointer_value(window)));
}

inline void __cdecl draw_default(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  append_event("default=" + hex32(pointer_value(device_context)) + ':' +
               hex32(pointer_value(window)) + ':' +
               hex32(static_cast<std::uint32_t>(mode)) + ':' +
               hex32(pointer_value(rectangle)));
}

inline void __cdecl draw_styled(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  append_event("styled=" + hex32(pointer_value(device_context)) + ':' +
               hex32(pointer_value(window)) + ':' +
               hex32(static_cast<std::uint32_t>(mode)) + ':' +
               hex32(pointer_value(rectangle)));
}

inline void __cdecl render_button(
    void* device_context, void* window, const void* record) noexcept {
  append_event("button=" + hex32(record_offset(record)) + ':' +
               hex32(pointer_value(device_context)) + ':' +
               hex32(pointer_value(window)));
}

inline std::uint8_t __fastcall find_unit(
    const std::uint16_t* identifier, void*) noexcept {
  append_event("find=" + hex32(record_offset(identifier)) + ':' +
               hex32(current->unit_index));
  return static_cast<std::uint8_t>(current->unit_index);
}

template <std::size_t Index>
inline std::uint32_t __fastcall action_value(
    const void* record, void*) noexcept {
  append_event("a" + std::to_string(Index) + '=' +
               hex32(record_offset(record)) + ':' +
               hex32(current->action_values[Index]));
  return current->action_values[Index];
}

template <std::size_t Index>
inline std::uint8_t __fastcall unit_field(
    const void* unit, void*) noexcept {
  (void)unit;
  append_event("s" + std::to_string(Index) + '=' +
               hex32(current->statuses[Index]));
  return static_cast<std::uint8_t>(current->statuses[Index]);
}

template <std::size_t Index>
inline std::uint32_t __fastcall unit_value(
    const void* unit, void*) noexcept {
  (void)unit;
  append_event("u" + std::to_string(Index) + '=' +
               hex32(current->unit_values[Index]));
  return current->unit_values[Index];
}

inline std::int32_t __stdcall get_control_id(void*) noexcept {
  append_event("id=" + hex32(current->control_id));
  return static_cast<std::int32_t>(current->control_id);
}

inline void* __fastcall initialize_block(
    void* block, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t count) noexcept {
  (void)block;
  append_event("init=" + hex32(first) + ':' + hex32(second) + ':' +
               hex32(third) +
               ':' + hex32(count));
  return block;
}

inline std::int32_t __stdcall get_client_rectangle(
    void* window, std::int32_t* rectangle) noexcept {
  for (std::size_t index = 0; index < current->rectangle.size(); ++index) {
    rectangle[index] = current->rectangle[index];
  }
  (void)rectangle;
  append_event("rect=" + hex32(pointer_value(window)) + ':' +
               hex32(static_cast<std::uint32_t>(current->rectangle[0])) + ':' +
               hex32(static_cast<std::uint32_t>(current->rectangle[1])) + ':' +
               hex32(static_cast<std::uint32_t>(current->rectangle[2])) + ':' +
               hex32(static_cast<std::uint32_t>(current->rectangle[3])));
  return 1;
}

inline std::uint32_t __cdecl configure_block(
    void* block, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  (void)block;
  append_event("configure=" + hex32(first) + ':' + hex32(second) + ':' +
               hex32(third));
  return second;
}

inline void __fastcall render_text(
    void* block, void*, void* device_context, std::int32_t* rectangle,
    const char* text, std::uint32_t mode) noexcept {
  (void)block;
  (void)rectangle;
  append_event("render=" + hex32(pointer_value(device_context)) + ':' +
               hex32(pointer_value(text)) + ':' + hex32(mode));
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();

  auto selected = vector.selected;
  std::array<std::uint32_t, 8> indexes{};
  indexes.fill(vector.record_index);
  std::vector<std::uint8_t> records(
      static_cast<std::size_t>(vector.record_index + 1U) * 0x48U);
  record_base = records.data();

  settings_summary_window_state() = {
      &selected,
      indexes.data(),
      records.data(),
  };
  settings_summary_window_dependencies() = {
      &refresh_summary,
      &draw_default,
      &draw_styled,
      &render_button,
  };
  settings_summary_button_dependencies() = {
      &find_unit,
      {
          &action_value<0>,
          &action_value<1>,
          &action_value<2>,
          &action_value<3>,
          &action_value<4>,
      },
      {
          &unit_field<0>,
          &unit_field<1>,
          &unit_field<2>,
          &unit_field<3>,
          &unit_field<4>,
      },
      {
          &unit_value<0>,
          &unit_value<1>,
          &unit_value<2>,
          &unit_value<3>,
          &unit_value<4>,
      },
      &get_control_id,
      &initialize_block,
      &get_client_rectangle,
      &configure_block,
      &render_text,
  };

  auto* const window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.window));
  auto* const target = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.target));
  auto* const device_context = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.device_context));
  if (vector.function == 0x00476ADFU) {
    (void)dispatch_settings_summary_window_476adf(
        window, vector.message,
        reinterpret_cast<std::uintptr_t>(device_context),
        reinterpret_cast<std::uintptr_t>(target));
  } else {
    const auto offset =
        static_cast<std::ptrdiff_t>(vector.record_index) * 0x48;
    render_settings_summary_button_476b85(
        device_context, target, records.data() + offset);
  }

  const auto result = "name=" + vector.name + " trace=" + events;
  reset_settings_summary_window_state();
  reset_settings_summary_window_dependencies();
  reset_settings_summary_button_dependencies();
  current = nullptr;
  record_base = nullptr;
  return result;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 29U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.function = parse_word(fields[1]);
    vector.message = parse_word(fields[2]);
    vector.selected = parse_word(fields[3]);
    vector.record_index = parse_word(fields[4]);
    vector.unit_index = parse_word(fields[5]);
    vector.control_id = parse_word(fields[6]);
    vector.window = parse_word(fields[7]);
    vector.device_context = parse_word(fields[8]);
    vector.target = parse_word(fields[9]);
    for (std::size_t index = 0; index < vector.rectangle.size(); ++index) {
      vector.rectangle[index] =
          static_cast<std::int32_t>(parse_word(fields[10U + index]));
    }
    for (std::size_t index = 0; index < vector.action_values.size(); ++index) {
      vector.action_values[index] = parse_word(fields[14U + index]);
    }
    for (std::size_t index = 0; index < vector.statuses.size(); ++index) {
      vector.statuses[index] = parse_word(fields[19U + index]);
    }
    for (std::size_t index = 0; index < vector.unit_values.size(); ++index) {
      vector.unit_values[index] = parse_word(fields[24U + index]);
    }
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

}  // namespace settings_summary_window_test_support
