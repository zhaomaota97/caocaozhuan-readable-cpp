#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

using DialogTrackingAllocateEntry = void* (__cdecl*)(std::uint32_t size) noexcept;
using DialogTrackingInitializeEntry = void* (__fastcall*)(void* allocation) noexcept;
using DialogTrackingRegisterEntry = std::uint32_t (__fastcall*)(
    void* map, void* unused_edx, std::uint32_t window, void* holder) noexcept;
using DialogTrackingLookupEntry = std::uint32_t (*)(
    const void* head, std::uint32_t key, std::uint32_t* output) noexcept;
using DialogTrackingReparentEntry = void (__cdecl*)(void* parent) noexcept;
using DialogTrackingRepaintEntry = void (__cdecl*)(
    void* window, std::uintptr_t ignored_wparam) noexcept;
using DialogTrackingCharBoldEntry = void (__stdcall*)(
    void* object, std::uint32_t command) noexcept;
using DialogTrackingVtableNoArgsEntry = std::uint32_t (__cdecl*)(
    void* receiver, std::size_t offset) noexcept;
using DialogTrackingVtableTwoArgsEntry = std::uint32_t (__cdecl*)(
    void* receiver, std::size_t offset, std::uintptr_t first,
    std::uintptr_t second) noexcept;
using DialogTrackingVtableThreeArgsEntry = std::uint32_t (__cdecl*)(
    void* receiver, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

struct DialogTrackingProcedureDependencies {
  DialogTrackingAllocateEntry allocate_receiver_map;
  DialogTrackingInitializeEntry initialize_receiver_map;
  DialogTrackingRegisterEntry register_receiver;
  DialogTrackingLookupEntry lookup_receiver;
  DialogTrackingReparentEntry reparent_47252b;
  DialogTrackingRepaintEntry repaint_47257e;
  DialogTrackingCharBoldEntry update_char_bold_746ad;
  DialogTrackingVtableNoArgsEntry invoke_vtable_no_args;
  DialogTrackingVtableTwoArgsEntry invoke_vtable_two_args;
  DialogTrackingVtableThreeArgsEntry invoke_vtable_three_args;
};

DialogTrackingProcedureDependencies&
dialog_tracking_procedure_dependencies() noexcept;
void reset_dialog_tracking_procedure_dependencies() noexcept;

// Native function 0x0046D0F8. Lazily allocate and initialize tracker
// 0x004B68E8 on WM_INITDIALOG, register the dialog window with the holder in
// LPARAM, store the window at holder +4, then look up the receiver and forward
// the message through 0x0046D22E.
std::uint32_t __stdcall dialog_tracking_window_46d0f8(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

// Native function 0x0046D22E. Dispatch the exact MFC message subset through
// receiver vtable slots 0x00, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C and 0x20,
// including the two reparent paths and the 0x0047257E repaint path.
std::uint32_t __fastcall dialog_tracking_message_46d22e(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept;

}  // namespace caocao::native
