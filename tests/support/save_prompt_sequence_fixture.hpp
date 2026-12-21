#pragma once

#include <caocao/native/save_prompt_sequence.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace save_prompt_sequence_test_support {

struct Vector {
  std::string name;
  std::uint32_t prompt_result;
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
    std::string value;
    if (!(row >> vector.name >> value)) continue;
    vector.prompt_result = parse_hex(value);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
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

inline void __cdecl capture_refresh_surface() noexcept {
  context().events += "refresh-surface;";
}

inline void __cdecl capture_refresh_palette() noexcept {
  context().events += "refresh-palette;";
}

inline void __cdecl capture_store(
    void* receiver, std::uint32_t value) noexcept {
  context().events += "store:" + hex32(address_of(receiver)) + ':' +
                      hex32(value) + ';';
}

inline std::uint32_t __cdecl capture_title_action(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept {
  context().events += "prompt:" + hex32(mode) + ':' +
                      hex32(address_of(arguments)) + ';';
  return context().vector->prompt_result;
}

inline void __cdecl capture_save_state() noexcept {
  context().events += "save;";
}

inline void __cdecl capture_initialize_text() noexcept {
  context().events += "initialize-text;";
}

inline caocao::native::SavePromptSequenceDependencies dependencies() {
  return {
      &capture_refresh_surface,
      &capture_refresh_palette,
      &capture_store,
      &capture_title_action,
      &capture_save_state,
      &capture_initialize_text,
  };
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.events.clear();
  using namespace caocao::native;
  reset_save_prompt_sequence_dependencies();
  save_prompt_sequence_dependencies() = dependencies();
  prompt_and_save_state_44ed5b();
  reset_save_prompt_sequence_dependencies();
  return "name=" + input.name + " events=" + current.events;
}

}  // namespace save_prompt_sequence_test_support
