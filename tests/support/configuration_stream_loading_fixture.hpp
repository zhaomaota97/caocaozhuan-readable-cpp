#pragma once

#include <caocao/native/configuration_stream_loading.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace configuration_stream_loading_test_support {

constexpr std::uintptr_t kEntryTable = 0x004A1140U;

struct Vector {
  std::string name;
  bool group = false;
  std::uint32_t seed = 0;
  std::uint32_t pattern = 0;
  std::uint32_t abort_position = 0xFFFFFFFFU;
  std::uint32_t average_level = 0;
  std::uint32_t record_available = 0;
  std::uint32_t record_ready = 0;
  std::uint32_t editor_mode = 0;
  std::uint32_t band = 0;
  std::uint32_t record_byte_18 = 0;
  std::uint32_t action_level_first = 0;
  std::uint32_t action_level_second = 0;
  std::uint32_t text_value = 0;
};

inline std::uint32_t parse_number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 0));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream input(path);
  std::string line;
  std::vector<Vector> vectors;
  if (!std::getline(input, line)) return vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::array<std::string, 14> fields{};
    for (auto& field : fields) std::getline(row, field, '\t');
    Vector vector;
    vector.name = fields[0];
    vector.group = fields[1] == "group";
    vector.seed = parse_number(fields[2]);
    vector.pattern = parse_number(fields[3]);
    vector.abort_position = parse_number(fields[4]);
    vector.average_level = parse_number(fields[5]);
    vector.record_available = parse_number(fields[6]);
    vector.record_ready = parse_number(fields[7]);
    vector.editor_mode = parse_number(fields[8]);
    vector.band = parse_number(fields[9]);
    vector.record_byte_18 = parse_number(fields[10]);
    vector.action_level_first = parse_number(fields[11]);
    vector.action_level_second = parse_number(fields[12]);
    vector.text_value = parse_number(fields[13]);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::vector<std::uint32_t> generate_reads(const Vector& vector) {
  std::vector<std::uint32_t> reads;
  if (!vector.group) {
    std::uint32_t identity = 0x10U + vector.seed % 0x30U;
    std::uint32_t secondary = 0U;
    std::uint32_t condition = 1U;
    std::uint32_t tail = 2U;
    if (vector.pattern == 1U) {
      secondary = 0xFFFFU;
      condition = 0xFFFFU;
    } else if (vector.pattern == 2U) {
      identity = 0xFFFFU;
    } else if (vector.pattern == 3U) {
      identity = 0x68U;
    } else if (vector.pattern == 4U) {
      identity = 0x67U;
      secondary = 2U;
      condition = 0xFFFFU;
      tail = 0xFFFFU;
    }
    reads = {identity, secondary, condition, tail};
    if (vector.abort_position < reads.size()) reads[vector.abort_position] = 0x8000U;
    return reads;
  }

  std::array<std::uint32_t, 3> identities = {
      0x10U + vector.seed % 0x20U,
      0x30U + vector.seed % 0x20U,
      0x50U + vector.seed % 0x10U,
  };
  std::array<std::uint32_t, 3> parameters = {0U, 3U, 0xFFFFU};
  std::uint32_t condition = 1U;
  if (vector.pattern == 1U) {
    identities = {0xFFFFU, 0xFFFFU, 0xFFFFU};
  } else if (vector.pattern == 2U) {
    parameters = {0xFFFFU, 0xFFFFU, 0xFFFFU};
  } else if (vector.pattern == 3U) {
    condition = 0xFFFFU;
  } else if (vector.pattern == 4U) {
    identities = {0xABCD0010U, 0x12340020U, 0xFFFF0067U};
  } else if (vector.pattern == 5U) {
    identities[2] = 0xFFFFU;
  }
  reads = {
      0x11000000U + vector.seed,
      identities[0], parameters[0], identities[1], parameters[1],
      identities[2], parameters[2], condition,
  };
  if (vector.abort_position < reads.size()) {
    reads[vector.abort_position] = vector.abort_position == 0 ? 0x80000000U
                                                             : 0x8000U;
  }
  return reads;
}

struct Context {
  const Vector* vector = nullptr;
  std::vector<std::uint32_t> reads;
  std::size_t read_index = 0;
  std::size_t action_level_index = 0;
  std::string events;
};

inline Context& context() {
  static Context state;
  return state;
}

inline void observe(const std::string& event) {
  auto& events = context().events;
  if (!events.empty()) events += ';';
  events += event;
}

inline std::string value(std::uint32_t number) {
  return std::to_string(number);
}

inline std::string offset(std::uintptr_t record) {
  return value(static_cast<std::uint32_t>(record - kEntryTable));
}

inline std::uint32_t __fastcall read_packed(
    void*, void*, std::uint32_t selector) noexcept {
  auto& state = context();
  const auto selected = state.read_index < state.reads.size()
                            ? state.reads[state.read_index]
                            : 0x8000U;
  ++state.read_index;
  observe("r=" + value(selector) + ":" + value(selected));
  return selected;
}

