#pragma once

#include <cstdint>

namespace caocao::native {

using DialogMessageGetItemEntry = void* (__stdcall*)(
    void* dialog, std::int32_t identifier) noexcept;
using DialogMessageEndDialogEntry = int (__stdcall*)(
    void* dialog, std::int32_t result) noexcept;

struct DialogMessageForwarderDependencies {
  DialogMessageGetItemEntry get_dlg_item;
  DialogMessageEndDialogEntry end_dialog;
};

DialogMessageForwarderDependencies&
dialog_message_forwarder_dependencies() noexcept;
void reset_dialog_message_forwarder_dependencies() noexcept;

// Native function 0x0046EA8E. Read control 0x521 from receiver +0x04 and
// invoke virtual slot +0x24 on the nested object at receiver +0x24 with
// (window, WM_INITDIALOG, control, 0x521). The virtual result is discarded.
void __fastcall initialize_nested_dialog_run_slot_1(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0046EB6B. Identical to 0x0046EA8E at the instruction
// level, including the single GetDlgItem call and fixed 0x521 lParam.
void __fastcall initialize_nested_dialog_run_slot_2(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0046F2E7. On WM_COMMAND, first end the dialog at
// receiver +0x04 with the low 16 bits of wparam. Always forward the complete
// message, wparam and lparam through virtual slot +0x04 and return its result.
std::uint32_t __fastcall forward_dialog_message(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;

}  // namespace caocao::native
