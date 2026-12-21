#pragma once

#include <caocao/native/action_availability.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_class_predicates_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t action_index;
  std::uint32_t argument0;
  std::uint32_t class_value;
  std::uint32_t score_value;
  std::uint32_t mask_value;
  std::uint32_t field10;
  std::uint32_t receiver = 0;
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
    std::string action_index;
    std::string argument0;
    std::string class_value;
    std::string score_value;
    std::string mask_value;
    std::string field10;
    if (!(row >> name >> operation >> action_index >> argument0 >> class_value >>
          score_value >> mask_value >> field10)) {
      continue;
    }
    result.push_back({name, parse_hex(operation), parse_hex(action_index),
                      parse_hex(argument0), parse_hex(class_value),
                      parse_hex(score_value), parse_hex(mask_value),
                      parse_hex(field10)});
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

inline std::uint32_t __fastcall capture_class(
    const void* object, void*) noexcept {
  context().events += "class:object=" +
      hex32(normalized_receiver(object)) + ":value=" +
      hex32(context().vector->class_value) + ";";
  return context().vector->class_value;
}

inline std::uint32_t __fastcall capture_score(
    const void* record, void*) noexcept {
  context().events += "score:record=" + hex32(value(record)) +
      ":value=" + hex32(context().vector->score_value) + ";";
  return context().vector->score_value;
}

inline std::uint32_t __fastcall capture_mask(
    const void* object, void*, std::uint32_t mask) noexcept {
  context().events += "mask:object=" + hex32(normalized_receiver(object)) +
      ":mask=" + hex32(mask) + ":value=" +
      hex32(context().vector->mask_value) + ";";
  return context().vector->mask_value;
}

inline caocao::native::ActionAvailabilityPredicateDependencies dependencies() {
  return {&capture_class, &capture_score, &capture_mask};
}

inline std::string run(Vector vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  using namespace caocao::native;
  reset_action_availability_predicate_dependencies();
  action_availability_predicate_dependencies() = dependencies();

  alignas(8) std::array<std::uint8_t, 0x40> object{};
  *reinterpret_cast<std::uint32_t*>(object.data()) = vector.action_index;
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x10) = vector.field10;
  current.receiver = object.data();

  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x004400A2U:
      result = action_class_is_two_or_four_4400a2(
          object.data(), nullptr);
      break;
    case 0x0043FF6EU:
      result = action_class_is_in_physical_set_43ff6e(
          object.data(), nullptr);
      break;
    case 0x004400E1U:
      result = action_class_is_in_default_set_4400e1(
          object.data(), nullptr);
      break;
    case 0x0044015AU:
      result = action_field_meets_fifth_44015a(
          object.data(), nullptr, vector.argument0);
      break;
    default:
      break;
  }

  reset_action_availability_predicate_dependencies();
  current.receiver = nullptr;
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + current.events;
}

}  // namespace action_class_predicates_test_support
