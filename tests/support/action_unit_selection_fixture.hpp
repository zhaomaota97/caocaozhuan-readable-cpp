#pragma once

#include <caocao/native/action_unit_selection.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_selection_test_support {

struct Vector {
  std::string name;
  std::string function;
  std::uint8_t first = 0;
  std::uint8_t second = 0;
  std::int32_t parameter = 0;
  std::int32_t store_first = 0;
  std::int32_t store_second = 0;
  std::uint8_t state_first = 0;
  std::uint8_t state_second = 0;
  std::uint8_t first_x = 0;
  std::uint8_t first_y = 0;
  std::uint8_t second_x = 0;
  std::uint8_t second_y = 0;
  std::uint8_t direction = 0;
};

inline std::uint32_t parse32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_signed32(const std::string& text) {
  return static_cast<std::int32_t>(parse32(text));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 14> fields{};
    std::size_t start = 0;
    for (std::size_t field = 0; field < fields.size(); ++field) {
      const auto end = line.find('\t', start);
      fields[field] = line.substr(start, end - start);
      start = end == std::string::npos ? line.size() : end + 1;
    }
    result.push_back({
        fields[0], fields[1],
        static_cast<std::uint8_t>(parse32(fields[2])),
        static_cast<std::uint8_t>(parse32(fields[3])),
        parse_signed32(fields[4]), parse_signed32(fields[5]),
        parse_signed32(fields[6]),
        static_cast<std::uint8_t>(parse32(fields[7])),
        static_cast<std::uint8_t>(parse32(fields[8])),
        static_cast<std::uint8_t>(parse32(fields[9])),
        static_cast<std::uint8_t>(parse32(fields[10])),
        static_cast<std::uint8_t>(parse32(fields[11])),
        static_cast<std::uint8_t>(parse32(fields[12])),
        static_cast<std::uint8_t>(parse32(fields[13])),
    });
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2)
         << (value & 0xFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::array<std::array<std::uint8_t, 2>, 256> coordinates{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::size_t unit_index(const void* record) {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  return static_cast<std::size_t>(
      (address - 0x004B2C50U) / 0x24U) & 0xFFU;
}

inline std::uint8_t __fastcall state(
    const void* record, void*) noexcept {
  const auto index = unit_index(record);
  const auto value = index == context().vector->first
      ? context().vector->state_first : context().vector->state_second;
  event("state:" + hex8(static_cast<std::uint32_t>(index)) + ":" +
        hex8(value));
  return value;
}

inline std::uintptr_t __fastcall coordinates(
    const void* record, void*) noexcept {
  const auto index = unit_index(record);
  event("coords:" + hex8(static_cast<std::uint32_t>(index)));
  return reinterpret_cast<std::uintptr_t>(
      context().coordinates[index].data());
}

inline void __fastcall store(
    void* record, void*, std::uint32_t direction) noexcept {
  event("store:" + hex8(static_cast<std::uint32_t>(unit_index(record))) +
        ":" + hex8(direction));
}

inline void __fastcall refresh(
    void* record, void*, std::uint32_t state_value) noexcept {
  event("refresh:" + hex8(static_cast<std::uint32_t>(unit_index(record))) +
        ":" + hex32(state_value));
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.coordinates.fill({0U, 0U});
  current.coordinates[vector.first] = {vector.first_x, vector.first_y};
  current.coordinates[vector.second] = {vector.second_x, vector.second_y};

  std::ostringstream output;
  output << "name=" << vector.name;
  if (vector.function == "4351da") {
    caocao::native::unit_direction_dependencies() = {
        &state, &coordinates, &store,
    };
    const auto result =
        caocao::native::evaluate_unit_relative_direction_4351da(
            vector.first, vector.second, vector.parameter,
            vector.store_first, vector.store_second);
    caocao::native::reset_unit_direction_dependencies();
    output << " result=" << hex8(result);
  } else {
    caocao::native::unit_direction_dependencies() = {
        &state, &coordinates, &store,
    };
    caocao::native::unit_selection_dependencies() = {
        &caocao::native::evaluate_unit_relative_direction_4351da, &refresh,
    };
    caocao::native::select_unit_action_image_435829(
        vector.first, vector.second);
    caocao::native::reset_unit_selection_dependencies();
    caocao::native::reset_unit_direction_dependencies();
  }
  output << " events=" << current.events;
  return output.str();
}

}  // namespace action_unit_selection_test_support
