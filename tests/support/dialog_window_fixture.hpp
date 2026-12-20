#pragma once

#include <caocao/native/dialog_window.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace dialog_window_test_support {

constexpr std::size_t kObjectSize = 0x7CU;
constexpr std::uint32_t kContainerResult = 0x12345678U;

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t x = 0;
  std::uint32_t y = 0;
  std::uint32_t width = 0;
  std::uint32_t height = 0;
  std::uint32_t style = 0;
  std::string data;
  std::uint8_t action11 = 0;
  std::uint8_t action06 = 0;
};

struct Context {
  const Vector* vector = nullptr;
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

inline std::uint32_t __cdecl record_subtract(std::uint32_t first,
                                             std::uint32_t second) noexcept {
  const auto result = caocao::native::unsigned_saturating_subtract_47fa9e(
      first, second);
  trace("subtract=" + hex32(first) + ":" + hex32(second) + ":" +
        hex32(result));
  return result;
}

inline std::uint32_t __fastcall record_container(
    void*, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  trace("container=" + hex32(offset) + ":" + hex32(first_index) + ":" +
        hex32(count) + ":" + hex32(kContainerResult));
  return kContainerResult;
}

inline void __cdecl record_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t*) noexcept {
  trace("bitmap=" + hex32(static_cast<std::uint32_t>(x)) + ":" +
        hex32(static_cast<std::uint32_t>(y)) + ":" + hex32(width) + ":" +
        hex32(static_cast<std::uint32_t>(height)) + ":" +
        hex32(kContainerResult));
}

inline void __cdecl record_prepare_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t*) noexcept {
  trace("mode=" + hex32(7U));
  trace("bitmap=" + hex32(static_cast<std::uint32_t>(x)) + ":" +
        hex32(static_cast<std::uint32_t>(y)) + ":" + hex32(width) + ":" +
        hex32(static_cast<std::uint32_t>(height)) + ":" +
        hex32(kContainerResult));
}

inline void __cdecl record_retain() noexcept { trace("retain"); }
inline void __cdecl record_release() noexcept { trace("release"); }

inline void __cdecl record_select(std::int32_t value) noexcept {
  trace("select=" + hex32(static_cast<std::uint32_t>(value)));
}

inline void __cdecl record_mode(std::uint32_t value) noexcept {
  trace("mode=" + hex32(value));
}

inline void __cdecl record_configure(std::uint32_t state,
                                     std::uint32_t color,
                                     std::uint32_t tail) noexcept {
  trace("configure=" + hex32(state) + ":" + hex32(color) + ":" +
        hex32(tail));
}

inline void __cdecl record_line(std::int32_t x1, std::int32_t y1,
                                std::int32_t x2, std::int32_t y2,
                                std::uint32_t pattern) noexcept {
  trace("line=" + hex32(static_cast<std::uint32_t>(x1)) + ":" +
        hex32(static_cast<std::uint32_t>(y1)) + ":" +
        hex32(static_cast<std::uint32_t>(x2)) + ":" +
        hex32(static_cast<std::uint32_t>(y2)) + ":" + hex32(pattern));
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline void apply_sparse_object(const std::string& specification,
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
      throw std::runtime_error("malformed dialog window sparse object");
    }
    const auto offset = parse_hex(item.substr(0, equals));
    const auto value = item.substr(equals + 1);
    if ((value.size() & 1U) != 0U || offset + value.size() / 2U > object.size()) {
      throw std::runtime_error("dialog window sparse object is out of range");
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
  if (!stream) throw std::runtime_error("cannot open dialog window vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("dialog window vector file has no header");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    while (fields.size() < 10U) fields.emplace_back();
    if (fields.size() != 10U) {
      throw std::runtime_error("malformed dialog window vector row");
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = parse_hex(fields[1]);
    vector.x = parse_hex(fields[2]);
    vector.y = parse_hex(fields[3]);
    vector.width = parse_hex(fields[4]);
    vector.height = parse_hex(fields[5]);
    vector.style = parse_hex(fields[6]);
    vector.data = fields[7];
    vector.action11 = static_cast<std::uint8_t>(parse_hex(fields[8]));
    vector.action06 = static_cast<std::uint8_t>(parse_hex(fields[9]));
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
  current.object.fill(0);
  apply_sparse_object(vector.data, current.object);
  reset_dialog_window_dependencies();
  auto& dependencies = dialog_window_dependencies();
  dependencies.subtract = &record_subtract;
  dependencies.container = &record_container;
  dependencies.prepare_bitmap = &record_prepare_bitmap;
  dependencies.draw_bitmap = &record_bitmap;
  dependencies.retain_frame = &record_retain;
  dependencies.release_frame = &record_release;
  dependencies.select_surface = &record_select;
  dependencies.set_surface_mode = &record_mode;
  dependencies.configure_surface = &record_configure;
  dependencies.draw_line = &record_line;

  if (vector.operation == 0x47349CU) {
    prepare_dialog_window_47349c(
        current.object.data(), nullptr, vector.x, vector.y,
        vector.width, vector.height);
  } else if (vector.operation == 0x473202U) {
    draw_dialog_window_background_473202(
        nullptr, nullptr, vector.x, vector.y, vector.width, vector.height,
        vector.style, vector.action06);
  } else if (vector.operation == 0x4735BBU) {
    reset_dialog_support_dependencies();
    draw_dialog_window_4735bb(
        current.object.data(), nullptr, vector.x, vector.y, vector.width,
        vector.height, vector.style);
  } else if (vector.operation == 0x473623U) {
    draw_dialog_window_top_layer_473623(current.object.data(), nullptr);
  } else {
    throw std::runtime_error("unknown dialog window operation");
  }

  return "name=" + vector.name + " trace=" + join(current.trace) +
         " object=" + bytes(current.object.data(), current.object.size());
}

}  // namespace dialog_window_test_support
