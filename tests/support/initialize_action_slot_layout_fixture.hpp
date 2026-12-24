#pragma once

#include <caocao/native/initialize_action_slot_layout.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace initialize_action_slot_layout_test_support {

using namespace caocao::native;

constexpr std::size_t kObjectSize = 0x4B0U;
constexpr std::size_t kSlotCount = 0x74U;

struct Vector {
  std::string name;
  std::uint32_t action = 0U;
  std::uint32_t source = 0U;
  std::uint32_t source_class = 0U;
  std::uint32_t initial_c = 0U;
  std::uint32_t initial_d = 0U;
  std::uint32_t object8 = 0U;
  std::uint32_t action_resource = 0U;
  std::uint32_t activation = 0U;
  std::uint32_t validation = 0U;
  std::vector<std::uint32_t> slots;
  std::vector<std::uint32_t> visuals;
  std::vector<std::uint32_t> delays;
  std::vector<std::uint32_t> selections;
  std::vector<std::uint32_t> scores;
  std::uint32_t old_delay = 0U;
  std::uint32_t old_selection = 0U;
  std::vector<std::uint32_t> initial_visuals;
  std::uint32_t completion = 0U;
};

struct Context {
  const Vector* vector = nullptr;
  const void* object = nullptr;
  std::size_t visual_index = 0U;
  std::size_t delay_index = 0U;
  std::size_t selection_index = 0U;
  std::size_t score_index = 0U;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex2(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << (value & 0xFFU);
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  if (value.empty() || value == "-") return 0U;
  return static_cast<std::uint32_t>(std::stoull(value, nullptr, 16));
}

inline std::vector<std::uint32_t> parse_list(const std::string& value) {
  std::vector<std::uint32_t> result;
  if (value.empty() || value == "-") return result;
  std::istringstream input(value);
  std::string item;
  while (std::getline(input, item, ',')) result.push_back(parse_hex(item));
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream input(path);
  std::vector<Vector> result;
  std::string line;
  std::getline(input, line);
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::array<std::string, 19> fields{};
    for (auto& field : fields) std::getline(row, field, '\t');
    Vector vector;
    vector.name = fields[0];
    vector.action = parse_hex(fields[1]);
    vector.source = parse_hex(fields[2]);
    vector.source_class = parse_hex(fields[3]);
    vector.initial_c = parse_hex(fields[4]);
    vector.initial_d = parse_hex(fields[5]);
    vector.object8 = parse_hex(fields[6]);
    vector.action_resource = parse_hex(fields[7]);
    vector.activation = parse_hex(fields[8]);
    vector.validation = parse_hex(fields[9]);
    vector.slots = parse_list(fields[10]);
    vector.visuals = parse_list(fields[11]);
    vector.delays = parse_list(fields[12]);
    vector.selections = parse_list(fields[13]);
    vector.scores = parse_list(fields[14]);
    vector.old_delay = parse_hex(fields[15]);
    vector.old_selection = parse_hex(fields[16]);
    vector.initial_visuals = parse_list(fields[17]);
    vector.completion = parse_hex(fields[18]);
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uint32_t next(const std::vector<std::uint32_t>& values,
                          std::size_t& index) {
  return index < values.size() ? values[index++] : 0U;
}

inline void append_event(const std::string& text) {
  context().trace += text + ';';
}

inline std::uint32_t __fastcall select_action(
    void* receiver, void*, std::uint8_t source, std::uint8_t source_class,
    std::uint8_t mode, std::uint8_t action) noexcept {
  const auto& current = context();
  append_event("select:" + hex32(pointer_value(receiver)) + ':' +
               hex2(source) + ':' + hex2(source_class) + ':' + hex2(mode) +
               ':' + hex2(action) + ':' + hex32(current.vector->activation));
  return current.vector->activation;
}

inline std::uint32_t __cdecl validate_action(
    std::uint8_t action, std::uint8_t source, std::uint8_t destination,
    std::uint32_t resource) noexcept {
  const auto result = context().vector->validation;
  append_event("validate:" + hex2(action) + ':' + hex2(source) + ':' +
               hex2(destination) + ':' + hex32(resource) + ':' +
               hex32(result));
  return result;
}

inline void __fastcall refresh_action_candidates(
    void*, void*, std::uint32_t mode) noexcept {
  append_event("refresh:" + hex32(mode));
}

inline std::uint32_t __fastcall initialize_candidate_visual(
    void* receiver, void*, const void* record, std::uint32_t mode,
    std::uint8_t action) noexcept {
  auto& current = context();
  const auto result = next(current.vector->visuals, current.visual_index);
  append_event("visual:" + hex32(pointer_value(receiver)) + ':' +
               hex32(pointer_value(record)) + ':' + hex32(mode) + ':' +
               hex2(action) + ':' + hex32(result));
  return result;
}

inline std::uint32_t __fastcall compute_delay_score(
    void* receiver, void*, std::uint8_t index) noexcept {
  auto& current = context();
  const auto result = next(current.vector->delays, current.delay_index);
  append_event("delay:" + std::string(
                   receiver == context().object ? "object" : "bad") + ':' +
               hex2(index) + ':' + hex32(result));
  return result;
}

inline std::uint32_t __fastcall compute_selection_score(
    void* receiver, void*) noexcept {
  auto& current = context();
  const auto result = next(current.vector->selections,
                           current.selection_index);
  append_event("selection:" + std::string(
                   receiver == context().object ? "object" : "bad") + ':' +
               hex32(result));
  return result;
}

inline std::uint32_t __fastcall compute_candidate_score(
    void* receiver, void*, std::uint8_t index) noexcept {
  auto& current = context();
  const auto result = next(current.vector->scores, current.score_index);
  append_event("candidate:" + std::string(
                   receiver == context().object ? "object" : "bad") + ':' +
               hex2(index) + ':' + hex32(result));
  return result;
}

inline void __fastcall prepare_visual_state(void*, void*) noexcept {
  append_event("prepare-visual");
}

inline void __fastcall prepare_sequence_state(void*, void*) noexcept {
  append_event("prepare-sequence");
}

inline void store_u32(std::array<std::uint8_t, kObjectSize>& object,
                      std::size_t offset, std::uint32_t value) {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

inline std::uint32_t load_u32(
    const std::array<std::uint8_t, kObjectSize>& object,
    std::size_t offset) {
  std::uint32_t value = 0U;
  std::memcpy(&value, object.data() + offset, sizeof(value));
  return value;
}

inline std::string bytes_hex(
    const std::array<std::uint8_t, kObjectSize>& object,
    std::size_t offset, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(object[offset + index]);
  }
  return output.str();
}

inline std::string words_hex(
    const std::array<std::uint8_t, kObjectSize>& object,
    std::size_t offset, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    output << std::setw(8) << load_u32(object, offset + index * 4U);
  }
  return output.str();
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.visual_index = 0U;
  current.delay_index = 0U;
  current.selection_index = 0U;
  current.score_index = 0U;
  current.trace.clear();

  std::array<std::uint8_t, kObjectSize> object{};
  object.fill(0xA5U);
  object[0x00] = static_cast<std::uint8_t>(vector.action);
  object[0x01] = static_cast<std::uint8_t>(vector.source);
  object[0x0C] = static_cast<std::uint8_t>(vector.initial_c);
  store_u32(object, 0x08U, vector.object8);
  store_u32(object, 0x2C9U, vector.source_class);
  store_u32(object, 0x4A8U, vector.action_resource);
  store_u32(object, 0x4ACU, vector.completion);
  store_u32(object, 0x2D0U, vector.old_delay);
  store_u32(object, 0x2D4U, vector.old_selection);
  for (std::size_t index = 0; index < kSlotCount; ++index) {
    object[0x0DU + index] = 0xFFU;
    object[0x255U + index] = 0xA5U;
  }
  object[0x0DU] = static_cast<std::uint8_t>(vector.initial_d);
  for (std::size_t index = 0; index < vector.slots.size() &&
                              index < kSlotCount; ++index) {
    object[0x0DU + index] = static_cast<std::uint8_t>(vector.slots[index]);
  }
  for (std::size_t index = 0; index < vector.initial_visuals.size() &&
                              index < kSlotCount; ++index) {
    object[0x255U + index] =
        static_cast<std::uint8_t>(vector.initial_visuals[index]);
  }
  for (std::size_t index = 0; index < kSlotCount / 4U; ++index) {
    store_u32(object, 0x2D8U + index * 4U, 0xA5A5A5A5U);
  }

  action_slot_layout_dependencies() = {
      &select_action,
      &validate_action,
      &refresh_action_candidates,
      &initialize_candidate_visual,
      &compute_delay_score,
      &compute_selection_score,
      &compute_candidate_score,
      &prepare_visual_state,
      &prepare_sequence_state,
  };
  current.object = object.data();
  initialize_action_slot_layout(object.data(), nullptr);
  reset_action_slot_layout_dependencies();
  return "name=" + vector.name + " trace=" + current.trace + "state:c=" +
      hex2(object[0x0C]) + ";slots=" + bytes_hex(object, 0x0D, kSlotCount) +
      ";visuals=" + bytes_hex(object, 0x255, kSlotCount) +
      ";delay=" + hex32(load_u32(object, 0x2D0)) +
      ";selection=" + hex32(load_u32(object, 0x2D4)) +
      ";scores=" + words_hex(object, 0x2D8, kSlotCount / 4U) +
      ";completion=" + hex32(load_u32(object, 0x4AC));
}

}  // namespace initialize_action_slot_layout_test_support
