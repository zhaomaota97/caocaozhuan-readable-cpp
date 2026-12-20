#pragma once

#include <caocao/native/action_dialog_commands.hpp>
#include <caocao/native/window_control_helpers.hpp>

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

namespace action_dialog_commands_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::int32_t action_index = 0;
  std::uint32_t availability = 0;
  std::uint32_t identity = 0;
  std::uint32_t window = 0;
  std::uint8_t object_seed = 0;
};

struct Context {
  const Vector* vector = nullptr;
  const void* identity = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t crc32(const std::uint8_t* data, std::size_t size) {
  std::uint32_t crc = 0xffffffffU;
  for (std::size_t index = 0; index < size; ++index) {
    crc ^= data[index];
    for (int bit = 0; bit < 8; ++bit) {
      const auto mask = 0U - (crc & 1U);
      crc = (crc >> 1U) ^ (0xedb88320U & mask);
    }
  }
  return ~crc;
}

inline std::uint32_t __fastcall record_lookup(
    void*, void*, std::int32_t action_index) noexcept {
  context().trace += "lookup=" +
      hex32(static_cast<std::uint32_t>(action_index)) + ';';
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().identity));
}

inline void __cdecl record_draw(
    void* window, std::uint32_t action_index, std::uint8_t first,
    std::uint8_t second) noexcept {
  context().trace += "draw=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(action_index) + ':' +
      hex32(static_cast<std::uint32_t>(first)) + ':' +
      hex32(static_cast<std::uint32_t>(second)) + ';';
}

inline void __cdecl record_sound() noexcept {
  context().trace += "sound;";
}

inline std::uint32_t __fastcall record_availability(
    void*, void*, std::int32_t action_index) noexcept {
  context().trace += "available-check=" +
      hex32(static_cast<std::uint32_t>(action_index)) + ';';
  return context().vector->availability;
}

inline std::intptr_t __stdcall record_end_dialog(
    void* window, std::intptr_t result) noexcept {
  std::string label;
  if (reinterpret_cast<const void*>(result) == context().identity) {
    label = "identity";
  } else {
    label = "byte=" + hex32(static_cast<std::uint32_t>(result));
  }
  context().trace += "end=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' + label + ';';
  return 1;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open dialog command vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("dialog command vector file has no header");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 7U) {
      throw std::runtime_error("malformed dialog command vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(1);
    vector.action_index = static_cast<std::int32_t>(number(2));
    vector.availability = number(3);
    vector.identity = number(4);
    vector.window = number(5);
    vector.object_seed = static_cast<std::uint8_t>(number(6));
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x20> object{};
  for (std::size_t index = 0; index < object.size(); ++index) {
    object[index] = static_cast<std::uint8_t>(
        vector.object_seed + index * 7U + 3U);
  }
  std::memcpy(object.data() + 0x0cU, &vector.window, sizeof(vector.window));

  std::array<std::uint8_t, 4> identity{};
  const auto identity_value = vector.identity;
  std::memcpy(identity.data(), &identity_value, sizeof(identity_value));

  auto& current = context();
  current.vector = &vector;
  current.identity = identity.data();
  current.trace.clear();
  caocao::native::action_dialog_command_dependencies() = {
      &record_lookup,
      &record_draw,
      &record_sound,
      &record_availability,
  };
  caocao::native::window_control_dependencies().end_dialog =
      &record_end_dialog;

  if (vector.operation == 0x467721U) {
    caocao::native::draw_action_dialog_image_467721(
        object.data(), nullptr, vector.action_index);
  } else if (vector.operation == 0x467ef5U) {
    caocao::native::close_action_dialog_by_identity_467ef5(
        object.data(), nullptr, vector.action_index);
  } else if (vector.operation == 0x466340U) {
    caocao::native::close_available_action_dialog_466340(
        object.data(), nullptr, vector.action_index);
  } else {
    throw std::runtime_error("unknown dialog command operation");
  }

  caocao::native::reset_action_dialog_command_dependencies();
  caocao::native::reset_window_control_dependencies();
  return "name=" + vector.name + " trace=" + current.trace +
         " object=" + hex32(crc32(object.data(), object.size()));
}

}  // namespace action_dialog_commands_test_support
