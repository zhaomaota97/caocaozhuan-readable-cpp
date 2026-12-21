#pragma once

#include <caocao/native/dialog_control_actions.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_control_actions_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t window;
  std::uint32_t mode;
  std::uint32_t message;
  std::uint32_t wparam;
  std::uint32_t lparam;
  std::uint32_t quantity;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::string line;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::string name, operation, receiver, window, mode;
    std::string message, wparam, lparam, quantity;
    if (!(row >> name >> operation >> receiver >> window >> mode >>
          message >> wparam >> lparam >> quantity)) {
      continue;
    }
    result.push_back({
        name, parse_hex(operation), parse_hex(receiver), parse_hex(window),
        parse_hex(mode), parse_hex(message), parse_hex(wparam),
        parse_hex(lparam), parse_hex(quantity)});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

struct Context {
  const Vector* vector = nullptr;
  void* receiver = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t normalized_object(const void* object) {
  const auto& current = context();
  return object == current.receiver ? current.vector->receiver : value(object);
}

#if defined(_M_IX86)
inline void __fastcall record_dispatch(void* object, void*) noexcept {
  context().events += "dispatch:object=" + hex32(normalized_object(object)) +
      ":method=00000028;";
}
#else
inline void record_dispatch(void* object) noexcept {
  context().events += "dispatch:object=" + hex32(normalized_object(object)) +
      ":method=00000028;";
}
#endif

inline void __cdecl set_deadline(std::uint32_t amount) noexcept {
  context().events += "deadline:amount=" + hex32(amount) + ";";
}

inline void __cdecl wait_for_deadline() noexcept {
  context().events += "wait;";
}

inline void __cdecl play_sound(
    std::int32_t sound, std::int32_t restart) noexcept {
  context().events += "sound:value=" +
      hex32(static_cast<std::uint32_t>(sound)) + ":restart=" +
      hex32(static_cast<std::uint32_t>(restart)) + ";";
}

inline int __stdcall end_dialog(void* window, std::int32_t result) noexcept {
  context().events += "end-dialog:window=" + hex32(value(window)) +
      ":result=" + hex32(static_cast<std::uint32_t>(result)) + ";";
  return 1;
}

inline std::uint32_t __cdecl finalize_message(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  context().events += "finalize:object=" + hex32(normalized_object(object)) +
      ":message=" + hex32(message) + ":wparam=" + hex32(wparam) +
      ":lparam=" + hex32(lparam) + ";";
  return 0;
}

inline caocao::native::DialogControlDependencies test_dependencies() {
  return {&set_deadline, &wait_for_deadline, &play_sound, &end_dialog,
          &finalize_message};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  using namespace caocao::native;
  reset_dialog_control_dependencies();
  dialog_control_dependencies() = test_dependencies();

  alignas(8) std::array<std::uint8_t, 0x80> receiver_object{};
  alignas(8) std::array<std::uint8_t, 0x40> receiver_table{};
  const auto table_address = reinterpret_cast<std::uintptr_t>(
      receiver_table.data());
  auto method = reinterpret_cast<std::uintptr_t>(&record_dispatch);
  std::memcpy(receiver_table.data() + 0x28U, &method, sizeof(method));
  std::memcpy(receiver_object.data(), &table_address, sizeof(table_address));
  const auto window = static_cast<std::uintptr_t>(vector.window);
  std::memcpy(receiver_object.data() + 0x04U, &window, sizeof(window));
  std::memcpy(receiver_object.data() + 0x3cU, &vector.mode, sizeof(vector.mode));
  const auto quantity = static_cast<std::uint8_t>(vector.quantity);
  std::memcpy(receiver_object.data() + 0x40U, &quantity, sizeof(quantity));
  current.receiver = receiver_object.data();

  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x0046DB13U:
      handle_secondary_dialog_message_46db13(
          receiver_object.data(), nullptr, vector.message, vector.wparam,
          vector.lparam);
      break;
    case 0x0046DD05U:
      close_secondary_dialog_46dd05(receiver_object.data(), nullptr);
      break;
    case 0x0046E32EU:
      confirm_quantity_dialog_46e32e(receiver_object.data(), nullptr);
      break;
    default:
      break;
  }

  reset_dialog_control_dependencies();
  current.vector = nullptr;
  current.receiver = nullptr;
  std::string output = "name=";
  output += vector.name;
  output += " result=";
  output += hex32(result);
  output += " events=";
  output += current.events;
  return output;
}

}  // namespace dialog_control_actions_test_support
