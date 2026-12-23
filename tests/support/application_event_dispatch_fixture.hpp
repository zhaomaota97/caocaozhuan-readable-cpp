#pragma once

#include <caocao/native/application_event_dispatch.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace application_event_dispatch_test_support {

struct Vector {
  std::string name;
  std::uint32_t window = 0;
  std::uint32_t unused = 0;
  std::uint32_t message = 0;
  std::string expected;
};

struct Context {
  void* object = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t pointer32(const void* value) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(value));
}

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::string window;
    std::string unused;
    std::string message;
    fields >> vector.name >> window >> unused >> message;
    vector.window = parse_hex(window);
    vector.unused = parse_hex(unused);
    vector.message = parse_hex(message);
    std::getline(fields, vector.expected);
    if (!vector.expected.empty() && vector.expected.front() == ' ') {
      vector.expected.erase(vector.expected.begin());
    }
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline void trace(const std::string& event) {
  context().events += event + ';';
}

inline void same_object(const char* name, const void* object) {
  trace(std::string(name) + ':' +
        (object == context().object ? "same" : "other"));
}

inline void __cdecl save() noexcept { trace("save"); }
inline void __cdecl finish() noexcept { trace("finish"); }
inline void __cdecl close() noexcept { trace("close:app-window:00000010"); }
inline void __cdecl action(void* window) noexcept {
  trace("action:app-instance:" + hex32(pointer32(window)));
}
inline void __cdecl status() noexcept { trace("status"); }
inline void __cdecl settings() noexcept { trace("settings"); }
inline void __cdecl popup() noexcept { trace("popup"); }
inline void __cdecl refresh() noexcept { trace("refresh"); }
inline void __cdecl mode_seven() noexcept { trace("mode7"); }
inline void __cdecl configuration(void* window) noexcept {
  trace("configuration:app-instance:" + hex32(pointer32(window)));
}

inline void __fastcall small_initialize(void* object, void*) noexcept {
  context().object = object;
  trace("small-initialize");
}

inline void __fastcall small_open(void* object, void*, void* window) noexcept {
  same_object("small-open", object);
  trace("resource:0000015c:window:" + hex32(pointer32(window)));
}

inline void __fastcall text_initialize(void* object, void*) noexcept {
  context().object = object;
  trace("text-initialize");
}

inline void __fastcall text_open(void* object, void*) noexcept {
  same_object("text-open", object);
}

inline void __fastcall text_destroy(void* object, void*) noexcept {
  same_object("text-destroy", object);
}

inline void __fastcall nested_initialize(void* object, void*) noexcept {
  context().object = object;
  trace("nested-initialize");
}

inline void __fastcall nested_open(void* object, void*) noexcept {
  same_object("nested-open", object);
}

inline void __fastcall nested_destroy(void* object, void*) noexcept {
  same_object("nested-destroy", object);
}

inline caocao::native::ApplicationEventDispatchDependencies dependencies() {
  return {&save,
          &finish,
          &close,
          &action,
          &status,
          &settings,
          &popup,
          &refresh,
          &mode_seven,
          &configuration,
          &small_initialize,
          &small_open,
          &text_initialize,
          &text_open,
          &text_destroy,
          &nested_initialize,
          &nested_open,
          &nested_destroy};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.object = nullptr;
  current.events.clear();

  caocao::native::application_event_dispatch_dependencies() =
      dependencies();
  const auto result = caocao::native::dispatch_application_event(
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(vector.window)),
      vector.unused, vector.message);
  caocao::native::reset_application_event_dispatch_dependencies();

  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" +
         hex32(fnv1a(
             reinterpret_cast<const std::uint8_t*>(current.events.data()),
             current.events.size()));
}

}  // namespace application_event_dispatch_test_support
