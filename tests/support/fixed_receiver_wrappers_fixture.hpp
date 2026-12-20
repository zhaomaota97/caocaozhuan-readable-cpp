#pragma once

#include <caocao/native/fixed_receiver_wrappers.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace fixed_receiver_wrappers_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t callee_result;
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
    std::array<std::string, 3> fields;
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
                       parse_hex(fields[2])});
  }
  return vectors;
}

inline void append_method_event(const char* method, void* receiver) {
  auto& events = context().events;
  events += "method=";
  events += method;
  events += ":object=";
  events += hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver)));
  events += ";";
}

inline std::uint32_t __fastcall initialize_492f90(void* receiver, void*) noexcept {
  append_method_event("00418a30", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall destroy_492f90(void* receiver, void*) noexcept {
  append_method_event("00418a10", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall initialize_4b3d08(void* receiver, void*) noexcept {
  append_method_event("0044f8a0", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall destroy_4b3d08(void* receiver, void*) noexcept {
  append_method_event("0044a2fc", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall initialize_4b5e98(void* receiver, void*) noexcept {
  append_method_event("0045f6b0", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall destroy_4b5e98(void* receiver, void*) noexcept {
  append_method_event("0045f720", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall initialize_4b69b8(void* receiver, void*) noexcept {
  append_method_event("004743ce", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall destroy_4b69b0(void* receiver, void*) noexcept {
  append_method_event("0047463f", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall destroy_4b6cc8(void* receiver, void*) noexcept {
  append_method_event("0040e1f0", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl invoke_42b5f0(std::uint32_t value) noexcept {
  context().events += "call=0042b5f0:argument=" + hex32(value) + ";";
  return context().vector->callee_result;
}

inline void install_dependencies() {
  caocao::native::fixed_receiver_wrapper_dependencies() = {
      &initialize_492f90,
      &destroy_492f90,
      &initialize_4b3d08,
      &destroy_4b3d08,
      &initialize_4b5e98,
      &destroy_4b5e98,
      &initialize_4b69b8,
      &destroy_4b69b0,
      &destroy_4b6cc8,
      &invoke_42b5f0,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  install_dependencies();

  using namespace caocao::native;
  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x004109BFU: result = initialize_fixed_492f90_4109bf(); break;
    case 0x004109E0U: result = destroy_fixed_492f90_4109e0(); break;
    case 0x00449A9FU: result = initialize_fixed_4b3d08_449a9f(); break;
    case 0x00449C9FU: result = destroy_fixed_4b3d08_449c9f(); break;
    case 0x0045E66AU: result = initialize_fixed_4b5e98_45e66a(); break;
    case 0x0045E68BU: result = destroy_fixed_4b5e98_45e68b(); break;
    case 0x00474380U: result = initialize_fixed_4b69b8_474380(); break;
    case 0x004743BFU: result = destroy_fixed_4b69b0_4743bf(); break;
    case 0x00479155U: result = destroy_fixed_4b6cc8_479155(); break;
    case 0x0042B7B7U: result = invoke_fixed_one_42b7b7(); break;
    default:
      reset_fixed_receiver_wrapper_dependencies();
      return {};
  }

  reset_fixed_receiver_wrapper_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" + current.events;
}

}  // namespace fixed_receiver_wrappers_test_support
