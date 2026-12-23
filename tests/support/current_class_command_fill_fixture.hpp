#pragma once

#include <caocao/native/action_dialog_command_finish.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace current_class_command_fill_test_support {

struct Vector {
  std::string name;
  std::uint32_t class_index{0};
  std::uint32_t action_mode{0};
  std::uint32_t action_seed{0};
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
    std::string class_index;
    std::string action_mode;
    std::string action_seed;
    Vector vector;
    fields >> vector.name >> class_index >> action_mode >> action_seed;
    vector.class_index = parse_hex(class_index);
    vector.action_mode = parse_hex(action_mode);
    vector.action_seed = parse_hex(action_seed);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint8_t action_name(std::uint32_t index) {
  switch (context().vector->action_mode) {
    case 0U:
      return static_cast<std::uint8_t>(
          context().vector->action_seed + index);
    case 1U:
      return 0xffU;
    case 2U:
      return (index & 1U) != 0U
          ? static_cast<std::uint8_t>(context().vector->action_seed + index)
          : 0xffU;
    case 3U:
      return index == 0U || index == 7U || index == 15U
          ? static_cast<std::uint8_t>(context().vector->action_seed + index)
          : 0xffU;
    default:
      return 0xffU;
  }
}

inline std::uint32_t __fastcall read_class_index(
    const void* game_record, void*) noexcept {
  event("class=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(game_record))) + ':' +
      hex32(context().vector->class_index));
  return context().vector->class_index;
}

inline std::uint8_t __fastcall read_action_name(
    const void* row, void*, std::uint32_t index) noexcept {
  const auto row_value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(row));
  const auto value = action_name(index);
  event("row=" + hex32(row_value - 0x004aeb68U) + ':' +
        hex32(index & 0xffU) + ':' +
        hex32(value));
  return value;
}

inline std::uint32_t __fastcall notify_window(void* receiver, void*) noexcept {
  event("notify=" + hex32(offset(receiver)));
  return 0x80U + (context().vector->action_seed & 0xffU);
}

inline bool __fastcall insert_record(
    void* receiver, void*, std::uint32_t action,
    const void* record) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(record);
  event("insert=" + hex32(offset(receiver)) + ':' + hex32(action) + ':' +
        hex32(offset(record)) + ':' + hex32(bytes[0]) + ':' +
        hex32(bytes[1]) + ':' + hex32(bytes[2]) + ':' + hex32(bytes[3]) +
        ':' + hex32(static_cast<std::uint32_t>(*reinterpret_cast<
            const std::uint32_t*>(bytes + 4))));
  return true;
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x100> object;
  object.fill(0xa5U);
  auto& current = context();
  current.vector = &vector;
  current.receiver = object.data();
  current.events.clear();

  using namespace caocao::native;
  current_class_command_dependencies() = {
      &read_class_index,
      &read_action_name,
      &notify_window,
      &insert_record,
  };
  const auto inserted = populate_current_class_command_records(
      object.data(), nullptr, object.data() + 0x50U);
  reset_current_class_command_dependencies();

  return "name=" + vector.name + " inserted=" + hex32(
      static_cast<std::uint32_t>(inserted)) + " events=" + current.events +
      "state=" + hex32(fnv1a(object.data() + 0x50U, 0x80U));
}

}  // namespace current_class_command_fill_test_support
