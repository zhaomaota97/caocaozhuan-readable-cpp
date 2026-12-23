#pragma once

#include <caocao/native/exception_frame_bridge.hpp>
#include <caocao/native/exception_register_bridge.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace exception_register_bridge_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t exception_record = 0U;
  std::uint32_t frame = 0U;
  std::uint32_t context = 0U;
  std::uint32_t frame_flags = 0U;
  std::uint32_t incoming_register = 0U;
  std::uint32_t result = 0U;
};

struct Context {
  void* exception_record = nullptr;
  void* frame = nullptr;
  void* incoming_register = nullptr;
  std::uint32_t result = 0U;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 7U) return {};
    vectors.push_back({fields[0], parse_word(fields[1]),
                       parse_word(fields[2]), parse_word(fields[3]),
                       parse_word(fields[4]), parse_word(fields[5]),
                       parse_word(fields[6])});
  }
  return vectors;
}

inline std::uint32_t __cdecl dispatch(
    void* exception_record, void* frame, std::uint32_t context_value,
    std::uint32_t frame_flags, void* incoming_register,
    void* dispatcher_data, void* object, std::uint8_t state) noexcept {
  auto& current = context();
  current.trace += "dispatch:";
  current.trace += exception_record == current.exception_record ? "RECORD"
                                                                : "MISMATCH";
  current.trace += ":";
  current.trace += frame == current.frame ? "FRAME" : "MISMATCH";
  current.trace += ":" + hex8(context_value) + ":" + hex8(frame_flags) + ":";
  current.trace += incoming_register == current.incoming_register
                       ? "INCOMING"
                       : "MISMATCH";
  current.trace += ":";
  current.trace += dispatcher_data == nullptr ? "NULL" : "MISMATCH";
  current.trace += ":";
  current.trace += object == nullptr ? "NULL" : "MISMATCH";
  current.trace += ":" + hex8(state) + "/";
  return current.result;
}

#if defined(_M_IX86)
__declspec(naked) std::uint32_t __cdecl invoke_with_eax(
    std::uint32_t, void*, void*, std::uint32_t, std::uint32_t) noexcept {
  __asm {
    push ebp
    mov ebp, esp
    cld
    mov eax, dword ptr [ebp + 8]
    push dword ptr [ebp + 18h]
    push dword ptr [ebp + 14h]
    push dword ptr [ebp + 10h]
    push dword ptr [ebp + 0Ch]
    call dispatch_register_exception_frame
    add esp, 10h
    pop ebp
    ret
  }
}
#else
inline std::uint32_t __cdecl invoke_with_eax(
    std::uint32_t, void* exception_record, void* frame,
    std::uint32_t context_value, std::uint32_t frame_flags) noexcept {
  return dispatch_register_exception_frame(
      exception_record, frame, context_value, frame_flags);
}
#endif

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.exception_record = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.exception_record));
  current.frame = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.frame));
  current.incoming_register = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.incoming_register));
  current.result = vector.result;
  current.trace.clear();
  reset_exception_frame_dispatch_dependencies();
  exception_frame_dispatch_dependencies() = &dispatch;
  const auto result = invoke_with_eax(
      vector.incoming_register, current.exception_record, current.frame,
      vector.context, vector.frame_flags);
  reset_exception_frame_dispatch_dependencies();

  std::string output = "name=";
  output.append(vector.name);
  output.append(" trace=");
  output.append(current.trace);
  output.append("result=");
  output.append(hex8(result));
  return output;
}

}  // namespace exception_register_bridge_test_support
