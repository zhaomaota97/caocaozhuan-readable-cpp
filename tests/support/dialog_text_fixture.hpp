#pragma once

#include <caocao/native/dialog_text.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/timing_wait.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace dialog_text_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint8_t mode = 0;
  std::uint32_t x = 0;
  std::int32_t y = 0;
  std::int32_t interactive = 0;
  std::vector<std::uint8_t> text;
  std::vector<std::uint32_t> interactions;
};

struct Context {
  const Vector* vector = nullptr;
  std::size_t interaction_index = 0;
  std::uint32_t tick_index = 0;
  std::uint32_t pump_count = 0;
  std::uint32_t interaction_count = 0;
  std::uint32_t mode_action_count = 0;
  std::vector<std::string> draws;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t __cdecl record_tick() noexcept {
  auto& current = context();
  return 100U + current.tick_index++ * 17U;
}

inline void __cdecl record_pump() noexcept {
  ++context().pump_count;
}

inline std::uint32_t __cdecl record_interaction() noexcept {
  auto& current = context();
  const auto index = current.interaction_count++;
  if (index >= current.vector->interactions.size()) return 0U;
  return current.vector->interactions[index];
}

inline void __cdecl record_draw(std::uint32_t, std::int32_t,
                                std::uint16_t text) noexcept {
  auto& current = context();
  const auto& cursor =
      caocao::native::fixed_text_layout_cursor_492f38();
  std::ostringstream draw;
  draw << std::hex << std::setfill('0') << std::setw(4) << cursor.cursor_x
       << ':' << std::setw(4) << cursor.cursor_y << ':'
       << std::setw(4) << text;
  current.draws.push_back(draw.str());
}

inline void __cdecl record_mode_action() noexcept {
  ++context().mode_action_count;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::uint8_t hex_byte(const std::string& text) {
  return static_cast<std::uint8_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_text(const std::string& value) {
  if ((value.size() & 1U) != 0U || value.size() > 510U) {
    throw std::runtime_error("malformed dialog text");
  }
  std::vector<std::uint8_t> bytes;
  for (std::size_t index = 0; index < value.size(); index += 2U) {
    bytes.push_back(hex_byte(value.substr(index, 2)));
  }
  return bytes;
}

inline std::vector<std::uint32_t> parse_interactions(
    const std::string& value) {
  std::vector<std::uint32_t> result;
  std::size_t start = 0;
  while (start < value.size()) {
    const auto end = value.find(',', start);
    const auto field = value.substr(
        start, end == std::string::npos ? std::string::npos : end - start);
    result.push_back(static_cast<std::uint32_t>(
        std::stoul(field, nullptr, 16)));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return result;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open dialog vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("dialog vector file has no header");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    while (fields.size() < 8U) fields.emplace_back();
    if (fields.size() != 8U) {
      throw std::runtime_error("malformed dialog vector row");
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = static_cast<std::uint32_t>(
        std::stoul(fields[1], nullptr, 16));
    vector.mode = hex_byte(fields[2]);
    vector.x = static_cast<std::uint32_t>(
        std::stoul(fields[3], nullptr, 16));
    vector.y = static_cast<std::int32_t>(
        std::stoul(fields[4], nullptr, 16));
    vector.interactive = static_cast<std::int32_t>(
        std::stoul(fields[5], nullptr, 16));
    vector.text = parse_text(fields[6]);
    vector.interactions = parse_interactions(fields[7]);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.interaction_index = 0;
  current.tick_index = 0;
  current.pump_count = 0;
  current.interaction_count = 0;
  current.mode_action_count = 0;
  current.draws.clear();

  write_global_word_4b0772(0xBEEFU);
  write_global_byte_4ac63c_40b900(vector.mode);
  set_timing_tick_entry(&record_tick);
  set_timing_pump_entry(&record_pump);
  reset_dialog_text_dependencies();
  dialog_text_dependencies().interaction = &record_interaction;
  dialog_text_dependencies().draw = &record_draw;
  dialog_text_dependencies().mode_action = &record_mode_action;

  std::uint32_t result = 0;
  if (vector.operation == 0x42c858U) {
    result = set_dialog_action_word_42c858(
        static_cast<std::uint16_t>(vector.x));
  } else if (vector.operation == 0x42c8b0U) {
    initialize_fixed_text_layout_40e48a();
    const auto text = vector.text.empty()
        ? std::vector<std::uint8_t>{0U} : vector.text;
    result = static_cast<std::uint32_t>(render_dialog_text_42c8b0(
        vector.x, vector.y, text.data(), vector.interactive));
  } else {
    throw std::runtime_error("unknown dialog text operation");
  }

  std::ostringstream draws;
  for (std::size_t index = 0; index < current.draws.size(); ++index) {
    if (index != 0U) draws << ',';
    draws << current.draws[index];
  }
  return "name=" + vector.name + " result=" + hex32(result) +
         " word=" + hex32(read_global_word_4b0772()) +
         " interactions=" + std::to_string(current.interaction_count) +
         " modeActions=" + std::to_string(current.mode_action_count) +
         " ticks=" + std::to_string(current.tick_index) +
         " pumps=" + std::to_string(current.pump_count) +
         " draws=" + draws.str();
}

}  // namespace dialog_text_test_support
