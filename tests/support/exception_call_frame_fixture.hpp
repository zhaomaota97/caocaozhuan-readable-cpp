#pragma once

#include <caocao/native/exception_call_frame.hpp>
#include <caocao/native/exception_frame_bridge.hpp>

#include <intrin.h>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace exception_call_frame_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t frame_object = 0U;
  std::uint32_t handler_data = 0U;
  std::uint32_t callback = 0U;
  std::uint32_t state_seed = 0U;
  std::int32_t call_type = 0;
  std::uint32_t result = 0U;
};

struct Context {
  void* frame_object = nullptr;
  void* handler_data = nullptr;
  void* callback = nullptr;
  void* previous = nullptr;
  void* handler = nullptr;
  std::uint32_t state = 0U;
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
                       parse_word(fields[4]),
                       static_cast<std::int32_t>(parse_word(fields[5])),
                       parse_word(fields[6])});
  }
  return vectors;
}

inline void* from_word(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline std::uint32_t captured_exception_list = 0U;

inline std::uint32_t __cdecl record_call_setting_frame(
    void* callback, void* frame_object, std::int32_t call_type) noexcept {
  auto& current = context();
  const auto* registration =
      reinterpret_cast<const std::uint32_t*>(
          static_cast<std::uintptr_t>(captured_exception_list));
  current.trace += "call:";
  current.trace += callback == current.callback ? "CALLBACK" : "MISMATCH";
  current.trace += ":";
  current.trace += frame_object == current.frame_object ? "FRAME" : "MISMATCH";
  current.trace += ":" + hex8(static_cast<std::uint32_t>(call_type));
  current.trace += ":";
  current.trace += from_word(registration[0]) == current.previous
                       ? "PREVIOUS"
                       : "MISMATCH";
  current.trace += ":";
  current.trace += from_word(registration[1]) == current.handler
                       ? "HANDLER"
                       : "MISMATCH";
  current.trace += ":";
  current.trace += from_word(registration[2]) == current.handler_data
                       ? "DATA"
                       : "MISMATCH";
  current.trace += ":";
  current.trace += from_word(registration[3]) == current.frame_object
                       ? "OBJECT"
                       : "MISMATCH";
  current.trace += ":";
  current.trace += registration[4] == current.state ? "STATE" : "MISMATCH";
  current.trace += "/";
  return current.result;
}

#if defined(_M_IX86)
__declspec(naked) inline std::uint32_t __stdcall call_setting_frame(
    void*, void*, std::int32_t) noexcept {
  __asm {
    push ebp
    mov ebp, esp
    mov eax, dword ptr fs:[0]
    mov dword ptr captured_exception_list, eax
    push dword ptr [ebp + 10h]
    push dword ptr [ebp + 0Ch]
    push dword ptr [ebp + 8]
    call record_call_setting_frame
    add esp, 0Ch
    pop ebp
    ret 0Ch
  }
}
#else
inline std::uint32_t __stdcall call_setting_frame(
    void* callback, void* frame_object, std::int32_t call_type) noexcept {
  captured_exception_list = __readfsdword(0);
  return record_call_setting_frame(callback, frame_object, call_type);
}
#endif

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.frame_object = from_word(vector.frame_object);
  current.handler_data = from_word(vector.handler_data);
  current.callback = from_word(vector.callback);
  current.previous = from_word(__readfsdword(0));
  current.handler = from_word(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(&exception_frame_handler_bridge)));
  current.state = vector.state_seed + 1U;
  current.result = vector.result;
  current.trace.clear();
  reset_call_setting_frame_dependencies();
  call_setting_frame_dependencies() = &call_setting_frame;
  const auto result = call_frame_with_exception_handler(
      current.frame_object, current.handler_data, current.callback,
      vector.state_seed, vector.call_type);
  reset_call_setting_frame_dependencies();

  std::string output = "name=";
  output.append(vector.name);
  output.append(" trace=");
  output.append(current.trace);
  output.append("restored=");
  output.append(from_word(__readfsdword(0)) == current.previous ? "YES"
                                                               : "NO");
  output.append(" result=");
  output.append(hex8(result));
  return output;
}

}  // namespace exception_call_frame_test_support
