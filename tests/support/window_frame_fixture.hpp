#pragma once

#include <caocao/native/window_frame.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_frame_test_support {

constexpr std::size_t kObjectSize = 0x20U;

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::int32_t value = 0;
  std::string data;
};

struct Context {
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
inline void trace(const std::string& value) {
  context().trace.push_back(value);
}

inline void __cdecl record_select(std::int32_t surface) noexcept {
  trace("select=" + hex32(static_cast<std::uint32_t>(surface)));
}

inline void __cdecl record_retain() noexcept { trace("retain"); }
inline void __cdecl record_release() noexcept { trace("release"); }

inline void __cdecl record_configure(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail) noexcept {
  trace("configure=" + hex32(state) + ":" + hex32(color) + ":" +
        hex32(tail));
}

inline void __cdecl record_rectangle(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t mode) noexcept {
  trace("rectangle=" + hex32(static_cast<std::uint32_t>(left)) + ":" +
        hex32(static_cast<std::uint32_t>(top)) + ":" +
        hex32(static_cast<std::uint32_t>(right)) + ":" +
        hex32(static_cast<std::uint32_t>(bottom)) + ":" +
        hex32(static_cast<std::uint32_t>(mode)));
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
      throw std::runtime_error("malformed window frame sparse object");
    }
    const auto offset = parse_hex(item.substr(0, equals));
    const auto value = item.substr(equals + 1);
    if ((value.size() & 1U) != 0U ||
        offset + value.size() / 2U > object.size()) {
      throw std::runtime_error("window frame sparse object is out of range");
    }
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
  if (!stream) throw std::runtime_error("cannot open window frame vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("window frame vector file has no header");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    while (fields.size() < 4U) fields.emplace_back();
    if (fields.size() != 4U) {
      throw std::runtime_error("malformed window frame vector row");
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = parse_hex(fields[1]);
    vector.value = static_cast<std::int32_t>(parse_hex(fields[2]));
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
  current.trace.clear();
  current.object.fill(0);
  apply_sparse_object(vector.data, current.object);
  reset_window_frame_dependencies();
  auto& dependencies = window_frame_dependencies();
  dependencies.select_surface = &record_select;
  dependencies.retain_frame = &record_retain;
  dependencies.release_frame = &record_release;
  dependencies.configure_surface = &record_configure;
  dependencies.draw_rectangle = &record_rectangle;
  if (vector.operation == 0x473AE5U) {
    draw_window_tint_473ae5(
        current.object.data(), nullptr,
        static_cast<std::uint32_t>(vector.value));
  } else if (vector.operation == 0x473BEFU) {
    draw_window_edge_473bef(current.object.data(), nullptr);
  } else if (vector.operation == 0x473A5BU) {
    refresh_window_thumb_473a5b(
        current.object.data(), nullptr, vector.value);
  } else if (vector.operation == 0x473A30U) {
    set_window_span_473a30(
        current.object.data(), nullptr, vector.value);
  } else if (vector.operation == 0x4736ECU) {
    redraw_window_frame_4736ec(current.object.data(), nullptr);
  } else {
    throw std::runtime_error("unknown window frame operation");
  }

  return "name=" + vector.name + " trace=" + join(current.trace) +
         " object=" + bytes(current.object.data(), current.object.size());
}

}  // namespace window_frame_test_support
