#pragma once

#include <caocao/native/action_record_apply.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_record_apply_test_support {

struct Vector {
  std::string name;
  std::uint8_t action{0};
  std::uint32_t main_measure{0};
  std::uint32_t initial_current{0};
  std::uint32_t old_current{0};
  std::uint32_t new_current{0};
  std::uint8_t first_binding{0};
  std::uint8_t second_binding{0};
  std::int32_t quantity{0};
  std::int32_t row_count{0};
  std::array<std::uint8_t, 4> loop_action{};
  std::array<std::uint32_t, 4> loop_measure{};
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t offset = 0;
    while (true) {
      const auto tab = line.find('\t', offset);
      fields.push_back(line.substr(offset, tab - offset));
      if (tab == std::string::npos) break;
      offset = tab + 1;
    }
    if (fields.size() != 18U) return {};
    Vector vector;
    vector.name = fields[0];
    vector.action = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.main_measure = parse_hex(fields[2]);
    vector.initial_current = parse_hex(fields[3]);
    vector.old_current = parse_hex(fields[4]);
    vector.new_current = parse_hex(fields[5]);
    vector.first_binding = static_cast<std::uint8_t>(parse_hex(fields[6]));
    vector.second_binding = static_cast<std::uint8_t>(parse_hex(fields[7]));
    vector.quantity = static_cast<std::int32_t>(parse_hex(fields[8]));
    vector.row_count = static_cast<std::int32_t>(parse_hex(fields[9]));
    for (std::size_t index = 0; index < 4U; ++index) {
      vector.loop_action[index] =
          static_cast<std::uint8_t>(parse_hex(fields[10 + index * 2]));
      vector.loop_measure[index] = parse_hex(fields[11 + index * 2]);
    }
    result.push_back(vector);
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(2)
         << (value & 0xFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline const Vector* current = nullptr;
inline std::string events;
inline int current_calls = 0;
inline int binding_calls = 0;
inline std::array<std::uint8_t, 1> record{};
inline std::array<std::array<std::uint8_t, 1>, 4> loop_records{};

inline void append(const std::string& text) { events += text + ';'; }

inline std::uint8_t action_from_table_entry(const void* entry) {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(entry));
  return static_cast<std::uint8_t>((value - 0x004A1140U) / 0x19U);
}

inline std::uint32_t measure(const void* entry) noexcept {
  const auto action = action_from_table_entry(entry);
  std::uint32_t value = 0;
  if (action == current->action) value = current->main_measure;
  for (std::size_t index = 0; index < 4U; ++index) {
    if (action == current->loop_action[index]) {
      value = current->loop_measure[index];
    }
  }
  append("measure:" + hex8(action) + ':' + hex32(value));
  return value;
}

inline std::uint32_t consume_current(const void*) noexcept {
  const auto call = current_calls++;
  const auto value = call == 0 ? current->initial_current
      : (call == 1 ? current->old_current : current->new_current);
  append("current:" + hex32(value));
  return value;
}

inline std::uint8_t read_binding(
    const void*, std::uint32_t action) noexcept {
  const auto call = binding_calls++;
  const auto value = call == 0 ? current->first_binding
                               : current->second_binding;
  append("binding-read:" + hex8(action) + ':' + hex8(value));
  return value;
}

inline void write_binding(
    void*, std::uint32_t action, std::uint32_t value) noexcept {
  append("binding-write:" + hex8(action) + ':' + hex32(value));
}

inline void subtract(void*, std::uint32_t amount) noexcept {
  append("subtract:" + hex32(amount));
}

inline void* initialize_object(void* object) noexcept {
  append("object-new");
  return object;
}

inline void destroy_object(void*) noexcept { append("object-destroy"); }
inline void begin_capture(void*) noexcept { append("begin"); }
inline void end_capture(void*) noexcept { append("end"); }

inline std::int32_t calculate(
    void*, std::uintptr_t window, std::uint32_t action,
    std::uint8_t factor, std::uint32_t flag) noexcept {
  append("calculate:" + hex32(static_cast<std::uint32_t>(window)) + ':' +
         hex8(action) + ':' + hex8(factor) + ':' + hex32(flag) + ':' +
         hex32(static_cast<std::uint32_t>(current->quantity)));
  return current->quantity;
}

inline std::int32_t count(void*) noexcept {
  append("count:" + hex32(static_cast<std::uint32_t>(current->row_count)));
  return current->row_count;
}

inline const std::uint8_t* select(
    void*, std::int32_t index) noexcept {
  const auto safe = index >= 0 && index < 4 ? index : 0;
  append("select:" + hex32(static_cast<std::uint32_t>(index)) + ':' +
         hex8(loop_records[static_cast<std::size_t>(safe)][0]));
  return loop_records[static_cast<std::size_t>(safe)].data();
}

inline void send_select(std::uintptr_t window, std::int32_t index) noexcept {
  append("send:" + hex32(static_cast<std::uint32_t>(window)) + ':' +
         hex32(static_cast<std::uint32_t>(index)) + ':' +
         hex32(static_cast<std::uint32_t>(index)));
}

inline void set_total(std::uintptr_t dialog, std::uint32_t value) noexcept {
  append("dialog:" + hex32(static_cast<std::uint32_t>(dialog)) + ':' +
         hex32(value));
}

inline void redraw(void*, const std::uint8_t* value) noexcept {
  append("redraw:" + hex8(value[0]));
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  current_calls = 0;
  binding_calls = 0;
  record[0] = vector.action;
  for (std::size_t index = 0; index < 4U; ++index) {
    loop_records[index][0] = vector.loop_action[index];
  }

  std::array<std::uint8_t, 0x40> receiver{};
  const std::uint32_t dialog = 0x11111111U;
  const std::uint32_t control = 0x22222222U;
  std::memcpy(receiver.data() + 0x0C, &dialog, sizeof(dialog));
  std::memcpy(receiver.data() + 0x10, &control, sizeof(control));

  caocao::native::action_record_apply_dependencies() = {
      &measure,
      &consume_current,
      &read_binding,
      &write_binding,
      &subtract,
      &initialize_object,
      &destroy_object,
      &begin_capture,
      &end_capture,
      &calculate,
      &count,
      &select,
      &send_select,
      &set_total,
      &redraw,
  };
  const auto result = caocao::native::apply_action_record_4688eb(
      receiver.data(), nullptr, record.data());
  caocao::native::reset_action_record_apply_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

}  // namespace action_record_apply_test_support
