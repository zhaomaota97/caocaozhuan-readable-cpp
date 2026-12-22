#pragma once

#include <cstdint>

namespace caocao::native {

using ListControlGradeQueryEntry = std::int32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second) noexcept;
using ListControlGradeFormatEntry = int(__cdecl*)(
    char* output, const char* format) noexcept;

struct ListControlGradeDependencies {
  ListControlGradeQueryEntry query_54;
  ListControlGradeFormatEntry format_literal;
};

ListControlGradeDependencies& list_control_grade_dependencies() noexcept;
void reset_list_control_grade_dependencies() noexcept;

// Native function 0x0046CC75. Query virtual slot +0x54 with the two low-byte
// arguments and map the signed result to the fixed empty, triangle, circle,
// double-circle, star or cross label and attribute id.
std::uint32_t __fastcall format_list_control_grade_46cc75(
    void* receiver, void* unused_edx, char* output, std::uint32_t first,
    std::uint32_t second) noexcept;

}  // namespace caocao::native
