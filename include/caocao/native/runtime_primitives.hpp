#pragma once

#include <cstdint>

namespace caocao::native {

using RuntimeTerminationEntry = std::uint32_t(__cdecl*)() noexcept;

struct RuntimeTerminationDependencies {
  RuntimeTerminationEntry abort_482770;
};

RuntimeTerminationDependencies& runtime_termination_dependencies() noexcept;
void reset_runtime_termination_dependencies() noexcept;

// Native function 0x0048286E. Call 0x00482770 and preserve its complete EAX
// result unchanged through the native call/return thunk.
std::uint32_t __cdecl abort_via_482770_48286e() noexcept;

std::uint32_t native_strlen_4813c0(const char* text) noexcept;

std::int32_t native_memcmp_481280(
    const void* left, const void* right, std::uint32_t size) noexcept;

void* native_strncpy_484b60(
    char* destination, const char* source, std::uint32_t count) noexcept;

void* native_memset_480b30(
    void* destination, std::int32_t value, std::uint32_t size) noexcept;

void __stdcall raise_cpp_exception_481030(
    std::uint32_t object, std::uint32_t type_info) noexcept;

std::uint32_t is_cpp_exception_record_482430(
    void* const* exception_pointer) noexcept;

std::uint32_t abnormal_termination_480f9a() noexcept;

}  // namespace caocao::native
