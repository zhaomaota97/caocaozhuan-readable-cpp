#pragma once

#include <caocao/native/ranged_record_lookup.hpp>

#include <cstdint>

namespace caocao::native {

struct ExceptionTranslationFrame {
  void* exception_code_pointer;
  uintptr_t caller_context;
  void* previous_registration;
  void* exception_handler;
  RangedRecordTable* dispatch_table;
  void* exception_object;
  void* continuation;
  void* frame_parameter;
  void* fixed_continuation;
  void* saved_stack_pointer;
  void* saved_frame_pointer;
  std::uint32_t unwind_state;
};

using ExceptionCatchTranslationEntry =
    std::uint32_t(__cdecl*)(std::uint32_t, ExceptionTranslationFrame*);

using ExceptionTranslationInvoker = std::uint32_t(__cdecl*)(
    ExceptionCatchTranslationEntry, std::uint32_t,
    ExceptionTranslationFrame*);

struct ExceptionTranslationDependencies {
  ExceptionCatchTranslationEntry* callback_slot;
  ExceptionTranslationInvoker invoke;
};

ExceptionTranslationDependencies&
exception_translation_dependencies() noexcept;
void reset_exception_translation_dependencies() noexcept;
ExceptionCatchTranslationEntry exception_catch_translation_entry() noexcept;

// Recover 0x00480D10. Build the native translation frame from the seven
// incoming arguments, call the globally installed translator with the first
// dword of the exception record and the frame, return zero after a normal
// callback regardless of its EAX value, and return one when translation raises
// through the installed frame.
std::uint32_t __cdecl dispatch_exception_translation(
    void* exception_record, void* frame_object, uintptr_t context,
    uintptr_t unused_unwind_data, RangedRecordTable* table,
    void* handler_state, void* unwind_frame);

}  // namespace caocao::native
