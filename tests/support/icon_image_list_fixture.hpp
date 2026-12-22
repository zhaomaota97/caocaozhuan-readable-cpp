#pragma once

#include <caocao/native/icon_image_list.hpp>

#include <bit>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace icon_image_list_test_support {

struct Vector {
  std::string name;
  std::uint32_t receiver_value;
  std::uint32_t module;
  std::int32_t count;
  std::uint32_t masked;
  std::int32_t size_kind;
  std::int32_t first_resource;
  std::uint32_t create_result;
  std::uint32_t load_result;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::uint32_t resource_calls = 0;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t parse_u32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::int32_t parse_i32(const std::string& text) {
  return std::bit_cast<std::int32_t>(parse_u32(text));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::string fields[9];
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({
        fields[0], parse_u32(fields[1]), parse_u32(fields[2]),
        parse_i32(fields[3]), parse_u32(fields[4]), parse_i32(fields[5]),
        parse_i32(fields[6]), parse_u32(fields[7]), parse_u32(fields[8]),
    });
  }
  return result;
}

inline std::uint32_t iteration_handle(std::uint32_t base) {
  return base;
}

inline bool __cdecl load_bitmap_resource(
    void*, void* module, std::uint32_t resource_id) noexcept {
  (void)module;
  auto& current = context();
  ++current.resource_calls;
  current.events += "load=module=" + hex32(current.vector->module) +
      ":id=" + hex32(resource_id) +
      ":result=" + hex32(current.vector->load_result) + ";";
  return current.vector->load_result != 0U;
}

inline void* __cdecl refresh_surface_bitmap(void*) noexcept {
  const auto result = iteration_handle(0xB0000000U);
  context().events += "color=" + hex32(result) + ";";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(result));
}

inline std::int32_t __cdecl initialize_surface_mask(
    void*, std::uint32_t mask_value) noexcept {
  const auto result = iteration_handle(0xA0000000U);
  context().events += "mask=value=" + hex32(mask_value) +
      ":result=" + hex32(result) + ";";
  return static_cast<std::int32_t>(result);
}

inline void __cdecl destroy_surface(void*) noexcept {
  context().events += "destroysurface;";
}

inline void __cdecl destroy_surface_container(void*) noexcept {
  context().events += "destroysurfacecontainer;";
}

inline void* __stdcall create_image_list(
    std::int32_t width, std::int32_t height, std::uint32_t flags,
    std::int32_t initial, std::int32_t grow) noexcept {
  auto& current = context();
  current.events += "create=" + std::to_string(width) + ":" +
      std::to_string(height) + ":" + hex32(flags) + ":" +
      std::to_string(initial) + ":" + std::to_string(grow) + ";";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      current.vector->create_result));
}

inline std::int32_t __stdcall add_image_list(
    void* list, void* color, void* mask) noexcept {
  context().events += "add=list=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(list))) +
      ":color=" + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(color))) +
      ":mask=" + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(mask))) + ";";
  return 1;
}

inline std::int32_t __stdcall destroy_image_list(void* list) noexcept {
  context().events += "destroyold=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(list))) + ";";
  return 1;
}

inline void __cdecl allocation_error(const char* format) noexcept {
  context().events += "error=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(format))) + ";";
}

inline void install_dependencies() {
  caocao::native::icon_image_list_dependencies() = {
      &load_bitmap_resource,
      &refresh_surface_bitmap,
      &initialize_surface_mask,
      &destroy_surface,
      &destroy_surface_container,
      &create_image_list,
      &add_image_list,
      &destroy_image_list,
      &allocation_error,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.resource_calls = 0;
  install_dependencies();

  std::uint32_t receiver = vector.receiver_value;
  const auto result = caocao::native::construct_icon_image_list(
      &receiver, nullptr,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.module)),
      vector.count, vector.masked, vector.size_kind, vector.first_resource);
  caocao::native::reset_icon_image_list_dependencies();
  const auto events = current.events;
  return "name=" + vector.name + " result=" + hex32(result) +
      " receiver=" + hex32(receiver) + " events=" + events;
}

}  // namespace icon_image_list_test_support
