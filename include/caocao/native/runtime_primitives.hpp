#pragma once

#include <cstdint>

namespace caocao::native {

using RuntimeTerminationEntry = std::uint32_t(__cdecl*)() noexcept;
using RuntimeTerminationHandler =
    std::uint32_t(__cdecl*)(std::uint32_t code) noexcept;

struct MainRuntimeAbortDependencies {
  RuntimeTerminationEntry* callback_slot;
  RuntimeTerminationEntry abort_crt;
};

struct CrtAbortDependencies {
  RuntimeTerminationHandler report_runtime_error;
  RuntimeTerminationHandler dispatch_signal_handler;
  RuntimeTerminationHandler exit_process;
};

MainRuntimeAbortDependencies& main_runtime_abort_dependencies() noexcept;
void reset_main_runtime_abort_dependencies() noexcept;

CrtAbortDependencies& crt_abort_dependencies() noexcept;
void reset_crt_abort_dependencies() noexcept;

struct RuntimeTerminationDependencies {
  RuntimeTerminationEntry abort;
};

struct CppExceptionRecord {
  std::uint32_t exception_code;
  std::uint32_t exception_flags;
  CppExceptionRecord* nested_record;
  void* exception_address;
  std::uint32_t parameter_count;
  std::uint32_t exception_information[3];
};

using CppExceptionObjectDestructor =
    std::uint32_t(__fastcall*)(std::uint32_t object);

RuntimeTerminationDependencies& runtime_termination_dependencies() noexcept;
void reset_runtime_termination_dependencies() noexcept;

// Run the optional registered callback and then the recovered CRT abort entry.
// The callback slot is read once. The CRT result is returned unchanged when a
// native test hook substitutes a returning implementation.
std::uint32_t __cdecl abort_main_runtime() noexcept;

// Preserve the VS 1998 CRT abort order: report category 0x0A, dispatch signal
// 0x16, then exit with status 3. A returning hook's final EAX value is returned.
std::uint32_t __cdecl abort_crt_runtime() noexcept;

// Call the recovered main-runtime termination entry and preserve its complete
// EAX result unchanged through the native call/return thunk.
std::uint32_t __cdecl abort_via_main() noexcept;

std::uint32_t native_strlen(const char* text) noexcept;

std::int32_t native_memcmp(
    const void* left, const void* right, std::uint32_t size) noexcept;

void* native_strncpy(
    char* destination, const char* source, std::uint32_t count) noexcept;

void* native_memset(
    void* destination, std::int32_t value, std::uint32_t size) noexcept;

void __stdcall raise_cpp_exception(
    std::uint32_t object, std::uint32_t type_info) noexcept;

std::uint32_t is_cpp_exception_record(
    void* const* exception_pointer) noexcept;

std::uint32_t detect_abnormal_termination() noexcept;

// Run the exception object's type-descriptor destructor entry. The original
// virtual deleting-destructor thunk receives the object in ECX and this call
// preserves the complete 32-bit EAX result. A missing record returns the
// caller's FS:[0] registration value; a missing destructor returns zero.
std::uint32_t __cdecl destruct_cpp_exception_object(
    CppExceptionRecord* record);

// Pop the native return address and first stack
// argument, load that argument into ECX, replace the remaining stack dword
// with the return address, and tail-jump to the target address supplied as the
// second argument. This is the compiler-generated adjustor thunk, not a normal
// C++ call and has no C++ prologue or epilogue.
extern "C" std::uint32_t __stdcall native_adjustor(
    std::uint32_t adjustment, void* target) noexcept;

}  // namespace caocao::native
