#pragma once

#include <caocao/native/action_panel_update.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_panel_update_test_support {

struct Vector {
  std::string name;
  std::uint8_t mode = 0;
  std::uint8_t gate = 0;
  std::array<std::uint8_t, 3> selectors{};
  std::array<std::uint32_t, 3> classes{};
  std::array<std::uint32_t, 3> attacks{};
  std::array<std::uint32_t, 3> movements{};
  std::uint8_t marker_mask = 0;
  std::uint8_t random = 0;
  std::uint32_t ratio = 0;
  std::array<std::uint32_t, 3> combat{};
  std::array<std::uint32_t, 3> initial_attacks{};
  std::array<std::uint32_t, 3> initial_movements{};
  std::array<std::uint32_t, 3> initial_scores{};
  std::uint32_t max_attack = 0;
  std::uint32_t max_movement = 0;
  std::uint32_t bar1 = 0;
  std::uint32_t bar2 = 0;
  std::uint32_t bar3 = 0;
};

inline std::uint32_t parse32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::uint8_t parse8(const std::string& text) {
  return static_cast<std::uint8_t>(parse32(text));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 35> fields{};
    std::size_t start = 0;
    for (std::size_t field = 0; field < fields.size(); ++field) {
      const auto end = line.find('\t', start);
      fields[field] = line.substr(start, end - start);
      start = end == std::string::npos ? line.size() : end + 1;
    }
    result.push_back({
        fields[0], parse8(fields[1]), parse8(fields[2]),
        {parse8(fields[3]), parse8(fields[4]), parse8(fields[5])},
        {parse32(fields[6]), parse32(fields[7]), parse32(fields[8])},
        {parse32(fields[9]), parse32(fields[10]), parse32(fields[11])},
        {parse32(fields[12]), parse32(fields[13]), parse32(fields[14])},
        parse8(fields[15]), parse8(fields[16]), parse32(fields[17]),
        {parse32(fields[18]), parse32(fields[19]), parse32(fields[20])},
        {parse32(fields[21]), parse32(fields[22]), parse32(fields[23])},
        {parse32(fields[24]), parse32(fields[25]), parse32(fields[26])},
        {parse32(fields[27]), parse32(fields[28]), parse32(fields[29])},
        parse32(fields[30]), parse32(fields[31]), parse32(fields[32]),
        parse32(fields[33]), parse32(fields[34]),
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
  std::array<std::uint8_t, 0x20> source{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  const auto* const bytes = static_cast<const std::uint8_t*>(object) + offset;
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U) |
      (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

inline void store_u32(void* object, std::size_t offset,
                      std::uint32_t value) {
  auto* const bytes = static_cast<std::uint8_t*>(object) + offset;
  bytes[0] = static_cast<std::uint8_t>(value);
  bytes[1] = static_cast<std::uint8_t>(value >> 8U);
  bytes[2] = static_cast<std::uint8_t>(value >> 16U);
  bytes[3] = static_cast<std::uint8_t>(value >> 24U);
}

inline std::size_t unit_index(const void* record) {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  return static_cast<std::size_t>((address - 0x004B2C50U) / 0x24U) % 3U;
}

inline std::size_t action_index(const void* record) {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  return static_cast<std::size_t>(
      ((address - 0x004A1B68U) / 0x48U) & 0xFFU);
}

inline void* __cdecl fill(
    void* destination, std::size_t count, int value) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(destination);
  const auto base = reinterpret_cast<std::uintptr_t>(context().receiver.data());
  event("fill:" + hex32(static_cast<std::uint32_t>(address - base)) + ":" +
        hex32(static_cast<std::uint32_t>(count)) + ":" +
        hex32(static_cast<std::uint32_t>(value)));
  return std::memset(destination, value, count);
}

inline const void* __cdecl unit_record(std::uint32_t index) noexcept {
  return reinterpret_cast<const void*>(
      0x004B2C50U + index * 0x24U);
}

inline std::uint32_t __fastcall class_id(
    const void* record, void*) noexcept {
  const auto index = unit_index(record);
  const auto value = context().vector->classes[index];
  event("class:" + hex8(static_cast<std::uint32_t>(index)) + ":" +
        hex32(value));
  return value;
}

inline std::uint32_t __fastcall marker(
    void* record, void*, std::int32_t marker_id) noexcept {
  std::uint8_t bit = 0;
  if (marker_id == '9') bit = 0;
  else if (marker_id == ':') bit = 1;
  else if (marker_id == '<') bit = 2;
  const auto result = static_cast<std::uint8_t>(
      (context().vector->marker_mask >> bit) & 1U);
  event("marker:" + hex8(static_cast<std::uint32_t>(action_index(record))) +
        ":" + hex8(static_cast<std::uint32_t>(marker_id)) + ":" +
        hex8(result));
  return result;
}

inline std::uint32_t __fastcall combat_score(
    const void* source, void*, const void* target, std::int32_t probability,
    std::int32_t reduce) noexcept {
  const auto role = source == context().source.data() ? 1U : 0U;
  const auto action = action_index(target);
  std::size_t index = action % 3U;
  for (std::size_t candidate = 0; candidate < 3U; ++candidate) {
    if (context().vector->classes[candidate] == action) {
      index = candidate;
      break;
    }
  }
  const auto result = context().vector->combat[
      index];
  event("combat:" + hex8(role) + ":" +
        hex8(static_cast<std::uint32_t>(action)) + ":" +
        hex32(static_cast<std::uint32_t>(probability)) + ":" +
        hex32(static_cast<std::uint32_t>(reduce)) + ":" +
        hex32(result));
  return result;
}

inline std::uint32_t __fastcall attack_value(
    const void* record, void*) noexcept {
  const auto index = unit_index(record);
  const auto value = context().vector->attacks[index];
  event("attack:" + hex8(static_cast<std::uint32_t>(index)) + ":" +
        hex32(value));
  return value;
}

inline std::uint32_t __fastcall movement_value(
    const void* record, void*) noexcept {
  const auto index = unit_index(record);
  const auto value = context().vector->movements[index];
  event("move:" + hex8(static_cast<std::uint32_t>(index)) + ":" +
        hex32(value));
  return value;
}

inline std::uint32_t __fastcall ratio(const void* receiver, void*) noexcept {
  const auto role = receiver == context().receiver.data() ? 1U : 0U;
  event("ratio:" + hex8(role) + ":" + hex32(context().vector->ratio));
  return context().vector->ratio;
}

inline std::uint8_t __cdecl random(std::uint32_t threshold) noexcept {
  const auto result = context().vector->random;
  event("random:" + hex32(threshold) + ":" + hex8(result));
  return result;
}

inline std::uint32_t __fastcall score_bar(
    const void* receiver, void*, std::uint32_t index, std::uint32_t number) {
  const auto role = receiver == context().receiver.data() ? 1U : 0U;
  const auto value = number == 1U ? context().vector->bar1 :
      (number == 2U ? context().vector->bar2 : context().vector->bar3);
  event("bar" + hex8(number) + ":" + hex8(role) + ":" +
        hex8(index & 0xFFU) + ":" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall bar1(
    const void* receiver, void* edx, std::uint32_t index) noexcept {
  (void)edx;
  return score_bar(receiver, nullptr, index, 1U);
}

inline std::uint32_t __fastcall bar2(
    const void* receiver, void* edx, std::uint32_t index) noexcept {
  (void)edx;
  return score_bar(receiver, nullptr, index, 2U);
}

inline std::uint32_t __fastcall bar3(
    const void* receiver, void* edx, std::uint32_t index) noexcept {
  (void)edx;
  return score_bar(receiver, nullptr, index, 3U);
}

inline std::uint32_t __cdecl global_gate() noexcept {
  return static_cast<std::uint32_t>(context().vector->gate);
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.receiver.fill(0xA5U);
  current.source.fill(0x5AU);
  current.receiver[0] = vector.mode;
  current.receiver[1] = 0x5A;
  current.receiver[0x608U] = vector.gate;
  for (std::size_t index = 0; index < vector.selectors.size(); ++index) {
    current.receiver[0x10U + index] = vector.selectors[index];
    store_u32(current.receiver.data(), 0x84U + index * 4U,
              vector.initial_attacks[index]);
    store_u32(current.receiver.data(), 0x254U + index * 4U,
              vector.initial_movements[index]);
    store_u32(current.receiver.data(), 0x430U + index * 4U,
              vector.initial_scores[index]);
  }
  current.receiver[0x13U] = 0xFFU;
  store_u32(current.receiver.data(), 0x0CU,
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                current.source.data())));
  store_u32(current.receiver.data(), 0x428U, vector.max_attack);
  store_u32(current.receiver.data(), 0x42CU, vector.max_movement);

  caocao::native::action_panel_score_update_dependencies() = {
      &fill, &unit_record, &class_id, &marker, &combat_score,
      &attack_value, &movement_value, &ratio, &random,
      &bar1, &bar2, &bar3, &global_gate,
  };
  caocao::native::update_action_panel_default_update(
      current.receiver.data(), nullptr);
  caocao::native::reset_action_panel_score_update_dependencies();

  std::ostringstream stream;
  stream << "name=" << vector.name
         << " mode=" << hex8(current.receiver[0])
         << " byte1=" << hex8(current.receiver[1])
         << " field604=" << hex32(load_u32(current.receiver.data(), 0x604U))
         << " gate=" << hex8(current.receiver[0x608U]);
  for (std::size_t index = 0; index < 3; ++index) {
    stream << " a" << index << "="
           << hex32(load_u32(current.receiver.data(), 0x84U + index * 4U))
           << " m" << index << "="
           << hex32(load_u32(current.receiver.data(), 0x254U + index * 4U))
           << " s" << index << "="
           << hex32(load_u32(current.receiver.data(), 0x430U + index * 4U));
  }
  stream << " maxa=" << hex32(load_u32(current.receiver.data(), 0x428U))
         << " maxm=" << hex32(load_u32(current.receiver.data(), 0x42CU))
         << " attackTail="
         << hex32(load_u32(current.receiver.data(), 0x84U + 0x74U))
         << " moveTail="
         << hex32(load_u32(current.receiver.data(), 0x254U + 0x74U))
         << " events=" << current.events;
  return stream.str();
}

}  // namespace action_panel_update_test_support
