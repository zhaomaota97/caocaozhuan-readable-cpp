#pragma once

#include <caocao/native/action_dialog_command_finish.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_dialog_command_finish_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation{0};
  std::uint32_t window{0};
  std::uint32_t mode{0};
  std::uint32_t high{0};
  std::uint32_t visible{0};
  std::uint32_t argument{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::uint8_t* receiver{nullptr};
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline void event(const std::string& value) {
  context().events += value + ';';
}

inline std::uint32_t offset(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline std::uint32_t fnv1a(const std::uint8_t* data, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ data[index]) * 0x01000193U;
  }
  return hash;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    std::string operation;
    std::string window;
    std::string mode;
    std::string high;
    std::string visible;
    std::string argument;
    Vector vector;
    fields >> vector.name >> operation >> window >> mode >> high >> visible >>
        argument;
    vector.operation = parse_hex(operation);
    vector.window = parse_hex(window);
    vector.mode = parse_hex(mode);
    vector.high = parse_hex(high);
    vector.visible = parse_hex(visible);
    vector.argument = parse_hex(argument);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::intptr_t lparam) noexcept {
  event("send=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' + hex32(message) + ':' +
      hex32(wparam) + ':' +
      hex32(static_cast<std::uint32_t>(lparam)));
  return 0x76543210;
}

inline void __fastcall initialize_list(
    void* receiver, void*, std::uint32_t count,
    const std::uint32_t* values) noexcept {
  std::string text = "init=" + hex32(count & 0xffU) + ':';
  const auto* bytes = reinterpret_cast<const std::uint8_t*>(values);
  for (std::uint32_t index = 0; index < (count & 0xffU) * 4U; ++index) {
    text += hex32(bytes[index]).substr(6);
  }
  text += "receiver=" + hex32(offset(receiver));
  event(text);
}

inline void __fastcall reset_menu(void*, void*) noexcept {
  event("reset=1");
}

inline std::int32_t __fastcall fill_commands(
    void* receiver, void*, void* records) noexcept {
  event("commands=" + hex32(offset(records)) + ":receiver=" +
        hex32(offset(receiver)));
  return 0x1234;
}

inline std::int32_t __fastcall fill_current_class_commands(
    void* receiver, void*, void* records) noexcept {
  event("class-commands=" + hex32(offset(records)) + ":receiver=" +
        hex32(offset(receiver)));
  return 0x5678;
}

inline void __fastcall set_current(
    void*, void*, std::int32_t value, std::int32_t condition) noexcept {
  event("current=" + hex32(static_cast<std::uint32_t>(value)) + ':' +
        hex32(static_cast<std::uint32_t>(condition)));
}

inline void __fastcall layout(void* receiver, void*) noexcept {
  event("layout=1:receiver=" + hex32(offset(receiver)));
}

inline void __cdecl finish_line_layout(
    std::uint32_t image, void* owner_window,
    void* action_window) noexcept {
  event("line=" + hex32(image) + ':' +
        hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(owner_window))) + ':' +
        hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(action_window))));
}

inline std::int32_t __stdcall is_window_visible(void* window) noexcept {
  event("visible=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(context().vector->visible));
  return static_cast<std::int32_t>(context().vector->visible);
}

inline void* __fastcall look_up_window(void* object, void*) noexcept {
  const auto relative = object == nullptr ? 0U : offset(object);
  event("lookup=" + hex32(relative));
  return context().receiver + relative;
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  event("show=" + hex32(offset(window)) + ':' +
        hex32(static_cast<std::uint32_t>(command)));
  return 1;
}

inline void __fastcall play_sound(
    void*, void*, std::int32_t sound) noexcept {
  event("sound=fixed:" + hex32(static_cast<std::uint32_t>(sound)));
}

inline void install_dependencies() {
  using namespace caocao::native;
  action_dialog_command_finish_dependencies() = {
      &send_message,
      &initialize_list,
      &reset_menu,
      &fill_commands,
      &fill_current_class_commands,
      &set_current,
      &layout,
      &finish_line_layout,
  };
  action_dialog_command_visibility_dependencies() = {
      &is_window_visible,
      &look_up_window,
      &show_window,
      &play_sound,
  };
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x1000> object;
  object.fill(0xa5U);
  const auto owner = vector.window + 0x0cU;
  const auto action = vector.window;
  const auto command = vector.window + 0x50U;
  std::memcpy(object.data() + 0x0cU, &owner, sizeof(owner));
  std::memcpy(object.data() + 0x10U, &action, sizeof(action));
  std::memcpy(object.data() + 0x14U, &vector.high, sizeof(vector.high));
  object[0x14U] = static_cast<std::uint8_t>(vector.mode);
  std::memcpy(object.data() + 0x50U, &command, sizeof(command));
  std::memcpy(object.data() + 0x54U, &vector.visible, sizeof(vector.visible));
  object[0x58U] = static_cast<std::uint8_t>(vector.mode >> 8U);

  auto& current = context();
  current.vector = &vector;
  current.receiver = object.data();
  current.events.clear();
  install_dependencies();

  using namespace caocao::native;
  switch (vector.operation) {
    case 0x00467e57U:
      finish_action_dialog_with_three_commands(object.data(), nullptr);
      break;
    case 0x00468028U:
      finish_action_dialog_with_four_commands(object.data(), nullptr);
      break;
    case 0x004682d6U:
      switch_action_dialog_visibility(
          object.data(), nullptr, vector.argument);
      break;
    case 0x00468b3eU:
      finish_action_dialog_with_five_commands(object.data(), nullptr);
      break;
    default:
      throw std::runtime_error("unknown action-dialog finish operation");
  }

  reset_action_dialog_command_finish_dependencies();
  reset_action_dialog_command_visibility_dependencies();
  const auto state = fnv1a(object.data() + 0x10U, 0x100U);
  return "name=" + vector.name + " events=" + current.events +
         "state=" + hex32(state);
}

}  // namespace action_dialog_command_finish_test_support
