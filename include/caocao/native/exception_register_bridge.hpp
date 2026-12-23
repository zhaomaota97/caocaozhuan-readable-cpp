#pragma once

#include <cstdint>

namespace caocao::native {

// Forward four stack arguments plus the incoming EAX value to the native
// exception dispatcher. The implicit register value is fixed by the caller's
// native ABI and must not be replaced by a normal C++ parameter.
std::uint32_t __cdecl dispatch_register_exception_frame(
    void* exception_record, void* frame, std::uint32_t context,
    std::uint32_t frame_flags) noexcept;

}  // namespace caocao::native
