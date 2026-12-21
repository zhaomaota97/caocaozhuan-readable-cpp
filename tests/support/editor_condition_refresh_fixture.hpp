#pragma once

#include <caocao/native/editor_condition_refresh.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace editor_condition_refresh_test_support {

struct Vector {
  std::string name;
  std::uint32_t predicate_result;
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
    std::string predicate_result;
    if (!(row >> vector.name >> predicate_result)) continue;
    vector.predicate_result = parse_hex(predicate_result);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t address_of(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uint32_t __cdecl capture_predicate() noexcept {
  auto& current = context();
  current.events += "predicate:result=" +
      hex32(current.vector->predicate_result) + ";";
  return current.vector->predicate_result;
}

inline void __fastcall capture_store(
    void* object, void*, std::uint32_t value) noexcept {
  context().events += "store:object=" + hex32(address_of(object)) +
      ":value=" + hex32(value) + ";";
}

inline void __fastcall capture_refresh(void* object, void*) noexcept {
  context().events += "refresh:object=" + hex32(address_of(object)) + ";";
}

inline caocao::native::EditorConditionRefreshDependencies dependencies() {
  return {&capture_predicate, &capture_store, &capture_refresh};
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.events.clear();

  using namespace caocao::native;
  reset_editor_condition_refresh_dependencies();
  editor_condition_refresh_dependencies() = dependencies();
  refresh_editor_condition_449cae();
  reset_editor_condition_refresh_dependencies();
  return "name=" + input.name + " events=" + current.events;
}

}  // namespace editor_condition_refresh_test_support
