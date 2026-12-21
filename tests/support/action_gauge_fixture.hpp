#pragma once

#include <caocao/native/action_gauge.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_gauge_test_support {

struct Vector {
  std::string name;
  std::uint32_t mode = 0;
  std::uint32_t limit = 0;
  std::uint32_t value = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 4U) continue;
    vectors.push_back({fields[0], number(fields[1]), number(fields[2]),
                       number(fields[3])});
  }
  return vectors;
}

inline std::uint32_t __fastcall score_500(const void*, void*) noexcept {
  context().events += "limit=500/";
  return context().vector->limit;
}

inline std::uint32_t __fastcall score_250(const void*, void*) noexcept {
  context().events += "limit=250/";
  return context().vector->limit;
}

inline void install_dependencies() {
  caocao::native::action_gauge_dependencies() = {
      &score_500,
      &score_250,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  install_dependencies();
  const auto result = caocao::native::action_gauge_45111c(
      reinterpret_cast<const void*>(static_cast<std::uintptr_t>(0x00700000U)),
      vector.mode, vector.value);
  caocao::native::reset_action_gauge_dependencies();
  return "name=" + vector.name + " result=" + hex8(result) +
      " events=" + current.events;
}

}  // namespace action_gauge_test_support
