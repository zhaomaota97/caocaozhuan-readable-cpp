#pragma once

#include <cstdint>

namespace caocao::native {

using DialogStackConstructEntry = void* (__fastcall*)(void*, void*) noexcept;
using DialogStackOpenEntry = std::intptr_t (__fastcall*)(
    void*, void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept;
using DialogStackDestroyEntry = std::uint32_t (__fastcall*)(void*, void*) noexcept;

struct DialogStackDependencies {
  DialogStackConstructEntry construct_text_window;
  DialogStackOpenEntry open_dialog;
  DialogStackDestroyEntry destroy_text_window;
};

DialogStackDependencies& dialog_stack_dependencies() noexcept;
void reset_dialog_stack_dependencies() noexcept;

// Native function 0x0040BEF7. Construct a 0x40-byte text-window receiver on the
// stack, open resource 0xA7 through the native row-dialog entry, then destroy
// the receiver unconditionally.
void __cdecl open_row_dialog_40bef7(
    void* parent, std::uint32_t index, std::uint32_t value_28,
    std::uint32_t value_29) noexcept;

}  // namespace caocao::native
