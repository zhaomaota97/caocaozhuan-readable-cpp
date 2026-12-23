#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/hex_map_resource.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace hex_map_resource_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t state = 0U;
  std::uint32_t width_byte = 0U;
  std::uint32_t height_byte = 0U;
};

struct Context {
  const Vector* vector = nullptr;
  void* resource = nullptr;
  void* image = nullptr;
  void* destination = nullptr;
  void* source = nullptr;
  std::uint8_t width_byte = 0U;
  std::uint8_t height_byte = 0U;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex2(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(2) << std::hex
         << (value & 0xffU);
  return output.str();
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 4U) return {};
    vectors.push_back({fields[0], parse_word(fields[1]),
                       parse_word(fields[2]), parse_word(fields[3])});
  }
  return vectors;
}

inline std::string pointer_name(const void* pointer) {
  if (pointer == context().resource) return "RESOURCE";
  if (pointer == context().image) return "IMAGE";
  if (pointer == context().destination) return "DEST";
  if (pointer == context().source) return "SOURCE";
  return pointer == nullptr ? "NULL" : "MISMATCH";
}

inline void* __fastcall construct(void* resource, void*) noexcept {
  context().resource = resource;
  context().trace += "construct:MATCH/";
  return resource;
}

inline bool __fastcall open(
    void* resource, void*, const char* path) noexcept {
  auto& current = context();
  current.trace += resource == current.resource
      ? "open:MATCH:" : "open:MISMATCH:";
  current.trace += std::string(path) == "HEXZMAP.E5" ? "HEXZMAP.E5/" : "WRONG/";
  return true;
}

inline std::uint32_t __fastcall get_image(void* receiver, void*) noexcept {
  context().trace += reinterpret_cast<std::uintptr_t>(receiver) == 0x004ae4c8U
      ? "image:FIXED/" : "image:MISMATCH/";
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().image));
}

inline std::uint32_t __fastcall decode(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  auto& current = context();
  current.trace += resource == current.resource ? "decode:MATCH:" : "decode:MISMATCH:";
  current.trace += hex2(static_cast<std::uint32_t>(index));
  current.trace += output == current.image ? ":IMAGE/" : ":MISMATCH/";
  return 4U;
}

inline std::uint32_t __fastcall close(void* resource) noexcept {
  context().trace += resource == context().resource
      ? "close:MATCH/" : "close:MISMATCH/";
  return 1U;
}

inline std::uint32_t __fastcall container(
    void* receiver, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  auto& current = context();
  const auto address = reinterpret_cast<std::uintptr_t>(receiver);
  current.trace += "container:";
  if (address == 0x004ae4c8U) current.trace += "IMAGE";
  else if (address == 0x004aeb38U) current.trace += "TILE";
  else current.trace += "MISMATCH";
  current.trace += ":" + hex8(offset) + ":" + hex8(first_index) + ":" +
      hex8(count) + "/";

  if (address == 0x004ae4c8U && offset == 0U) {
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        &current.width_byte));
  }
  if (address == 0x004ae4c8U && offset == 1U) {
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        &current.height_byte));
  }
  if (address == 0x004ae4c8U && offset == 2U) {
    return static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(current.source));
  }
  if (address == 0x004aeb38U && offset == 0x640U) {
    return static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(current.destination));
  }
  return 0U;
}

inline void __cdecl copy(
    const void* source, void* destination, std::uint32_t size) noexcept {
  auto& current = context();
  current.trace += "copy:" + pointer_name(source) + ":" +
      pointer_name(destination) + ":" + hex8(size);
  if (size != 0U) {
    auto* const target = static_cast<std::uint8_t*>(destination);
    const auto* const input = static_cast<const std::uint8_t*>(source);
    for (std::uint32_t index = 0U; index < size; ++index) {
      target[index] = input[index];
    }
    std::uint32_t hash = 0U;
    for (std::uint32_t index = 0U; index < size; ++index) {
      hash = hash * 33U ^ target[index];
    }
    current.trace += ":" + hex8(hash) + ":" + hex2(target[0]) + ":" +
        hex2(target[size - 1U]);
  } else {
    current.trace += ":EMPTY";
  }
  current.trace += "/";
}

inline void __fastcall destroy(void* resource) noexcept {
  context().trace += resource == context().resource
      ? "destroy:MATCH/" : "destroy:MISMATCH/";
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.width_byte = static_cast<std::uint8_t>(vector.width_byte);
  current.height_byte = static_cast<std::uint8_t>(vector.height_byte);
  std::array<std::uint8_t, 0x200> image{};
  std::array<std::uint8_t, 0x2000> destination{};
  std::array<std::uint8_t, 0x2000> source{};
  destination.fill(0xa5U);
  for (std::size_t index = 0U; index < source.size(); ++index) {
    source[index] = static_cast<std::uint8_t>(
        index * 17U + vector.state + vector.width_byte);
  }
  current.resource = nullptr;
  current.image = image.data();
  current.destination = destination.data();
  current.source = source.data();
  std::uint8_t state[1] = {static_cast<std::uint8_t>(vector.state)};

  set_differential_global_value(0x004b422cU, 0x00aabbU);
  reset_hex_map_resource_dependencies();
  hex_map_resource_dependencies() = {
      &construct,
      &open,
      &get_image,
      &decode,
      &close,
      &container,
      &copy,
      &destroy,
  };
  initialize_hex_map_resource(state);
  const auto globals = global_state_snapshot();
  current.trace += "size:" + hex2(globals.value_default_map_width) + ":" +
      hex2(globals.value_default_map_height) + "/";
  reset_hex_map_resource_dependencies();

  std::string output = "name=";
  output.append(vector.name);
  output.append(" trace=");
  output.append(current.trace);
  return output;
}

}  // namespace hex_map_resource_test_support
