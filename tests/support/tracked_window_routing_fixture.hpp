#pragma once

#include <caocao/native/native_object_lifecycle.hpp>

#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace tracked_window_routing_test_support {

struct Vector {
  std::string name;
  std::uint32_t message = 0;
  std::uint32_t wparam = 0;
  std::uint32_t lparam = 0;
  std::int32_t result = 0;
  std::uint32_t window_field = 0;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0U;
  while (start <= line.size()) {
    const auto end = line.find('\t', start);
    fields.push_back(line.substr(
        start, end == std::string::npos ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return fields;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line);
    if (fields.size() != 6U) return {};
    result.push_back({
        fields[0],
        parse_hex(fields[1]),
        parse_hex(fields[2]),
        parse_hex(fields[3]),
        static_cast<std::int32_t>(parse_hex(fields[4])),
        parse_hex(fields[5]),
    });
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline void store32(void* base, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(base) + offset, &value, sizeof(value));
}

inline std::uint32_t load32(const void* base, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(base) + offset,
              sizeof(value));
  return value;
}

struct Context {
  const Vector* vector = nullptr;
  void* map = nullptr;
  void* tracker = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  if (!context().events.empty()) context().events.push_back(';');
  context().events += text;
}

inline std::uint32_t __fastcall lookup_tracker(
    const void* map, void*, std::uint32_t key,
    std::uint32_t* output) noexcept {
  event("lookup:" +
        std::string(map == context().map ? "map" : "bad-map") + ':' +
        hex32(key));
  *output = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      context().tracker));
  return 1U;
}

inline std::int32_t __fastcall dispatch_message(
    void* tracker, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  event(std::string("dispatch:") +
        (tracker == context().tracker ? "tracker" : "bad-tracker") + ':' +
        hex32(message) + ':' + hex32(wparam) + ':' + hex32(lparam));
  return context().vector->result;
}

inline void __fastcall destroy_tracker(void* tracker) noexcept {
  event(std::string("destroy:") +
        (tracker == context().tracker ? "tracker" : "bad-tracker"));
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  alignas(16) std::uint32_t map[4] = {};
  alignas(16) std::uint32_t vtable[2] = {};
  alignas(16) std::uint32_t tracker[4] = {};
  current.map = map;
  current.tracker = tracker;
  vtable[0] = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      &dispatch_message));
  store32(tracker, 0, static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(vtable)));
  store32(tracker, 4, 0x12345678U);
  store32(tracker, 8, vector.window_field);

  caocao::native::set_native_window_tracker_map_4b68cc(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(map)));
  caocao::native::native_object_lifecycle_dependencies()
      .lookup_window_tracker_462650 = &lookup_tracker;
  caocao::native::native_object_lifecycle_dependencies()
      .destroy_base_object_helper_4628be = &destroy_tracker;

  const auto result = caocao::native::route_tracked_window_message(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0xa1b2c3d4U)),
      vector.message, vector.wparam, vector.lparam);

  caocao::native::reset_native_object_lifecycle_dependencies();
  caocao::native::set_native_window_tracker_map_4b68cc(0U);
  return "case=" + vector.name + "|result=" +
      hex32(static_cast<std::uint32_t>(result)) + "|window=" +
      hex32(load32(tracker, 8)) + "|events=" + current.events;
}

}  // namespace tracked_window_routing_test_support
