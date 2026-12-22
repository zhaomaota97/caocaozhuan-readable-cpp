#pragma once

#include <caocao/native/action_dialog_quantity_apply.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_quantity_apply_test_support {

struct Vector {
  std::string name;
  std::uint8_t action{0};
  std::uint32_t cost{0};
  std::uint32_t current_before{0};
  std::uint32_t current_after{0};
  std::uint8_t binding_first{0};
  std::uint8_t binding_second{0};
  std::int32_t quantity{0};
  std::uint32_t window{0};
};

struct Output {
  std::string events;
  std::uint32_t state{0};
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
    if (fields.size() != 9U) return {};
    Vector vector;
    vector.name = fields[0];
    vector.action = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.cost = parse_hex(fields[2]);
    vector.current_before = parse_hex(fields[3]);
    vector.current_after = parse_hex(fields[4]);
    vector.binding_first =
        static_cast<std::uint8_t>(parse_hex(fields[5]));
    vector.binding_second =
        static_cast<std::uint8_t>(parse_hex(fields[6]));
    vector.quantity = static_cast<std::int32_t>(parse_hex(fields[7]));
    vector.window = parse_hex(fields[8]);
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
inline std::array<std::uint8_t, 3> selected{};

inline void append(const std::string& text) { events += text + ';'; }

inline std::uint8_t action_from_entry(const void* entry) {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(entry));
  return static_cast<std::uint8_t>((value - 0x004A1140U) / 0x19U);
}

inline std::uint32_t __fastcall condition(
    const void* entry, void*, std::uint32_t modifier) noexcept {
  append("cost:" + hex8(action_from_entry(entry)) + ':' +
         hex32(modifier) + ':' + hex32(current->cost));
  return current->cost;
}

inline std::uint32_t __fastcall current_value(const void*, void*) noexcept {
  const auto value =
      current_calls++ == 0 ? current->current_before : current->current_after;
  append("current:" + hex32(value));
  return value;
}

inline std::uint8_t __fastcall read_binding(
    const void*, void*, std::uint32_t action) noexcept {
  const auto value = binding_calls++ == 0 ? current->binding_first
                                           : current->binding_second;
  append("binding-read:" + hex8(action) + ':' + hex8(value));
  return value;
}

inline void __fastcall write_binding(
    void*, void*, std::uint32_t action, std::uint32_t value) noexcept {
  append("binding-write:" + hex8(action) + ':' + hex32(value));
}

inline void* __fastcall initialize_object(void* object, void*) noexcept {
  append("object-new");
  return object;
}

inline void __fastcall destroy_object(void*, void*) noexcept {
  append("object-destroy");
}
inline void __fastcall begin_capture(void*, void*) noexcept { append("begin"); }
inline void __fastcall end_capture(void*, void*) noexcept { append("end"); }
inline void __fastcall begin_update(void*, void*) noexcept {
  append("update-begin");
}
inline void __fastcall end_update(void*, void*) noexcept {
  append("update-end");
}

inline std::int32_t __fastcall calculate(
    void*, void*, void* window, std::uint32_t action, std::uint8_t factor,
    std::uint32_t flag) noexcept {
  append("calculate:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' + hex8(action) + ':' +
      hex8(factor) + ':' + hex32(flag) + ':' +
      hex32(static_cast<std::uint32_t>(current->quantity)));
  return current->quantity;
}

inline void __fastcall redraw(void*, void*, const void* record) noexcept {
  append("redraw:" + hex8(static_cast<const std::uint8_t*>(record)[0]));
}

inline void __fastcall remove(void*, void*, const void* record) noexcept {
  append("delete:" + hex8(static_cast<const std::uint8_t*>(record)[0]));
}

inline void __fastcall layout(void*, void*) noexcept { append("layout"); }

inline void __fastcall add(void*, void*, std::uint32_t value) noexcept {
  append("add:" + hex32(value));
}

inline std::int32_t __stdcall set_dialog_int(
    void* window, std::int32_t control, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  append("dialog:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(control)) + ':' + hex32(value) + ':' +
      hex32(static_cast<std::uint32_t>(signed_value)));
  return 1;
}

inline caocao::native::ActionDialogQuantityApplyDependencies dependencies() {
  return {
      &condition,
      &current_value,
      &read_binding,
      &initialize_object,
      &begin_capture,
      &calculate,
      &end_capture,
      &write_binding,
      &redraw,
      &begin_update,
      &remove,
      &layout,
      &end_update,
      &add,
      &set_dialog_int,
      &destroy_object,
  };
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline Output run(const Vector& vector) {
  current = &vector;
  events.clear();
  current_calls = 0;
  binding_calls = 0;
  selected = {vector.action, 1, 2};

  std::array<std::uint8_t, 0x40> receiver{};
  std::memcpy(receiver.data() + 0x0C, &vector.window,
              sizeof(vector.window));
  using namespace caocao::native;
  action_dialog_quantity_apply_dependencies() = dependencies();
  apply_action_dialog_quantity_46b479(
      receiver.data(), nullptr, selected.data());
  reset_action_dialog_quantity_apply_dependencies();
  return {events, fnv1a(receiver.data(), receiver.size())};
}

}  // namespace action_dialog_quantity_apply_test_support
