#pragma once

#include <cstdint>

namespace caocao::native {

using InactiveUnitResetEntry = void(__fastcall*)(
    void* unit_record, void* unused_edx, std::uint32_t first,
    std::uint32_t second) noexcept;

struct InactiveUnitCleanupDependencies {
  InactiveUnitResetEntry reset_inactive_unit_441744;
};

InactiveUnitCleanupDependencies&
inactive_unit_cleanup_dependencies() noexcept;
void reset_inactive_unit_cleanup_dependencies() noexcept;

// Native function 0x0044CC03. Scan fixed unit records 0 through 0x72 in
// ascending order. A configured record (byte +0x0C equal to two) whose dword at
// +0x10 is zero is reset through 0x00441744 with two zero arguments.
void __cdecl cleanup_inactive_units_44cc03() noexcept;

}  // namespace caocao::native
