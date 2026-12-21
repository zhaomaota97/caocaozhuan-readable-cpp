#pragma once

#include <cstdint>

namespace caocao::native {

// Native function 0x00406F54. Select by the low argument byte, then store the
// unsigned-clamped value in one fixed receiver field: selectors 0 through 4
// target bytes +0x15 through +0x19 with limit 0xFF, selector 5 targets dword
// +0x1C with limit 500, and selector 6 targets byte +0x20 with limit 250.
void __fastcall store_bounded_parameter_406f54(
    void* object, void* unused_edx, std::uint32_t selector,
    std::uint32_t value) noexcept;

}  // namespace caocao::native
