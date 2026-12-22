#pragma once

#include <caocao/native/action_panel_secondary.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_panel_secondary_test_support {

struct Vector {
  std::string name;
  std::uint8_t mode = 0;
  std::uint8_t special = 0;
  std::array<std::uint8_t, 3> selectors{};
  std::array<std::uint32_t, 2> attacks{};
  std::array<std::uint32_t, 2> movements{};
  std::array<std::uint32_t, 2> scores{};
  std::uint32_t attack_value = 0;
  std::uint32_t movement_value = 0;
  std::uint8_t state = 0;
  std::uint8_t marker_mask = 0;
  std::uint8_t random = 0;
  std::uint8_t byte5 = 0;
  std::uint32_t class_id = 0;
  std::uint8_t binding = 0;
};

inline std::uint32_t parse32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 20> fields{};
    std::size_t start = 0;
    for (std::size_t field = 0; field < fields.size(); ++field) {
      const auto end = line.find('\t', start);
      fields[field] = line.substr(start, end - start);
      start = end == std::string::npos ? line.size() : end + 1;
    }
    const auto byte = [](const std::string& text) {
      return static_cast<std::uint8_t>(parse32(text));
    };
    result.push_back({
        fields[0], byte(fields[1]), byte(fields[2]),
        {byte(fields[3]), byte(fields[4]), byte(fields[5])},
        {parse32(fields[6]), parse32(fields[9])},
        {parse32(fields[7]), parse32(fields[10])},
        {parse32(fields[8]), parse32(fields[11])},
        parse32(fields[12]), parse32(fields[13]), byte(fields[14]),
        byte(fields[15]), byte(fields[16]), byte(fields[17]),
        parse32(fields[18]), byte(fields[19]),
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
  std::array<std::uint8_t, 0x620> receiver{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::uint8_t unit_index(const void* record) {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  return static_cast<std::uint8_t>((address - 0x004B2C50U) / 0x24U);
}

inline std::uint32_t __fastcall marker(
    void*, void*, std::int32_t marker_id) noexcept {
  std::uint8_t bit = 0;
  if (marker_id == '#') bit = 0;
  else if (marker_id == '$') bit = 1;
  else if (marker_id == '%') bit = 2;
  else if (marker_id == '&') bit = 3;
  else if (marker_id == '>') bit = 4;
  const auto value = static_cast<std::uint8_t>(
      (context().vector->marker_mask >> bit) & 1U);
  event("mark:" + hex8(static_cast<std::uint32_t>(marker_id)) + ":" +
        hex8(value));
  return value;
}

inline void __fastcall set_bits(
    void* record, void*, std::uint32_t mask) noexcept {
  event("bits:" + hex8(unit_index(record)) + ":" + hex32(mask));
}

inline std::uint8_t __fastcall state(const void*, void*) noexcept {
  const auto value = context().vector->state;
  event("state:" + hex8(value));
  return value;
}

inline std::uint8_t __cdecl random(std::uint32_t threshold) noexcept {
  const auto value = context().vector->random;
  event("random:" + hex32(threshold) + ":" + hex8(value));
  return value;
}

inline void __cdecl draw(
    std::uint32_t unit, std::uint32_t mode, std::uint32_t attack,
    std::uint32_t movement, std::uint32_t fifth, std::uint32_t sixth,
    std::uint32_t score, std::uint32_t special_zero) noexcept {
  event("draw:" + hex8(unit) + ":" + hex8(mode) + ":" + hex32(attack) +
        ":" + hex32(movement) + ":" + hex32(fifth) + ":" + hex32(sixth) +
        ":" + hex32(score) + ":" + hex8(special_zero));
}

inline std::uint32_t __fastcall attack_value(const void*, void*) noexcept {
  const auto value = context().vector->attack_value;
  event("field-attack:" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall movement_value(const void*, void*) noexcept {
  const auto value = context().vector->movement_value;
  event("field-move:" + hex32(value));
  return value;
}

inline void __fastcall attack_limit(
    std::uint32_t*, void*, std::uint32_t limit) noexcept {
  event("cap-attack:" + hex32(limit));
}

inline void __fastcall movement_limit(
    std::uint32_t*, void*, std::uint32_t limit) noexcept {
  event("cap-move:" + hex32(limit));
}

inline std::uint32_t __fastcall class_id(const void*, void*) noexcept {
  const auto value = context().vector->class_id;
  event("class:" + hex32(value));
  return value;
}

inline void __fastcall secondary(
    void*, void*, std::uint32_t mode, std::int32_t value) noexcept {
  event("secondary:" + hex32(mode) + ":" +
        hex32(static_cast<std::uint32_t>(value)));
}

inline std::uint32_t __fastcall byte5_zero(const void*, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(
      context().vector->byte5 == 0U ? 1U : 0U);
  event("zero:" + hex8(value));
  return value;
}

inline std::uint8_t __fastcall binding(
    const void*, void*, std::uint32_t value) noexcept {
  const auto result = context().vector->binding;
  event("binding:" + hex32(value) + ":" + hex8(result));
  return result;
}

inline std::uint32_t __fastcall sound(
    void*, void*, std::uint8_t sound_id, std::uint8_t unit,
    std::int32_t zero, std::int32_t restart) noexcept {
  event("sound:" + hex8(sound_id) + ":" + hex8(unit) + ":" +
        hex32(static_cast<std::uint32_t>(zero)) + ":" +
        hex32(static_cast<std::uint32_t>(restart)));
  return 1U;
}

inline void __fastcall clear_bits(
    void* record, void*, std::uint32_t mask) noexcept {
  event("clear:" + hex8(unit_index(record)) + ":" + hex32(mask));
}

inline void store_u32(
    std::uint8_t* object, std::size_t offset, std::uint32_t value) {
  object[offset] = static_cast<std::uint8_t>(value);
  object[offset + 1] = static_cast<std::uint8_t>(value >> 8U);
  object[offset + 2] = static_cast<std::uint8_t>(value >> 16U);
  object[offset + 3] = static_cast<std::uint8_t>(value >> 24U);
}

inline std::string run_vector(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.receiver.fill(0xA5);
  current.receiver[0] = vector.mode;
  current.receiver[1] = 0x5A;
  for (std::size_t index = 0; index < vector.selectors.size(); ++index) {
    current.receiver[0x10U + index] = vector.selectors[index];
  }
  store_u32(current.receiver.data(), 0x08, 0x004A2000U);
  for (std::size_t index = 0; index < vector.attacks.size(); ++index) {
    store_u32(current.receiver.data(), 0x84U + index * 4U,
              vector.attacks[index]);
    store_u32(current.receiver.data(), 0x254U + index * 4U,
              vector.movements[index]);
    store_u32(current.receiver.data(), 0x430U + index * 4U,
              vector.scores[index]);
  }
  current.receiver[0x424U] = vector.special;

  caocao::native::action_panel_secondary_dependencies() = {
      &marker, &set_bits, &state, &random, &draw, &attack_value,
      &attack_limit, &movement_value, &movement_limit, &class_id,
      &secondary, &byte5_zero, &binding, &sound, &clear_bits,
  };
  caocao::native::update_action_panel_secondary_405889(
      current.receiver.data(), nullptr);
  caocao::native::reset_action_panel_secondary_dependencies();

  std::ostringstream stream;
  stream << "name=" << vector.name << " byte1="
         << hex8(current.receiver[1]) << " events=" << current.events;
  return stream.str();
}

}  // namespace action_panel_secondary_test_support
