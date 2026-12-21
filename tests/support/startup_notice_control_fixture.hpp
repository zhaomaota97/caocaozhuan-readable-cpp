#pragma once

#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_attract_loop.hpp>
#include <caocao/native/startup_notice_control.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace startup_notice_control_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::string text;
  std::uint32_t transition_initial = 0;
  std::uint32_t transition_after = 0;
  std::uint32_t callee_result = 0;
  std::uint32_t count = 0;
  std::vector<std::uint32_t> poll_sequence;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::size_t poll_index = 0;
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

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty()
             ? 0U
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::uint32_t> parse_hex_sequence(
    const std::string& value) {
  std::vector<std::uint32_t> sequence;
  std::size_t start = 0;
  while (start < value.size()) {
    const auto comma = value.find(',', start);
    sequence.push_back(parse_hex(value.substr(
        start, comma == std::string::npos ? std::string::npos
                                          : comma - start)));
    if (comma == std::string::npos) break;
    start = comma + 1;
  }
  return sequence;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> columns;
    std::size_t start = 0;
    while (true) {
      const auto tab = line.find('\t', start);
      columns.push_back(line.substr(start, tab == std::string::npos
                                              ? std::string::npos
                                              : tab - start));
      if (tab == std::string::npos) break;
      start = tab + 1;
    }
    if (columns.size() != 7U && columns.size() != 8U) return {};
    const auto sequence = columns.size() == 8U
                              ? parse_hex_sequence(columns[7])
                              : std::vector<std::uint32_t>{};
    vectors.push_back({columns[0], parse_hex(columns[1]), columns[2],
                       parse_hex(columns[3]), parse_hex(columns[4]),
                       parse_hex(columns[5]), parse_hex(columns[6]),
                       sequence});
  }
  return vectors;
}

inline std::uint32_t checksum(const char* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash ^= static_cast<std::uint8_t>(bytes[index]);
    hash *= 0x01000193U;
  }
  return hash;
}

inline char* __cdecl observe_copy(
    char* destination, const char* source) noexcept {
  auto& current = context();
  const auto label =
      destination == caocao::native::action_text_buffer_4a1128().data()
          ? std::string("004a1128")
          : std::string("004b0758");
  auto* copied = caocao::native::string_copy_47fc7d(destination, source);
  current.events += "copy=" + label + ":source=";
  current.events += source == nullptr ? std::string("<null>") : source;
  current.events += ":checksum=" + hex32(checksum(destination, 0x16U)) + ';';
  return copied;
}

inline void append_text_event(
    const char* event, const std::array<char, 0x16>& buffer) noexcept {
  context().events += std::string(event) + ":text=" + buffer.data() + ';';
}

inline void __cdecl show_action_text(char* text) noexcept {
  (void)text;
  append_text_event(
      "notice=0047650f", caocao::native::action_text_buffer_4a1128());
}

inline void __cdecl show_notice_text(char* text) noexcept {
  (void)text;
  append_text_event(
      "notice=00476612", caocao::native::notice_text_buffer_4b0758());
}

inline std::uint32_t __cdecl dispatch_title_action(
    std::uint32_t mode) noexcept {
  context().events += "dispatch=0042f699:mode=" + hex32(mode) + ';';
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall wait_transition_event(
    void* receiver, void*, std::uint32_t argument) noexcept {
  const auto object = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  auto& current = context();
  std::uint32_t status = current.vector->transition_after;
  if (current.vector->operation == 0x0044C601U) {
    status = current.poll_index < current.vector->poll_sequence.size()
                 ? current.vector->poll_sequence[current.poll_index++]
                 : 0U;
    auto& state = caocao::native::fixed_scene_state_492f90();
    std::memcpy(state.data() + 0x08, &status, sizeof(status));
  } else {
    caocao::native::attract_transition_state_4abf9c() = status;
  }
  current.events += "event=004180c1:object=" + hex32(object) +
                    ":argument=" + hex32(argument) +
                    ":status=" + hex32(status) + ';';
  return current.vector->callee_result;
}

inline void __cdecl pump_message() noexcept {
  context().events += "pump=0047eac4;";
}

inline void install_dependencies() {
  caocao::native::startup_notice_control_dependencies() = {
      &observe_copy,
      &show_action_text,
      &show_notice_text,
      &dispatch_title_action,
      &wait_transition_event,
      &pump_message,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  auto& action = caocao::native::action_text_buffer_4a1128();
  auto& notice = caocao::native::notice_text_buffer_4b0758();
  auto& state = caocao::native::fixed_scene_state_492f90();
  action.fill(0);
  notice.fill(0);
  state.fill(0);
  std::memcpy(state.data() + 0x24, &vector.count, sizeof(vector.count));
  std::memcpy(state.data() + 0x08, &vector.transition_initial,
              sizeof(vector.transition_initial));
  current.poll_index = 0;
  caocao::native::attract_transition_state_4abf9c() =
      vector.transition_initial;
  install_dependencies();

  switch (vector.operation) {
    case 0x0040BB48U:
      caocao::native::route_action_text_40bb48(vector.text.c_str());
      break;
    case 0x0040BB78U:
      caocao::native::route_notice_text_40bb78(vector.text.c_str());
      break;
    case 0x0040BBA8U:
      caocao::native::wait_for_startup_transition_40bba8();
      break;
    case 0x0044C601U:
      caocao::native::poll_fixed_scene_count_44c601(
          reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(0x00492F90U)),
          nullptr);
      break;
    default:
      caocao::native::reset_startup_notice_control_dependencies();
      return {};
  }

  caocao::native::reset_startup_notice_control_dependencies();
  std::string result = "name=" + vector.name;
  result.push_back(' ');
  result.append("transition=");
  result.append(hex32(caocao::native::attract_transition_state_4abf9c()));
  result.push_back(' ');
  result.append("action_checksum=");
  result.append(hex32(checksum(action.data(), action.size())));
  result.push_back(' ');
  result.append("notice_checksum=");
  result.append(hex32(checksum(notice.data(), notice.size())));
  result.push_back(' ');
  result.append("events=");
  result.append(current.events);
  return result;
}

}  // namespace startup_notice_control_test_support
