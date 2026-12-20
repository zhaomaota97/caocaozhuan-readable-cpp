#pragma once

#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_scrollbar.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_scrollbar_test_support {

constexpr std::size_t kObjectSize = 0x20U;

struct Vector {
  std::string name;
  std::uint32_t cursor_x = 0;
  std::uint32_t cursor_y = 0;
  std::uint32_t interaction = 0;
  std::string data;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint32_t interaction_calls = 0;
  std::vector<std::string> trace;
  std::array<std::uint8_t, kObjectSize> object = {};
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

inline void trace_value(const std::string& value) {
  context().trace.push_back(value);
}

inline void __fastcall record_poll(void*, void*) noexcept {
  trace_value("poll");
}

inline std::uint32_t __fastcall record_interaction(
    void*, void*) noexcept {
  ++context().interaction_calls;
  const auto state = context().interaction_calls == 1U
                         ? context().vector->interaction : 0U;
  trace_value("interaction=" + hex32(state));
  return state;
}

inline std::uint32_t __fastcall record_progress(void* object, void*) noexcept {
  const auto value = caocao::native::progress_position_474290(object);
  trace_value("progress=" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall record_clamp(
    void* object, void*, std::uint32_t position) noexcept {
  const auto value = caocao::native::clamped_progress_4742c0(object, position);
  trace_value("clamp=" + hex32(position) + ":" + hex32(value));
  return value;
}

inline void __fastcall record_band(
    void*, void*, std::uint32_t mode) noexcept {
  trace_value("band=" + hex32(mode));
}

inline void __fastcall record_thumb(
    void* object, void*, std::int32_t position) noexcept {
  trace_value("thumb=" + hex32(static_cast<std::uint32_t>(position)));
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x14, &position,
              sizeof(position));
}

inline void __fastcall record_show(void*) noexcept { trace_value("show"); }
inline void __cdecl record_wait() noexcept { trace_value("wait"); }

inline std::uint32_t __cdecl record_cursor_x(void*) noexcept {
  return context().vector->cursor_x;
}

inline std::uint32_t __cdecl record_cursor_y(void*) noexcept {
  return context().vector->cursor_y;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline void apply_sparse_object(
    const std::string& specification,
    std::array<std::uint8_t, kObjectSize>& object) {
  if (specification.empty()) return;
  std::size_t cursor = 0;
  while (cursor < specification.size()) {
    const auto separator = specification.find(';', cursor);
    const auto item = specification.substr(
        cursor, separator == std::string::npos ? std::string::npos
                                               : separator - cursor);
    const auto equals = item.find('=');
    if (equals == std::string::npos) {
      throw std::runtime_error("malformed scrollbar sparse object");
    }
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
  if (!stream) throw std::runtime_error("cannot open scrollbar vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("scrollbar vector file has no header");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    while (fields.size() < 5U) fields.emplace_back();
    Vector vector;
    vector.name = fields[0];
    vector.cursor_x = parse_hex(fields[1]);
    vector.cursor_y = parse_hex(fields[2]);
    vector.interaction = parse_hex(fields[3]);
    vector.data = fields[4];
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
  current.interaction_calls = 0;
  current.trace.clear();
  current.object.fill(0);
  apply_sparse_object(vector.data, current.object);
  reset_window_scrollbar_dependencies();
  auto& dependencies = window_scrollbar_dependencies();
  dependencies.poll_cursor = &record_poll;
  dependencies.interaction_state = &record_interaction;
  dependencies.progress = &record_progress;
  dependencies.clamped_progress = &record_clamp;
  dependencies.draw_band = &record_band;
  dependencies.refresh_thumb = &record_thumb;
  dependencies.show_cursor = &record_show;
  dependencies.wait_for_interaction_end = &record_wait;
  dependencies.cursor_x = &record_cursor_x;
  dependencies.cursor_y = &record_cursor_y;
  const auto result = update_scrollbar_pointer_47371d(
      current.object.data(), nullptr);
  return "name=" + vector.name + " trace=" + join(current.trace) +
         " result=" + hex32(result) + " object=" +
         bytes(current.object.data(), current.object.size());
}

}  // namespace window_scrollbar_test_support
