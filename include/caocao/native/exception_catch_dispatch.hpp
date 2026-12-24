#pragma once

#include <cstdint>

namespace caocao::native {

struct ExceptionCatchDispatchDependencies {
  void (__cdecl* copy_object)(void*, void*, const void*, const void*);
  void (__stdcall* unwind_frame)(void*, void*);
  void (__cdecl* cleanup_chain)(void*, void*, const void*, std::int32_t);
  std::uint32_t (__cdecl* run_handler)(void*, void*, void*, void*, void*,
                                       std::uint32_t, std::int32_t);
  void (__stdcall* resume)(void*, void*);
};

ExceptionCatchDispatchDependencies& exception_catch_dispatch_dependencies() noexcept;
void reset_exception_catch_dispatch_dependencies() noexcept;

// Recover 0x00482250. Optionally copy the catch object, unwind to the supplied
// frame or the current object, clean the frame chain through the entry's start
// index, publish the entry's end index plus one, run the one-shot handler with
// language value 0x100, and resume from a nonzero continuation result.
void __cdecl dispatch_exception_catch(
    void* exception_record, void* frame_object, void* catch_type,
    void* unwind_data, const void* chain_table, const void* handler_descriptor,
    const void* object_descriptor, const std::int32_t* chain_entry,
    std::uint32_t handler_state, void* unwind_frame);

}  // namespace caocao::native
