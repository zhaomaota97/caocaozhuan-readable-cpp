#pragma once

#include <caocao/native/action_delta_format.hpp>

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_delta_format_test_support {

struct Vector {
  std::string name;
  std::int32_t difference = 0;
};

struct Context {
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto tab = line.find('\t');
    if (tab == std::string::npos) return {};
    result.push_back({line.substr(0, tab), static_cast<std::int32_t>(
        parse_hex(line.substr(tab + 1)))});
  }
  return result;
}

inline char* __cdecl copy(char* output, const char* source) noexcept {
  context().events += std::string("copy:") + source + ';';
  return std::strcpy(output, source);
}

inline std::int32_t __cdecl format(
    char* output, const char* pattern,
    std::int32_t difference) noexcept {
  context().events += std::string("format:") + pattern + ';';
  return std::snprintf(output, 32, pattern, difference);
}

inline std::string escaped(const char* text) {
  std::string result;
  for (; *text != '\0'; ++text) {
    if (*text == '\\') result += "\\";
    else if (*text == ';' ) result += "\\s";
    else result += *text;
  }
  return result.empty() ? "<empty>" : result;
}

inline std::string snapshot(const Vector& vector) {
  auto& current = context();
  current.events.clear();
  caocao::native::action_delta_format_dependencies() = {&copy, &format};
  std::array<char, 32> buffer{};
  buffer.fill('?');
  char* const returned = caocao::native::format_action_delta_4693cd(
      reinterpret_cast<const void*>(0x12345678U), nullptr, buffer.data(),
      vector.difference);
  caocao::native::reset_action_delta_format_dependencies();
  return "name=" + vector.name + " text=" + escaped(buffer.data()) +
      " returned=" + (returned == buffer.data() ? "1" : "0");
}

inline std::string run(const Vector& vector) {
  auto result = snapshot(vector);
  return result + " events=" + context().events;
}

}  // namespace action_delta_format_test_support
