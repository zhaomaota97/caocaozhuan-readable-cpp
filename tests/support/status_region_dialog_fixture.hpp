#pragma once

#include <caocao/native/status_region_dialog.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace status_region_dialog_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t editor_mode{0};
  std::uint8_t state_byte{0};
  std::uint32_t title_mode{0};
  std::uint32_t lock_count{0};
  std::string title;
};

struct Context {
  const Vector* vector{nullptr};
  std::uint32_t remaining_frames{0};
  std::string trace;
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

inline std::string bytes_hex(const char* text) {
  std::string result;
  if (text == nullptr) return "null";
  for (std::size_t index = 0U; text[index] != '\0'; ++index) {
    const auto byte = static_cast<unsigned char>(text[index]);
    constexpr char digits[] = "0123456789abcdef";
    result += digits[byte >> 4U];
    result += digits[byte & 0x0FU];
  }
  return result;
}

inline std::uint8_t __cdecl editor_mode() noexcept {
  return context().vector->editor_mode != 0U ? 1U : 0U;
}

inline void __cdecl set_status_ui(std::uint32_t enabled) noexcept {
  context().trace += enabled == 0U ? "hide;" : "show;";
}

inline char* __cdecl title_text() noexcept {
  context().trace += "title;";
  return const_cast<char*>(context().vector->title.c_str());
}

inline std::uint32_t __cdecl string_length(const char* text) noexcept {
  std::uint32_t result = 0U;
  while (text[result] != '\0') ++result;
  return result;
}

inline void __cdecl show_dialog(
    std::uint32_t title, std::uint32_t caption,
    std::uint32_t field) noexcept {
  const auto* const text = reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(title));
  context().trace += "dialog=" + bytes_hex(text) + ':' +
      hex32(caption) + ':' + hex32(field) + ';';
}

inline std::uint8_t __cdecl lock_count() noexcept {
  return static_cast<std::uint8_t>(context().remaining_frames);
}

inline void __cdecl release_frame() noexcept {
  if (context().remaining_frames != 0U) --context().remaining_frames;
  context().trace += "release;";
}

inline void __cdecl center_map(std::uint32_t force) noexcept {
  context().trace += "center=" + hex32(force) + ';';
}

inline std::vector<Vector> load_vectors(const char* path);

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open status vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 5U) {
      throw std::runtime_error("malformed status region vector");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(
          std::stoul(fields[index], nullptr, 16));
    };
    std::string title;
    if (number(3) == 0U) title = "status-title";
    if (number(3) == 1U) title.clear();
    if (number(3) == 2U) title.assign(0xF9U, 'A');
    if (number(3) == 3U) title.assign(0xFAU, 'A');
    result.push_back({fields[0], number(1),
                      static_cast<std::uint8_t>(number(2)),
                      number(3), number(4), title});
  }
  return result;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = {&vector, vector.lock_count, {}};
  auto* const state = fixed_condition_state_4b3d08();
  state[0] = vector.state_byte;
  status_region_dialog_dependencies() = {
      &editor_mode, &set_status_ui, &title_text, &string_length,
      &show_dialog, &lock_count, &release_frame, &center_map};
  show_status_region_dialog_449cec();
  reset_status_region_dialog_dependencies();
  return "name=" + vector.name + " trace=" + current.trace +
      " frames=" + hex32(current.remaining_frames);
}

}  // namespace status_region_dialog_test_support
