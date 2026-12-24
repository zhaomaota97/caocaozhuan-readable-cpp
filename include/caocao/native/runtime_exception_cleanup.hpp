#pragma once

#include <caocao/native/object_lifecycle.hpp>

#include <cstdint>

namespace caocao::native {

using ExceptionRangeCleanupEntry = void(__stdcall*)(
    void* base_end, std::uint32_t stride, std::int32_t count,
    ObjectDestructor destroy) noexcept;

struct ExceptionRangeCleanupDependencies {
  ExceptionRangeCleanupEntry destroy_range;
};

ExceptionRangeCleanupDependencies&
exception_range_cleanup_dependencies() noexcept;
void reset_exception_range_cleanup_dependencies() noexcept;

// Recover the cleanup funclet at 0x004814B8. The original compiler code uses
// its caller's EBP and live ESI, EBX and EDI registers. They are explicit here
// so the source can be compiled outside that private stack frame.
void __cdecl cleanup_objects_before_base(
    const std::uint32_t* caller_frame, std::uint32_t base,
    std::uint32_t stride, std::uint32_t count,
    std::uint32_t destroy_address) noexcept;

// Recover the cleanup funclet at 0x00481559 with the same explicit caller-frame
// convention. Its range starts at frame + 8 and advances by frame + 0x0C.
void __cdecl cleanup_objects_after_base(
    const std::uint32_t* caller_frame, std::uint32_t base,
    std::uint32_t destroy_address) noexcept;

}  // namespace caocao::native
