#pragma once

#include <caocao/native/save_dialog.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace save_dialog_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t busy;
  std::uint32_t open_result;
  std::uint32_t seed;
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
    Vector vector{};
    std::array<std::string, 4> values;
    if (!(row >> vector.name >> values[0] >> values[1] >> values[2] >>
          values[3])) continue;
    vector.operation = parse_hex(values[0]);
    vector.busy = parse_hex(values[1]);
    vector.open_result = parse_hex(values[2]);
    vector.seed = parse_hex(values[3]);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string bytes_hex(const std::uint8_t* bytes, std::size_t size) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    stream << std::setw(2) << static_cast<std::uint32_t>(bytes[index]);
  }
  return stream.str();
}

inline std::uint32_t address_of(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t __fastcall capture_busy(const void* object, void*) noexcept {
  context().events += "busy:" + hex32(address_of(object)) + ';';
  return context().vector->busy;
}

inline void __fastcall capture_construct(void* object) noexcept {
  context().events += "construct;";
  auto* bytes = static_cast<std::uint8_t*>(object);
  const std::uint32_t marker = 0x13579bdfU;
  std::memcpy(bytes, &marker, sizeof(marker));
}

inline std::intptr_t __fastcall capture_open(
    void* object, void*, std::uint32_t mode) noexcept {
  context().events += "open:" + hex32(mode) + ';';
  const auto marker = context().vector->open_result;
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x27CU,
              &marker, sizeof(marker));
  return static_cast<std::intptr_t>(context().vector->open_result);
}

inline void __fastcall capture_destroy(void* object) noexcept {
  context().events += "destroy:" +
      hex32(*static_cast<const std::uint32_t*>(object)) + ':';
  const auto* bytes = static_cast<const std::uint8_t*>(object);
  std::uint32_t marker = 0;
  std::memcpy(&marker, bytes + 0x27CU, sizeof(marker));
  context().events += hex32(marker) + ';';
}

inline caocao::native::SaveDialogDependencies dependencies() {
  return {
      &capture_busy,
      &capture_construct,
      &capture_open,
      &capture_destroy,
  };
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.events.clear();
  using namespace caocao::native;
  if (input.operation == 0x0041C260U) {
    std::array<std::uint8_t, 0x280> object;
    object.fill(static_cast<std::uint8_t>(input.seed));
    initialize_save_dialog_object_41c260(object.data(), nullptr);
    return "name=" + input.name + " bytes=" +
        bytes_hex(object.data(), object.size());
  }

  reset_save_dialog_dependencies();
  save_dialog_dependencies() = dependencies();
  const auto result = input.operation == 0x0041A347U
      ? load_state_dialog_41a347()
      : save_state_dialog_41a466();
  reset_save_dialog_dependencies();
  return "name=" + input.name + " events=" + current.events + "result=" +
      hex32(result);
}

}  // namespace save_dialog_test_support
