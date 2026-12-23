#pragma once

#include <cstdint>

namespace caocao::native {

using ExceptionFrameDispatchEntry = std::uint32_t(__cdecl*)(
    void* exception_record, void* frame, std::uint32_t context,
    std::uint32_t frame_flags, void* dispatcher_data, void* object,
    void* frame_object, std::uint8_t state) noexcept;

ExceptionFrameDispatchEntry& exception_frame_dispatch_dependencies() noexcept;
void reset_exception_frame_dispatch_dependencies() noexcept;

// Forward the exception record, the pointer at frame + 0x0C, caller context,
// two fixed words, the fields at frame + 0x08 and + 0x10, and the frame itself
// to the exception dispatcher in native argument order.
void __cdecl exception_frame_handler_bridge(
    void* exception_record, void* frame, std::uint32_t context) noexcept;

}  // namespace caocao::native
