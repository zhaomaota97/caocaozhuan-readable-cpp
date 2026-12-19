#pragma once

#include <cstdint>

namespace caocao::native {

std::uint32_t native_strlen_4813c0(const char* text) noexcept;

std::int32_t native_memcmp_481280(
    const void* left, const void* right, std::uint32_t size) noexcept;

void* native_strncpy_484b60(
    char* destination, const char* source, std::uint32_t count) noexcept;

void* native_memset_480b30(
    void* destination, std::int32_t value, std::uint32_t size) noexcept;

void raise_cpp_exception_481030(
    std::uint32_t object, std::uint32_t type_info) noexcept;

std::uint32_t is_cpp_exception_record_482430(
    void* const* exception_pointer) noexcept;

std::uint32_t abnormal_termination_480f9a() noexcept;

}  // namespace caocao::native