inline std::uint8_t __cdecl average_record_level() noexcept {
  const auto selected =
      static_cast<std::uint8_t>(context().vector->average_level);
  observe("n=" + value(selected));
  return selected;
}

inline std::uint32_t __cdecl record_is_available(
    std::uintptr_t record) noexcept {
  const auto selected = context().vector->record_available;
  observe("a=" + offset(record) + ":" + value(selected));
  return selected;
}

inline std::uint32_t __cdecl record_uses_early_value(
    std::uintptr_t record) noexcept {
  const auto selected = context().vector->record_ready;
  observe("e=" + offset(record) + ":" + value(selected));
  return selected;
}

inline std::uint32_t __cdecl editor_mode_is_three() noexcept {
  const auto selected = context().vector->editor_mode;
  observe("m=" + value(selected));
  return selected;
}

inline std::uint32_t __cdecl record_text(std::uint32_t identity) noexcept {
  const auto selected = context().vector->text_value;
  observe("t=" + value(identity) + ":" + value(selected));
  return selected;
}

inline void __cdecl show_unit_message(
    std::uint32_t mode, std::uintptr_t text, std::uint32_t text_value) noexcept {
  observe("s=" + value(mode) + ":" + value(static_cast<std::uint32_t>(text)) +
          ":" + value(text_value));
}

inline std::uint8_t __cdecl record_state_band(
    std::uintptr_t record) noexcept {
  const auto selected = static_cast<std::uint8_t>(context().vector->band);
  observe("b=" + offset(record) + ":" + value(selected));
  return selected;
}

inline std::uint8_t __cdecl adjust_record(std::uint32_t identity) noexcept {
  observe("j=" + value(identity));
  return 0U;
}

inline std::uint8_t __cdecl insert_request(
    std::uint8_t identity, std::uint8_t selection_x,
    std::uint8_t selection_y) noexcept {
  observe("i=" + value(identity) + ":" + value(selection_x) + ":" +
          value(selection_y));
  return 0U;
}

inline void __cdecl commit_item(
    std::uint32_t identity, std::uint8_t amount, std::uint32_t show_item,
    std::uint32_t target_identity, std::uint32_t play_secondary) noexcept {
  observe("c=" + value(identity) + ":" + value(amount) + ":" +
          value(show_item) + ":" + value(target_identity) + ":" +
          value(play_secondary));
}

inline std::uint8_t __cdecl record_byte_18(
    std::uintptr_t record) noexcept {
  const auto selected =
      static_cast<std::uint8_t>(context().vector->record_byte_18);
  observe("h=" + offset(record) + ":" + value(selected));
  return selected;
}

inline void __cdecl write_configuration_block(
    std::uint32_t selector, std::uint8_t selected) noexcept {
  observe("w=" + value(selector) + ":" + value(selected));
}

inline std::uint8_t __cdecl action_level_byte(
    std::uintptr_t record) noexcept {
  auto& state = context();
  const auto selected = static_cast<std::uint8_t>(
      state.action_level_index == 0 ? state.vector->action_level_first
                                   : state.vector->action_level_second);
  ++state.action_level_index;
  observe("o=" + value(static_cast<std::uint32_t>(record)) + ":" +
          value(selected));
  return selected;
}

inline void __cdecl render_transition(
    std::uint32_t reward, const std::uint8_t* slots,
    std::int32_t alternate_path) noexcept {
  observe("p=" + value(reward) + ":" + value(slots[0]) + "," +
          value(slots[1]) + "," + value(slots[2]) + ":" +
          value(static_cast<std::uint32_t>(alternate_path)));
}

inline void __cdecl set_transition(std::uint32_t reward) noexcept {
  observe("u=" + value(reward));
}

inline std::string hex32(std::uint32_t number) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << number;
  return stream.str();
}

inline std::string run(const Vector& vector) {
  auto& state = context();
  state.vector = &vector;
  state.reads = generate_reads(vector);
  state.read_index = 0;
  state.action_level_index = 0;
  state.events.clear();
  caocao::native::configuration_stream_loading_dependencies() = {
      &read_packed,
      &average_record_level,
      &record_is_available,
      &record_uses_early_value,
      &editor_mode_is_three,
      &record_text,
      &show_unit_message,
      &record_state_band,
      &adjust_record,
      &insert_request,
      &commit_item,
      &record_byte_18,
      &write_configuration_block,
      &action_level_byte,
      &render_transition,
      &set_transition,
  };
  std::uint32_t stream = 0xC0DEC0DEU;
  const auto result = vector.group
      ? caocao::native::configure_unit_group_from_stream(&stream)
      : caocao::native::configure_single_unit_from_stream(&stream);
  caocao::native::reset_configuration_stream_loading_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" + state.events;
}

}  // namespace configuration_stream_loading_test_support
