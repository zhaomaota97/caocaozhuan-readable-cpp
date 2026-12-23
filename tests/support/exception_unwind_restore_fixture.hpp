#pragma once

#include <caocao/native/exception_unwind_restore.hpp>
#include <caocao/native/import_thunks.hpp>

#include <intrin.h>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace exception_unwind_restore_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t target_frame = 0U;
  std::uint32_t exception_flags = 0U;
};

struct Context {
  void* target_frame = nullptr;
  void* exception_record = nullptr;
  std::uint32_t previous = 0U;
  std::uint32_t previous_next = 0U;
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
    if (fields.size() != 3U) return {};
    vectors.push_back({fields[0], parse_word(fields[1]),
                       parse_word(fields[2])});
  }
  return vectors;
}

inline std::uint32_t fake_registration[2]{};

inline void __cdecl record_unwind(
    void* target_frame, void* continuation, void* exception_record,
    void* return_value) noexcept {
  auto& current = context();
  current.trace += "unwind:";
  current.trace += target_frame == current.target_frame ? "TARGET"
                                                        : "MISMATCH";
  current.trace += ":";
  current.trace += hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(continuation)));
  current.trace += ":";
  current.trace += exception_record == current.exception_record ? "RECORD"
                                                                : "MISMATCH";
  current.trace += ":";
  current.trace += return_value == nullptr ? "NULL" : "MISMATCH";
  current.trace += "/";
}

#if defined(_M_IX86)
#pragma warning(push)
#pragma warning(disable : 4733)
__declspec(naked) inline void __stdcall unwind_hook(
    void*, void*, void*, void*) noexcept {
  __asm {
    push ebp
    mov ebp, esp
    push dword ptr [ebp + 14h]
    push dword ptr [ebp + 10h]
    push dword ptr [ebp + 0Ch]
    push dword ptr [ebp + 8]
    call record_unwind
    add esp, 10h
    mov eax, dword ptr fs:[0]
    mov eax, dword ptr [eax]
    mov dword ptr fs:[0], eax
    pop ebp
    ret 10h
  }
}
#pragma warning(pop)
#else
inline void __stdcall unwind_hook(
    void* target_frame, void* continuation, void* exception_record,
    void* return_value) noexcept {
  record_unwind(target_frame, continuation, exception_record, return_value);
}
#endif

inline std::string run(const Vector& vector) {
  auto& current = context();
  std::array<std::uint32_t, 2> exception_record{};
  exception_record[1] = vector.exception_flags;
  current.target_frame = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.target_frame));
  current.exception_record = exception_record.data();
  current.previous = __readfsdword(0);
  current.previous_next = *reinterpret_cast<const std::uint32_t*>(
      static_cast<std::uintptr_t>(current.previous));
  current.trace.clear();
  set_rtl_unwind_entry(&unwind_hook);
  unwind_exception_frame(current.target_frame, current.exception_record);
  set_rtl_unwind_entry(nullptr);

  auto* const previous = reinterpret_cast<const std::uint32_t*>(
      static_cast<std::uintptr_t>(current.previous));
  std::string output = "name=";
  output.append(vector.name);
  output.append(" trace=");
  output.append(current.trace);
  output.append("restored=");
  output.append(__readfsdword(0) == current.previous ? "YES" : "NO");
  output.append(" chain=");
  output.append(previous[0] == current.previous_next ? "YES" : "NO");
  output.append(" flags=");
  output.append(hex8(exception_record[1]));
  return output;
}

}  // namespace exception_unwind_restore_test_support
