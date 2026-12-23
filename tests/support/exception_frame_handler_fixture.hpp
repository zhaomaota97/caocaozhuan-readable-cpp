#pragma once

#include <caocao/native/exception_frame_bridge.hpp>
#include <caocao/native/exception_frame_handler.hpp>
#include <caocao/native/import_thunks.hpp>

#include <intrin.h>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace exception_frame_handler_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t exception_flags = 0U;
  std::uint32_t target = 0U;
  std::uint32_t dispatcher_data = 0U;
  std::uint32_t object = 0U;
  std::uint32_t frame_object = 0U;
  std::uint32_t dispatched_state = 0U;
  std::uint32_t continuation_result = 0U;
};

struct Context {
  void* exception_record = nullptr;
  void* frame = nullptr;
  void* target = nullptr;
  void* dispatcher_data = nullptr;
  void* object = nullptr;
  void* frame_object = nullptr;
  std::uint32_t dispatched_state = 0U;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t saved_caller_stack = 0U;
inline std::uint32_t saved_caller_ebx = 0U;
inline std::uint32_t saved_caller_esi = 0U;
inline std::uint32_t saved_caller_edi = 0U;
inline std::uint32_t continuation_result = 0U;
inline std::uint32_t captured_frame = 0U;
inline std::uint32_t captured_stack = 0U;
inline std::uint32_t captured_frame_pointer = 0U;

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
    if (fields.size() != 8U) return {};
    vectors.push_back({fields[0], parse_word(fields[1]),
                       parse_word(fields[2]), parse_word(fields[3]),
                       parse_word(fields[4]), parse_word(fields[5]),
                       parse_word(fields[6]), parse_word(fields[7])});
  }
  return vectors;
}

inline void store_word(
    std::uint32_t* words, std::uint32_t offset, std::uint32_t value) noexcept {
  words[offset / 4U] = value;
}

inline std::uint32_t __cdecl dispatch(
    void* exception_record, void* target, std::uint32_t context_value,
    std::uint32_t frame_flags, void* dispatcher_data, void* object,
    void* frame_object, std::uint8_t state) noexcept {
  auto& current = context();
  current.trace += "dispatch:";
  current.trace += exception_record == current.exception_record ? "RECORD"
                                                                : "MISMATCH";
  current.trace += ":";
  current.trace += target == current.target ? "TARGET" : "MISMATCH";
  current.trace += ":" + hex8(context_value) + ":" + hex8(frame_flags) + ":";
  current.trace += dispatcher_data == current.dispatcher_data ? "DATA"
                                                              : "MISMATCH";
  current.trace += ":";
  current.trace += object == current.object ? "OBJECT" : "MISMATCH";
  current.trace += ":";
  current.trace += frame_object == current.frame_object ? "FRAME_OBJECT"
                                                        : "MISMATCH";
  current.trace += ":" + hex8(state) + "/";
  store_word(static_cast<std::uint32_t*>(current.frame), 0x24U,
             current.dispatched_state);
  return 0xA5A50000U;
}

