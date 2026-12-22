#pragma once

#include <caocao/native/simple_dialog_forwarders.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace simple_dialog_forwarders_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t window;
  std::uint32_t byte0;
  std::uint32_t byte1;
  std::uint32_t argument0;
  std::uint32_t argument1;
  std::uint32_t global_window;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::string name;
    std::string operation;
    std::string receiver;
    std::string window;
    std::string byte0;
    std::string byte1;
    std::string argument0;
    std::string argument1;
    std::string global_window;
    if (!(row >> name >> operation >> receiver >> window >> byte0 >> byte1 >>
          argument0 >> argument1 >> global_window)) {
      continue;
    }
    result.push_back({name, parse_hex(operation), parse_hex(receiver),
                      parse_hex(window), parse_hex(byte0), parse_hex(byte1),
                      parse_hex(argument0), parse_hex(argument1),
                      parse_hex(global_window)});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  void* receiver = nullptr;
  const void* bytes = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uint32_t normalized_receiver(const void* pointer) {
  return pointer == context().receiver
             ? context().vector->receiver : value(pointer);
}

inline std::uint32_t normalized_dispatch_first(std::uint32_t packed) {
  const auto pointer = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().bytes));
  return packed == ((pointer & 0xFFFFFF00U) | context().vector->byte0)
             ? context().vector->byte0 : packed;
}

inline void __fastcall reset_simple_dialog_forwarders(
    void* receiver, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  context().events += "reset:object=" + hex32(normalized_receiver(receiver)) +
      ":first=" + hex32(first) + ":second=" + hex32(second) +
      ":third=" + hex32(third) + ";";
}

inline void __fastcall update_simple_dialog_forwarder_dependencies(
    void* receiver, void*, std::uint32_t value) noexcept {
  context().events += "update:object=" + hex32(normalized_receiver(receiver)) +
      ":value=" + hex32(value) + ";";
}

inline int __stdcall end_dialog(void* window, int result) noexcept {
  context().events += "end-dialog:window=" + hex32(value(window)) +
      ":result=" + hex32(static_cast<std::uint32_t>(result)) + ";";
  return 1;
}

inline void __fastcall dispatch_simple_dialog_forwarder_dependencies_slot_1(
    void* receiver, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth) noexcept {
  context().events += "dispatch:object=" + hex32(normalized_receiver(receiver)) +
      ":first=" + hex32(normalized_dispatch_first(first)) +
      ":second=" + hex32(second) +
      ":third=" + hex32(third) + ":fourth=" + hex32(fourth) + ";";
}

inline void __fastcall dispatch_simple_dialog_forwarder_dependencies_slot_2(
    void* receiver, void*, std::uint32_t window,
    const std::uint32_t* values) noexcept {
  context().events += "window-pair:object=" +
      hex32(normalized_receiver(receiver)) + ":window=" + hex32(window) +
      ":first=" + hex32(values[0]) + ":second=" + hex32(values[1]) + ";";
}

inline caocao::native::SimpleDialogForwarderDependencies test_dependencies() {
  return {&reset_simple_dialog_forwarders, &update_simple_dialog_forwarder_dependencies, &end_dialog, &dispatch_simple_dialog_forwarder_dependencies_slot_1,
          &dispatch_simple_dialog_forwarder_dependencies_slot_2};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  using namespace caocao::native;
  reset_simple_dialog_forwarder_dependencies();
  simple_dialog_forwarder_dependencies() = test_dependencies();
  set_game_window_handle(vector.global_window);

  alignas(8) std::array<std::uint8_t, 0x40> receiver_object{};
  *reinterpret_cast<std::uint32_t*>(receiver_object.data()) = vector.window;
  current.receiver = receiver_object.data();
  std::array<std::uint8_t, 2> bytes{
      static_cast<std::uint8_t>(vector.byte0),
      static_cast<std::uint8_t>(vector.byte1)};
  current.bytes = bytes.data();

  switch (vector.operation) {
    case 0x0044049EU:
      reset_forwarded_object(receiver_object.data(), nullptr);
      break;
    case 0x0045BAB4U:
      close_forwarded_dialog(
          receiver_object.data(), nullptr, vector.argument0);
      break;
    case 0x004350C0U:
      dispatch_byte_pair(
          receiver_object.data(), nullptr, bytes.data(), vector.argument0,
          vector.argument1);
      break;
    case 0x00425BE0U:
      dispatch_main_window_pair(
          receiver_object.data(), nullptr, vector.argument0,
          vector.argument1);
      break;
    default:
      break;
  }

  reset_simple_dialog_forwarder_dependencies();
  set_game_window_handle(0);
  current.receiver = nullptr;
  current.bytes = nullptr;
  return "name=" + vector.name + " result=00000000 events=" +
      current.events;
}

}  // namespace simple_dialog_forwarders_test_support
