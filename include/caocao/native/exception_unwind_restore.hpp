#pragma once

namespace caocao::native {

// Unwind to the supplied frame with the fixed continuation, clear the
// exception record's unwind flag, publish the resulting head into the saved
// registration node, and restore that saved node as the thread exception list.
void __stdcall unwind_exception_frame(
    void* target_frame, void* exception_record) noexcept;

}  // namespace caocao::native