inline void __cdecl record_unwind(
    void* target_frame, void* continuation, void* exception_record,
    void* return_value) noexcept {
  auto& current = context();
  current.trace += "unwind:";
  current.trace += target_frame == current.frame ? "FRAME" : "MISMATCH";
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

__declspec(naked) inline std::uint32_t __cdecl continuation_entry() noexcept {
  __asm {
    mov dword ptr captured_frame, ebx
    mov dword ptr captured_stack, esp
    mov dword ptr captured_frame_pointer, ebp
    mov eax, dword ptr continuation_result
    ret
  }
}

__declspec(naked) inline void __cdecl continuation_finish() noexcept {
  __asm {
    mov esp, dword ptr saved_caller_stack
    pop ebp
    mov ebx, dword ptr saved_caller_ebx
    mov esi, dword ptr saved_caller_esi
    mov edi, dword ptr saved_caller_edi
    ret
  }
}

__declspec(naked) inline std::uint32_t __cdecl invoke_exception_frame(
    void*, void*, std::uint32_t) noexcept {
  __asm {
    push ebp
    mov ebp, esp
    mov dword ptr saved_caller_stack, esp
    mov dword ptr saved_caller_ebx, ebx
    mov dword ptr saved_caller_esi, esi
    mov dword ptr saved_caller_edi, edi
    push dword ptr [ebp + 10h]
    push dword ptr [ebp + 0Ch]
    push dword ptr [ebp + 8]
    call handle_exception_frame
    add esp, 0Ch
    pop ebp
    ret
  }
}
#pragma warning(pop)
#else
inline void __stdcall unwind_hook(
    void* target_frame, void* continuation, void* exception_record,
    void* return_value) noexcept {
  record_unwind(target_frame, continuation, exception_record, return_value);
}

inline std::uint32_t invoke_exception_frame(
    void* exception_record, void* frame, std::uint32_t context_value) noexcept {
  return handle_exception_frame(exception_record, frame, context_value);
}
#endif

inline const char* pointer_status(
    std::uint32_t actual, std::uint32_t expected, const char* name) noexcept {
  if (actual == 0U) return "NONE";
  return actual == expected ? name : "MISMATCH";
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  std::array<std::uint32_t, 10> frame{};
  std::array<std::uint32_t, 2> exception_record{};
  std::array<std::uint32_t, 0x40> fake_stack{};
  std::array<std::uint32_t, 4> fake_frame_pointer{};
  exception_record[1] = vector.exception_flags;
  store_word(frame.data(), 0x08U, vector.dispatcher_data);
  store_word(frame.data(), 0x0CU, vector.target);
  store_word(frame.data(), 0x10U, vector.object);
  store_word(frame.data(), 0x14U, vector.frame_object);
  store_word(frame.data(), 0x18U, static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(&continuation_entry)));
  store_word(frame.data(), 0x1CU, static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(fake_stack.data() + 0x20U)));
  store_word(frame.data(), 0x20U, static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(fake_frame_pointer.data())));
  store_word(frame.data(), 0x24U, 0U);
  *reinterpret_cast<std::uint32_t*>(fake_stack.data() + 0x20U) =
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(&continuation_finish));

  current.exception_record = exception_record.data();
  current.frame = frame.data();
  current.target = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.target));
  current.dispatcher_data = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.dispatcher_data));
  current.object = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.object));
  current.frame_object = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.frame_object));
  current.dispatched_state = vector.dispatched_state;
  continuation_result = vector.continuation_result;
  captured_frame = 0U;
  captured_stack = 0U;
  captured_frame_pointer = 0U;
  current.trace.clear();
  reset_exception_frame_dispatch_dependencies();
  exception_frame_dispatch_dependencies() = &dispatch;
  set_rtl_unwind_entry(&unwind_hook);
  const auto result = invoke_exception_frame(
      current.exception_record, current.frame, 0x12345678U);
  set_rtl_unwind_entry(nullptr);
  reset_exception_frame_dispatch_dependencies();

  const auto frame_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(frame.data()));
  const auto stack_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(fake_stack.data() + 0x20U));
  const auto frame_pointer_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(fake_frame_pointer.data()));
  std::string output = "name=";
  output.append(vector.name);
  output.append(" trace=");
  output.append(current.trace);
  output.append("continuation=");
  output.append(pointer_status(captured_frame, frame_address, "FRAME"));
  output.append(":");
  output.append(pointer_status(captured_stack, stack_address, "STACK"));
  output.append(":");
  output.append(pointer_status(
      captured_frame_pointer, frame_pointer_address, "EBP"));
  output.append(" state=");
  output.append(hex8(frame[9]));
  output.append(" flags=");
  output.append(hex8(exception_record[1]));
  output.append(" result=");
  output.append(hex8(result));
  return output;
}

}  // namespace exception_frame_handler_test_support
