#pragma once

#include <caocao/native/action_target_availability.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_target_availability_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t x;
  std::uint32_t y;
  std::uint32_t width;
  std::uint32_t map_code;
  std::uint32_t class_value;
  std::uint32_t action_code;
  std::uint32_t cost_value;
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
    std::string x;
    std::string y;
    std::string width;
    std::string map_code;
    std::string class_value;
    std::string action_code;
    std::string cost_value;
    if (!(row >> name >> operation >> receiver >> x >> y >> width >>
          map_code >> class_value >> action_code >> cost_value)) {
      continue;
    }
    result.push_back({name, parse_hex(operation), parse_hex(receiver),
                      parse_hex(x), parse_hex(y), parse_hex(width),
                      parse_hex(map_code), parse_hex(class_value),
                      parse_hex(action_code), parse_hex(cost_value)});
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

inline std::uint8_t __fastcall capture_map_code(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  context().events += "map:object=" + hex32(value(container)) +
      ":offset=" + hex32(offset) + ":first=" + hex32(first_index) +
      ":count=" + hex32(count) + ";";
  return static_cast<std::uint8_t>(context().vector->map_code);
}

inline std::uint32_t __fastcall capture_class(
    const void* record, void*) noexcept {
  context().events += "class:record=" + hex32(value(record)) +
      ":value=" + hex32(context().vector->class_value) + ";";
  return context().vector->class_value;
}

inline std::uint8_t __cdecl capture_action(
    const std::uint8_t* coordinates) noexcept {
  context().events += "action:coordinates=" +
      hex32(coordinates[0]) + "/" + hex32(coordinates[1]) +
      ":value=" + hex32(context().vector->action_code) + ";";
  return static_cast<std::uint8_t>(context().vector->action_code);
}

inline std::uint32_t __fastcall capture_cost(
    const void* object, void*, std::uint32_t action) noexcept {
  context().events += "cost:object=" +
      hex32(normalized_receiver(object)) + ":action=" + hex32(action) +
      ":value=" + hex32(context().vector->cost_value) + ";";
  return context().vector->cost_value;
}

inline caocao::native::ActionTargetAvailabilityDependencies dependencies() {
  return {&capture_map_code, &capture_class, &capture_action, &capture_cost};
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.events.clear();

  using namespace caocao::native;
  reset_action_target_availability_dependencies();
  action_target_availability_dependencies() = dependencies();
  const auto previous_width = tile_lookup_dependencies().width;
  tile_lookup_dependencies().width = []() noexcept -> std::uint8_t {
    return static_cast<std::uint8_t>(context().vector->width);
  };

  alignas(8) std::array<std::uint8_t, 0x40> object{};
  current.receiver = object.data();
  const std::array<std::uint8_t, 2> coordinates{
      static_cast<std::uint8_t>(input.x),
      static_cast<std::uint8_t>(input.y)};

  const auto result = target_action_is_available_4401a8(
      object.data(), nullptr, coordinates.data());

  tile_lookup_dependencies().width = previous_width;
  reset_action_target_availability_dependencies();
  current.receiver = nullptr;
  return "name=" + input.name + " result=" + hex32(result) +
      " events=" + current.events;
}

}  // namespace action_target_availability_test_support
