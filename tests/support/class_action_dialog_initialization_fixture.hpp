#pragma once

#include <caocao/native/action_dialog_setup.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace class_action_dialog_initialization_test_support {

struct Vector {
  std::string name;
  std::uint32_t window = 0;
  std::uint32_t mode = 0;
  std::uint32_t high = 0;
  std::uint32_t selection_result = 0;
  std::uint32_t class_base = 0;
  std::uint32_t class_step = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint8_t* receiver = nullptr;
  std::string events;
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

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::string window;
    std::string mode;
    std::string high;
    std::string selection_result;
    std::string class_base;
    std::string class_step;
    fields >> vector.name >> window >> mode >> high >> selection_result >>
        class_base >> class_step;
    vector.window = parse_hex(window);
    vector.mode = parse_hex(mode);
    vector.high = parse_hex(high);
    vector.selection_result = parse_hex(selection_result);
    vector.class_base = parse_hex(class_base);
    vector.class_step = parse_hex(class_step);
    std::getline(fields, vector.expected);
    if (!vector.expected.empty() && vector.expected.front() == ' ') {
      vector.expected.erase(vector.expected.begin());
    }
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline std::uint32_t offset_from_receiver(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline void trace(const std::string& event) {
  context().events += event + ';';
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::intptr_t lparam) noexcept {
  trace("send:" + hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(window))) + ':' +
        hex32(message) + ':' + hex32(wparam) + ':' +
        hex32(static_cast<std::uint32_t>(lparam)));
  return 0x76543210;
}

inline void* __stdcall set_focus(void* window) noexcept {
  trace("focus:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))));
  return nullptr;
}

inline void __fastcall initialize_list(
    void* receiver, void*, std::uint32_t count, const void* values) noexcept {
  (void)values;
  trace("assign:" + hex32(offset_from_receiver(receiver)) + ':' +
        hex32(count));
}

inline void __fastcall reset_menu(void* receiver, void*) noexcept {
  trace("reset:" + hex32(offset_from_receiver(receiver)));
}

inline std::int32_t __fastcall unused_action_records(
    void*, void*, void*, std::uint32_t, const void*,
    std::int32_t) noexcept {
  return 0;
}

inline std::int32_t __fastcall fill_selection_records(
    void* receiver, void*, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept {
  trace("selection:" + hex32(offset_from_receiver(records)) + ':' +
        hex32(filter) + ':' +
        hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(predicate))) + ':' +
        hex32(static_cast<std::uint32_t>(fill_values)) + ':' +
        hex32(offset_from_receiver(receiver)));
  return static_cast<std::int32_t>(context().vector->selection_result);
}

inline void __fastcall set_current(
    void* receiver, void*, std::int32_t value,
    std::int32_t condition) noexcept {
  trace("current:" + hex32(offset_from_receiver(receiver)) + ':' +
        hex32(static_cast<std::uint32_t>(value)) + ':' +
        hex32(static_cast<std::uint32_t>(condition)));
}

inline std::int32_t __fastcall fill_class_selection_records(
    void* receiver, void*, void* records, std::uint32_t filter,
    const void* predicate) noexcept {
  trace("class:" + hex32(offset_from_receiver(records)) + ':' +
        hex32(filter) + ':' +
        hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(predicate))) + ':' +
        hex32(offset_from_receiver(receiver)));
  const auto result = context().vector->class_base +
                      filter * context().vector->class_step;
  return static_cast<std::int32_t>(result);
}

inline void __fastcall fill_commands(void*, void*, void*) noexcept {}

inline void __fastcall layout(void* receiver, void*) noexcept {
  trace("layout:" + hex32(offset_from_receiver(receiver)));
}

inline std::int32_t __fastcall populate_action_records(
    void*, void*, void*, std::uint32_t, const void*,
    std::int32_t) noexcept {
  return 0;
}

inline caocao::native::ActionDialogSetupDependencies dependencies() {
  return {&send_message, &set_focus, &initialize_list, &reset_menu,
          &unused_action_records, &set_current, &fill_commands, &layout,
          &populate_action_records, &fill_selection_records,
          &fill_class_selection_records};
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x1000> object;
  object.fill(0xA5U);
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x10U) = vector.window;
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x14U) = vector.high;
  object[0x14U] = static_cast<std::uint8_t>(vector.mode);
  auto& current = context();
  current.vector = &vector;
  current.receiver = object.data();
  current.events.clear();

  caocao::native::action_dialog_setup_dependencies() = dependencies();
  caocao::native::initialize_class_action_dialog_records(
      object.data(), nullptr);
  caocao::native::reset_action_dialog_setup_dependencies();

  return "name=" + vector.name + " events=" +
         hex32(fnv1a(
             reinterpret_cast<const std::uint8_t*>(current.events.data()),
             current.events.size())) +
         " state=" + hex32(fnv1a(object.data(), object.size()));
}

}  // namespace class_action_dialog_initialization_test_support
