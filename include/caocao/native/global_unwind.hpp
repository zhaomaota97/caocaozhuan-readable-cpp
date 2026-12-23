#pragma once

namespace caocao::native {

using GlobalUnwindEntry = void(__cdecl*)(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept;

GlobalUnwindEntry& global_unwind_dependencies() noexcept;
void reset_global_unwind_dependencies() noexcept;

// Forward the caller frame and fixed continuation to the recovered RtlUnwind
// entry with a null exception record and null return value.
void __cdecl global_unwind(void* target_frame) noexcept;

}  // namespace caocao::native
