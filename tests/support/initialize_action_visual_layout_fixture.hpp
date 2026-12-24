#pragma once

#include <caocao/native/initialize_action_visual_layout.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

#define ACTION_VISUAL_TEST_STRINGIFY(...) #__VA_ARGS__

namespace initialize_action_visual_layout_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t initial0 = 0U;
  std::uint32_t initial1 = 0U;
  std::uint32_t initial_c = 0U;
  std::uint32_t initial_d = 0U;
  std::uint32_t initial_254 = 0U;
  std::uint32_t initial_255 = 0U;
  std::uint32_t object8 = 0U;
  std::uint32_t selector4a8 = 0U;
  std::uint32_t activation = 0U;
  std::uint32_t dimension1 = 0U;
  std::uint32_t dimension2 = 0U;
  std::uint32_t selection1 = 0U;
  std::uint32_t metric1 = 0U;
  std::uint32_t object_metric1 = 0U;
  std::uint32_t selection2 = 0U;
  std::uint32_t metric2 = 0U;
  std::uint32_t object_metric2 = 0U;
  std::uint32_t panel_result = 0U;
  std::uint32_t state_result = 0U;
};

struct Context {
  const Vector* vector = nullptr;
  std::size_t dimension_index = 0U;
  std::size_t selection_index = 0U;
  std::size_t metric_index = 0U;
  std::size_t object_metric_index = 0U;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& value) {
  if (value.empty() || value == ACTION_VISUAL_TEST_STRINGIFY(-)) return 0U;
  return static_cast<std::uint32_t>(std::stoull(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream input(path);
  std::vector<Vector> vectors;
  std::string line;
  std::getline(input, line);
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::array<std::string, 20> fields{};
    for (auto& field : fields) std::getline(row, field, '\t');
    Vector vector;
    vector.name = fields[0];
    vector.initial0 = parse_hex(fields[1]);
    vector.initial1 = parse_hex(fields[2]);
    vector.initial_c = parse_hex(fields[3]);
    vector.initial_d = parse_hex(fields[4]);
    vector.initial_254 = parse_hex(fields[5]);
    vector.initial_255 = parse_hex(fields[6]);
    vector.object8 = parse_hex(fields[7]);
    vector.selector4a8 = parse_hex(fields[8]);
    vector.activation = parse_hex(fields[9]);
    vector.dimension1 = parse_hex(fields[10]);
    vector.dimension2 = parse_hex(fields[11]);
    vector.selection1 = parse_hex(fields[12]);
    vector.metric1 = parse_hex(fields[13]);
    vector.object_metric1 = parse_hex(fields[14]);
    vector.selection2 = parse_hex(fields[15]);
    vector.metric2 = parse_hex(fields[16]);
    vector.object_metric2 = parse_hex(fields[17]);
    vector.panel_result = parse_hex(fields[18]);
    vector.state_result = parse_hex(fields[19]);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline void event(const char* name,
                  std::initializer_list<std::uint32_t> values) {
  auto& current = context();
  current.events += name;
  for (const auto value : values) current.events += ':' + hex32(value);
  current.events += ';';
}

inline std::uint32_t next_value(
    std::uint32_t first, std::uint32_t second, std::size_t& index) {
  return index++ == 0U ? first : second;
}

inline std::uint32_t __cdecl query_activation(
    std::uint8_t byte0, std::uint8_t byte1, std::uint8_t byte_c,
    std::uint32_t selector) noexcept {
  const auto result = context().vector->activation;
  event(ACTION_VISUAL_TEST_STRINGIFY(activation),
        {byte0, byte1, byte_c, selector, result});
  return result;
}

inline std::uint32_t __fastcall query_dimension(void* receiver, void*) noexcept {
  auto& current = context();
  const auto result = next_value(
      current.vector->dimension1, current.vector->dimension2,
      current.dimension_index);
  event(ACTION_VISUAL_TEST_STRINGIFY(dimension),
        {pointer_value(receiver), result});
  return result;
}

inline std::uint32_t __fastcall query_selected_unit(
    void* receiver, void*) noexcept {
  auto& current = context();
  const auto result = next_value(
      current.vector->selection1, current.vector->selection2,
      current.selection_index);
  event(ACTION_VISUAL_TEST_STRINGIFY(selected-unit),
        {pointer_value(receiver), result});
  return result;
}

inline std::uint32_t __fastcall query_record_metric(
    void* receiver, void*) noexcept {
  auto& current = context();
  const auto result = next_value(
      current.vector->metric1, current.vector->metric2,
      current.metric_index);
  event(ACTION_VISUAL_TEST_STRINGIFY(record-metric),
        {pointer_value(receiver), result});
  return result;
}

inline std::uint32_t __fastcall query_object_metric(
    void* receiver, void*) noexcept {
  auto& current = context();
  const auto result = next_value(
      current.vector->object_metric1, current.vector->object_metric2,
      current.object_metric_index);
  event(ACTION_VISUAL_TEST_STRINGIFY(object-metric),
        {pointer_value(receiver), result});
  return result;
}

inline void __fastcall prepare_visual(void*, void*) noexcept {
  event(ACTION_VISUAL_TEST_STRINGIFY(prepare-visual), {});
}

inline std::uint32_t __fastcall compute_action_panel(
    void*, void*, std::uint32_t selector) noexcept {
  const auto result = context().vector->panel_result;
  event(ACTION_VISUAL_TEST_STRINGIFY(action-panel), {selector, result});
  return result;
}

inline std::uint32_t __fastcall compute_action_state(void*, void*) noexcept {
  const auto result = context().vector->state_result;
  event(ACTION_VISUAL_TEST_STRINGIFY(action-state), {result});
  return result;
}

inline void __fastcall finalize_layout(void*, void*) noexcept {
  event(ACTION_VISUAL_TEST_STRINGIFY(finalize-layout), {});
}

inline void load_u32(
    const std::array<std::uint8_t, 0x4B0>& object, std::size_t offset,
    std::uint32_t& destination) {
  std::memcpy(&destination, object.data() + offset, sizeof(destination));
}

inline void store_u32(
    std::array<std::uint8_t, 0x4B0>& object, std::size_t offset,
    std::uint32_t value) {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

inline std::string state(const std::array<std::uint8_t, 0x4B0>& object) {
  std::uint32_t height = 0U;
  std::uint32_t x = 0U;
  std::uint32_t panel = 0U;
  std::uint32_t action_state = 0U;
  std::uint32_t initialized = 0U;
  load_u32(object, 0x88U, height);
  load_u32(object, 0x84U, x);
  load_u32(object, 0x2D0U, panel);
  load_u32(object, 0x2D4U, action_state);
  load_u32(object, 0x4ACU, initialized);
  return
      ACTION_VISUAL_TEST_STRINGIFY(b0=) + hex32(object[0x00]) +
      ACTION_VISUAL_TEST_STRINGIFY(,b1=) + hex32(object[0x01]) +
      ACTION_VISUAL_TEST_STRINGIFY(,bc=) + hex32(object[0x0C]) +
      ACTION_VISUAL_TEST_STRINGIFY(,bd=) + hex32(object[0x0D]) +
      ACTION_VISUAL_TEST_STRINGIFY(,b254=) + hex32(object[0x254]) +
      ACTION_VISUAL_TEST_STRINGIFY(,b255=) + hex32(object[0x255]) +
      ACTION_VISUAL_TEST_STRINGIFY(,x=) + hex32(x) +
      ACTION_VISUAL_TEST_STRINGIFY(,height=) + hex32(height) +
      ACTION_VISUAL_TEST_STRINGIFY(,panel=) + hex32(panel) +
      ACTION_VISUAL_TEST_STRINGIFY(,state=) + hex32(action_state) +
      ACTION_VISUAL_TEST_STRINGIFY(,initialized=) + hex32(initialized) + ';';
}

inline void install_dependencies() {
  action_visual_layout_dependencies() = {
      &query_activation,
      &query_dimension,
      &query_selected_unit,
      &query_record_metric,
      &query_object_metric,
      &prepare_visual,
      &compute_action_panel,
      &compute_action_state,
      &finalize_layout,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.dimension_index = 0U;
  current.selection_index = 0U;
  current.metric_index = 0U;
  current.object_metric_index = 0U;
  current.events.clear();
  install_dependencies();

  std::array<std::uint8_t, 0x4B0> object{};
  object.fill(0xA5U);
  object[0x00] = static_cast<std::uint8_t>(vector.initial0);
  object[0x01] = static_cast<std::uint8_t>(vector.initial1);
  object[0x0C] = static_cast<std::uint8_t>(vector.initial_c);
  object[0x0D] = static_cast<std::uint8_t>(vector.initial_d);
  object[0x254] = static_cast<std::uint8_t>(vector.initial_254);
  object[0x255] = static_cast<std::uint8_t>(vector.initial_255);
  store_u32(object, 0x08U, vector.object8);
  store_u32(object, 0x4A8U, vector.selector4a8);
  store_u32(object, 0x4ACU, 0xA5A5A5A5U);
  store_u32(object, 0x84U, 0xDEADBEEFU);
  store_u32(object, 0x88U, 0xDEADBEEFU);
  store_u32(object, 0x2D0U, 0xDEADBEEFU);
  store_u32(object, 0x2D4U, 0xDEADBEEFU);

  initialize_action_visual_layout(object.data(), nullptr);
  current.events += state(object);
  reset_action_visual_layout_dependencies();
  return current.events;
}

}  // namespace initialize_action_visual_layout_test_support

#undef ACTION_VISUAL_TEST_STRINGIFY
