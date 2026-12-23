#pragma once

#include <caocao/native/application_runtime.hpp>
#include <caocao/native/fixed_dialog.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace application_runtime_test_support {

struct Vector {
  std::string name;
  std::uint32_t instance;
  std::uint32_t show_command;
  std::uint32_t command_line;
  std::uint32_t startup_information;
  std::uint32_t window_result;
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

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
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

inline std::string field(const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    const auto separator = line.find('\t', start);
    if (separator == std::string::npos) return {};
    start = separator + 1;
  }
  const auto separator = line.find('\t', start);
  return line.substr(start, separator == std::string::npos
                                ? std::string::npos
                                : separator - start);
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    vectors.push_back({
        field(line, 0), parse_hex(field(line, 1)),
        parse_hex(field(line, 2)), parse_hex(field(line, 3)),
        parse_hex(field(line, 4)), parse_hex(field(line, 5)),
        field(line, 6)});
  }
  return vectors;
}

inline std::uint32_t __stdcall create_main_window(
    void* instance, std::uint32_t show_command) noexcept {
  auto& current = context();
  current.events += "window:instance=" +
      hex32(pointer_value(instance)) + ":show=" + hex32(show_command) +
      ":result=" + hex32(current.vector->window_result) + ";";
  return current.vector->window_result;
}

inline caocao::native::ApplicationExitHandler __cdecl install_exit_handler(
    caocao::native::ApplicationExitHandler handler) noexcept {
  const bool fixed = handler == &caocao::native::request_program_exit;
  const std::string value = fixed ? "fixed" : "other";
  context().events += "install-exit:handler=" + value +
      ":result=" + value + ";";
  return handler;
}

inline void __cdecl run_startup_scene() noexcept {
  context().events += "startup-scene;";
}

inline std::uint32_t __fastcall destroy_startup_cursors(void* receiver) noexcept {
  context().events += "cursor-cleanup:receiver=" +
      hex32(pointer_value(receiver)) + ";";
  return 24U;
}

inline void install_dependencies() {
  caocao::native::application_runtime_dependencies() = {
      &create_main_window,
      &install_exit_handler,
      &run_startup_scene,
      &destroy_startup_cursors,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  install_dependencies();

  (void)caocao::native::run_game_application(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.instance)),
      vector.show_command, vector.command_line, vector.startup_information);

  caocao::native::reset_application_runtime_dependencies();
  std::ostringstream output;
  output << "name=" << vector.name << " ret="
         << (vector.window_result == 0U ? "0" : "uninitialized")
         << " events=" << current.events;
  return output.str();
}

}  // namespace application_runtime_test_support
