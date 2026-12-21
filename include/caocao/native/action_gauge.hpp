#pragma once

#include <cstdint>

namespace caocao::native {

using ActionGaugeLimitEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;

struct ActionGaugeDependencies {
  ActionGaugeLimitEntry limit_500_40721b;
  ActionGaugeLimitEntry limit_250_40724a;
};

ActionGaugeDependencies& action_gauge_dependencies() noexcept;
void reset_action_gauge_dependencies() noexcept;

// Native function 0x0045111C. Divide the requested gauge value by the
// action-record limit selected by mode zero or one, or by the fixed limit 100
// for every other mode. Mode two maps low-byte 0xFF to 100 before division.
// Both the percentage multiplication and its shift use native 32-bit unsigned
// wraparound and truncating division.
std::uint32_t __cdecl action_gauge_45111c(
    const void* record, std::uint32_t mode,
    std::uint32_t value) noexcept;

}  // namespace caocao::native
