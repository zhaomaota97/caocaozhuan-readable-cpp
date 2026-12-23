#pragma once

#include <cstdint>

namespace caocao::native {

// Handle one native exception frame. Exceptional flag bits return one after
// marking the frame; otherwise dispatch with state one, conditionally unwind,
// then restore the saved stack and frame pointers and tail-jump to the
// continuation stored at frame + 0x18.
std::uint32_t __cdecl handle_exception_frame(
    void* exception_record, void* frame, std::uint32_t context) noexcept;

}  // namespace caocao::native
