#pragma once

#include <cstdint>

namespace caocao::native {

using NestedExceptionHandler = std::uint32_t(__cdecl*)(
    void*, void*, uintptr_t, uintptr_t, std::uint32_t*, void*, void*,
    std::uint32_t);

struct ExceptionDispatchEntryDependencies {
  void (__cdecl* terminate)();
  void (__cdecl* dispatch_cpp)(void*, void*, uintptr_t, uintptr_t,
                               std::uint32_t*, std::uint32_t, void*, void*);
  void (__cdecl* cleanup_chain)(void*, uintptr_t, std::uint32_t*,
                                std::int32_t);
};

ExceptionDispatchEntryDependencies& exception_dispatch_entry_dependencies() noexcept;
void reset_exception_dispatch_entry_dependencies() noexcept;

// Recover 0x00481D20. Validate metadata version 0x19930520 and dispatch either
// a nested x64-era C++ handler, the full 0x00481DF0 catch search, or the unwind
// cleanup chain for exceptional records. Non-nested and remaining paths return 1.
std::uint32_t __cdecl dispatch_exception_entry(
    void* exception_record, void* frame_object, uintptr_t context,
    uintptr_t unwind_data, std::uint32_t* metadata, void* catch_object,
    void* original_frame, std::uint32_t exceptional_flag);

}  // namespace caocao::native
