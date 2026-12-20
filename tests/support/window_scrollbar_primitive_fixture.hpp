#pragma once

#include <caocao/native/window_scrollbar.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_scrollbar_primitive_test_support {

constexpr std::size_t kTrackerSize = 0x28U;
constexpr std::uintptr_t kWindow = 0x12345678U;

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t state = 0;
  std::string data;
};

struct Context {
  const Vector* vector = nullptr;
  std::vector<std::string> trace;
  std::array<std::uint8_t, kTrackerSize> tracker = {};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string bytes(const std::uint8_t* data, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    output << std::setw(2) << unsigned{data[index]};
  }
  return output.str();
}

inline void trace(const std::string& value) {
  context().trace.push_back(value);
}

inline void __cdecl record_pump() noexcept { trace("pump"); }

inline caocao::native::NativeWindowPoint* __cdecl record_cursor_position(
    void* tracker, void* window) noexcept {
  trace("position=" + hex32(static_cast<std::uint32_t>(
                                  reinterpret_cast<std::uintptr_t>(window))));
  return reinterpret_cast<caocao::native::NativeWindowPoint*>(
      static_cast<std::uint8_t*>(tracker) + 0x18);
}

inline std::uint32_t __fastcall record_cursor_state(
    void*, void* window) noexcept {
  trace("state=" + hex32(static_cast<std::uint32_t>(
                             reinterpret_cast<std::uintptr_t>(window))) +
        ":" + hex32(context().vector->state));
  return context().vector->state;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline void apply_sparse_object(
    const std::string& specification,
    std::array<std::uint8_t, kTrackerSize>& object) {
  if (specification.empty()) return;
  std::size_t cursor = 0;
  while (cursor < specification.size()) {
    const auto separator = specification.find(';', cursor);
    const auto item = specification.substr(
        cursor, separator == std::string::npos ? std::string::npos
                                               : separator - cursor);
    const auto equals = item.find('=');
    const auto offset = parse_hex(item.substr(0, equals));
    const auto value = item.substr(equals + 1);
    for (std::size_t index = 0; index < value.size(); index += 2U) {
      object[offset + index / 2U] = static_cast<std::uint8_t>(
          parse_hex(value.substr(index, 2)));
    }
    if (separator == std::string::npos) break;
    cursor = separator + 1U;
  }
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open scrollbar primitive vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    while (fields.size() < 4U) fields.emplace_back();
    Vector vector;
    vector.name = fields[0];
    vector.operation = parse_hex(fields[1]);
    vector.state = parse_hex(fields[2]);
    vector.data = fields[3];
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string join(const std::vector<std::string>& values) {
  std::ostringstream output;
  for (std::size_t index = 0; index < values.size(); ++index) {
    if (index != 0U) output << ',';
    output << values[index];
  }
  return output.str();
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.tracker.fill(0);
  apply_sparse_object(vector.data, current.tracker);
  set_game_window_handle_4b6a68(kWindow);
  reset_window_scrollbar_dependencies();
  auto& dependencies = window_scrollbar_dependencies();
  dependencies.pump_message = &record_pump;
  dependencies.cursor_position = &record_cursor_position;
  dependencies.cursor_state = &record_cursor_state;

  std::uint32_t result = 0;
  if (vector.operation == 0x425BC2U) {
    poll_scrollbar_cursor_425bc2(current.tracker.data(), nullptr);
  } else if (vector.operation == 0x425C0DU) {
    result = scrollbar_interaction_state_425c0d(
        current.tracker.data(), nullptr);
  } else {
    throw std::runtime_error("unknown scrollbar primitive operation");
  }
  return "name=" + vector.name + " trace=" + join(current.trace) +
         " result=" + hex32(result) + " object=" +
         bytes(current.tracker.data(), current.tracker.size());
}

}  // namespace window_scrollbar_primitive_test_support
