#pragma once

#include <cstdint>

namespace caocao::native {

// Resume execution from a saved MSVC exception frame as 0x00480B90 does:
// unlink the current FS:[0] registration node, load the saved stack pointer at
// registration-4, load the saved EBP at registration+0x0C, and tail-jump to the
// supplied continuation. The continuation consumes both original arguments by
// returning with RET 8.
void __stdcall resume_native_exception_context(
    void* continuation, void* registration) noexcept;

}  // namespace caocao::native
