#pragma once

#include <caocao/native/unit_move_animation.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace unit_move_animation_test_support {

struct Vector {
  std::string name;
  std::uint32_t identity = 0;
  std::uint8_t unit_class = 0;
};

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto first = line.find('\t');
    const auto second = line.find('\t', first + 1U);
    if (first == std::string::npos || second == std::string::npos) return {};
    result.push_back({
        line.substr(0U, first),
        static_cast<std::uint32_t>(std::stoul(
            line.substr(first + 1U, second - first - 1U), nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(line.substr(second + 1U),
                                             nullptr, 16)),
    });
  }
  return result;
}

struct Context {
  const Vector* vector = nullptr;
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

inline std::uint32_t __fastcall identity(
    const void* record, void*) noexcept {
  event(std::string("identity:") +
        (record == context().vector ? "record" : "bad-record"));
  return context().vector->identity;
}

inline std::uint8_t __fastcall unit_class(
    const void* record, void*) noexcept {
  event(std::string("class:") +
        (record == context().vector ? "record" : "bad-record"));
  return context().vector->unit_class;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  caocao::native::unit_move_animation_dependencies() = {
      &identity,
      &unit_class,
  };
  const auto result = caocao::native::requires_animated_unit_move(&vector);
  caocao::native::reset_unit_move_animation_dependencies();
  std::ostringstream stream;
  stream << "case=" << vector.name << "|result=" << result
         << "|events=" << current.events;
  return stream.str();
}

}  // namespace unit_move_animation_test_support
