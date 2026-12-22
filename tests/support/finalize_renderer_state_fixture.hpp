#pragma once

#include <caocao/native/fixed_receiver_wrappers.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace finalize_renderer_state_test_support {

struct Vector {
  std::string name;
  std::uint32_t handoff;
  std::uint8_t flags;
  std::uint32_t exit_code;
  std::uint32_t release_surfaces;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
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

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 6> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos
                              : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({fields[0], parse_hex(fields[1]),
                       static_cast<std::uint8_t>(parse_hex(fields[2])),
                       parse_hex(fields[3]), parse_hex(fields[4]),
                       fields[5]});
  }
  return vectors;
}

inline void __cdecl run_entry_no_op() noexcept {
  context().events += "entry;";
}

inline std::uint32_t __cdecl exchange_handoff_value(
    std::uint32_t value) noexcept {
  context().events += "exchange=" + hex32(value) + ";";
  return 0;
}

inline std::uint32_t __cdecl acknowledge_release_request() noexcept {
  context().events += "acknowledge;";
  return 0;
}

inline void __cdecl refresh_surface() noexcept {
  context().events += "refresh;";
}

inline void __cdecl release_surfaces() noexcept {
  context().events += "release;";
}

inline void __cdecl terminate(std::uint32_t exit_code) noexcept {
  context().events += "terminate=" + hex32(exit_code) + ";";
}

inline void install_dependencies() {
  caocao::native::finalize_renderer_state_dependencies() = {
      &run_entry_no_op,
      &exchange_handoff_value,
      &acknowledge_release_request,
      &refresh_surface,
      &release_surfaces,
      &terminate,
  };
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  install_dependencies();
  set_renderer_handoff_value(vector.handoff);
  set_renderer_finalization_flags(vector.flags);
  const auto result = finalize_renderer_state(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004BCBC4U)),
      nullptr, vector.exit_code, vector.release_surfaces);
  reset_finalize_renderer_state_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" + current.events;
}

}  // namespace finalize_renderer_state_test_support
