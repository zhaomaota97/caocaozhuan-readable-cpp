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

namespace action_dialog_setup_test_support {

struct Vector {
  std::string name;
  std::uint32_t window{0};
  std::uint32_t mode{0};
  std::uint32_t high{0};
};

struct Context {
  const Vector* vector{nullptr};
  const void* receiver{nullptr};
  std::string events;
};

struct Output {
  std::string events;
  std::uint32_t state{0};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (row.size() != 0U && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string window;
    std::string mode;
    std::string high;
    fields >> vector.name >> window >> mode >> high;
    vector.window = parse_hex(window);
    vector.mode = parse_hex(mode);
    vector.high = parse_hex(high);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::intptr_t lparam) noexcept {
  context().events += "send=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' + hex32(message) + ':' +
      hex32(wparam) + ':' + hex32(static_cast<std::uint32_t>(lparam)) + ';';
  return 0x76543210;
}

inline void* __stdcall set_focus(void* window) noexcept {
  context().events += "focus=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x24681357U));
}

inline void __fastcall initialize_list(
    void* receiver, void*, std::uint32_t count, const void* values) noexcept {
  context().events += "init=" + hex32(count) + ':';
  const auto* bytes = static_cast<const std::uint8_t*>(values);
  for (std::uint32_t index = 0; index < count * 4U; ++index) {
    context().events += hex32(bytes[index]).substr(6);
  }
  context().events += "receiver=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver) -
      reinterpret_cast<std::uintptr_t>(context().receiver))) + ';';
}

inline void __fastcall reset_menu(void*, void*) noexcept {
  context().events += "reset=1;";
}

inline std::int32_t __fastcall fill_records(
    void* receiver, void*, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(records) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
  context().events += "records=" + hex32(offset) + ':' + hex32(filter) + ':' +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          predicate))) + ':' + hex32(static_cast<std::uint32_t>(fill_values)) +
      ";records-receiver=" + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver) -
          reinterpret_cast<std::uintptr_t>(context().receiver))) + ';';
  return 0x1234;
}

inline void __fastcall set_current(
    void*, void*, std::int32_t value, std::int32_t condition) noexcept {
  context().events += "current=" + hex32(static_cast<std::uint32_t>(value)) +
      ':' + hex32(static_cast<std::uint32_t>(condition)) + ';';
}

inline void __fastcall layout(void*, void*) noexcept {
  context().events += "layout=1;";
}

inline void __fastcall fill_commands(void* receiver, void*, void* records) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(records) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
  context().events += "commands=" + hex32(offset) + ";commands-receiver=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver) -
          reinterpret_cast<std::uintptr_t>(context().receiver))) + ';';
}

inline std::int32_t __fastcall fill_action_records(
    void* receiver, void*, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept {
  const auto record_offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(records) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
  context().events += "actions=" + hex32(record_offset) + ':' + hex32(filter) +
      ':' + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(predicate))) + ':' +
      hex32(static_cast<std::uint32_t>(fill_values)) + ";actions-receiver=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver) -
          reinterpret_cast<std::uintptr_t>(context().receiver))) + ';';
  return 0x5678;
}

inline std::int32_t __fastcall fill_selection_records(
    void* receiver, void*, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept {
  const auto record_offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(records) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
  context().events += "selection=" + hex32(record_offset) + ':' +
      hex32(filter) + ':' + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(predicate))) + ':' +
      hex32(static_cast<std::uint32_t>(fill_values)) + ";selection-receiver=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver) -
          reinterpret_cast<std::uintptr_t>(context().receiver))) + ';';
  return 0x6789;
}

inline std::int32_t __fastcall fill_class_selection_records(
    void* receiver, void*, void* records, std::uint32_t filter,
    const void* predicate) noexcept {
  const auto record_offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(records) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
  context().events += "classes=" + hex32(record_offset) + ':' +
      hex32(filter) + ':' + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(predicate))) + ";classes-receiver=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver) -
          reinterpret_cast<std::uintptr_t>(context().receiver))) + ';';
  return 0x789a;
}

inline caocao::native::ActionDialogSetupDependencies dependencies() {
  return {&send_message, &set_focus, &initialize_list, &reset_menu,
          &fill_records, &set_current, &fill_commands, &layout,
          &fill_action_records, &fill_selection_records,
          &fill_class_selection_records};
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline Output run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x700> object;
  object.fill(0xa5U);
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x10U) = vector.window;
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x14U) = vector.high;
  object[0x14U] = static_cast<std::uint8_t>(vector.mode);
  auto& current = context();
  current.vector = &vector;
  current.receiver = object.data();
  current.events.clear();
  using namespace caocao::native;
  action_dialog_setup_dependencies() = dependencies();
  finish_action_dialog_setup(object.data(), nullptr);
  reset_action_dialog_setup_dependencies();
  return {current.events, fnv1a(object.data() + 0x10U, 0x100U)};
}

inline Output run_role_reset(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x700> object;
  object.fill(0xa5U);
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x10U) = vector.window;
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x14U) = vector.high;
  object[0x14U] = static_cast<std::uint8_t>(vector.mode);
  auto& current = context();
  current.vector = &vector;
  current.receiver = object.data();
  current.events.clear();
  using namespace caocao::native;
  action_dialog_setup_dependencies() = dependencies();
  reset_action_dialog_records(object.data(), nullptr);
  reset_action_dialog_setup_dependencies();
  return {current.events, fnv1a(object.data() + 0x10U, 0x100U)};
}

inline Output run_command_reset(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x700> object;
  object.fill(0xa5U);
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x10U) = vector.window;
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x14U) = vector.high;
  object[0x14U] = static_cast<std::uint8_t>(vector.mode);
  auto& current = context();
  current.vector = &vector;
  current.receiver = object.data();
  current.events.clear();
  using namespace caocao::native;
  action_dialog_setup_dependencies() = dependencies();
  reset_action_dialog_commands(object.data(), nullptr);
  reset_action_dialog_setup_dependencies();
  return {current.events, fnv1a(object.data() + 0x10U, 0x100U)};
}

inline Output run_record_order(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x700> object;
  object.fill(0xa5U);
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x10U) = vector.window;
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x14U) = vector.high;
  object[0x14U] = static_cast<std::uint8_t>(vector.mode);
  auto& current = context();
  current.vector = &vector;
  current.receiver = object.data();
  current.events.clear();
  using namespace caocao::native;
  action_dialog_setup_dependencies() = dependencies();
  initialize_action_dialog_record_order(object.data(), nullptr);
  reset_action_dialog_setup_dependencies();
  return {current.events, fnv1a(object.data() + 0x10U, 0x100U)};
}

}  // namespace action_dialog_setup_test_support
