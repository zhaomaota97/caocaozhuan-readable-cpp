#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>

namespace caocao::native {

using DialogOwnerSelectionFindEntry = void* (__cdecl*)(
    std::int32_t window) noexcept;
using DialogOwnerSelectionProbeEntry = std::uint32_t (__cdecl*)(
    void* window) noexcept;
using DialogOwnerSelectionAttachEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, void* window) noexcept;
using DialogOwnerSelectionNodeWindowEntry = std::uint32_t (__fastcall*)(
    const void* node, void* unused_edx) noexcept;
using DialogOwnerEnumerationCallback = int (__stdcall*)(
    void* window, void* parameter) noexcept;
using DialogOwnerSelectionEnumerateEntry = int (__stdcall*)(
    std::uint32_t thread, DialogOwnerEnumerationCallback callback,
    void* parameter) noexcept;
using DialogOwnerSelectionGetParentEntry = void* (__stdcall*)(
    void* window) noexcept;
using DialogOwnerSelectionGetWindowLongEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t index) noexcept;
using DialogOwnerSelectionAllocateEntry = std::uint32_t (__cdecl*)(
    std::uint32_t size) noexcept;
using DialogOwnerSelectionConstructEntry = void* (__cdecl*)(void* object) noexcept;

struct DialogOwnerSelectionDependencies {
  DialogOwnerSelectionFindEntry find_owner;
  DialogOwnerSelectionProbeEntry probe_tracked;
  DialogOwnerSelectionAttachEntry attach_window_select_dialog_owner;
  DialogOwnerSelectionNodeWindowEntry node_window;
  DialogOwnerSelectionGetParentEntry get_parent;
  DialogOwnerSelectionGetWindowLongEntry get_window_long;
  IsWindowVisibleEntry is_window_visible;
  GetWindowThreadProcessIdEntry get_thread_process_id;
  DialogOwnerSelectionEnumerateEntry enumerate_thread_windows;
  DialogOwnerSelectionAllocateEntry allocate_dialog_owner_selection_dependencies;
  DialogOwnerSelectionConstructEntry construct_node;
};

DialogOwnerSelectionDependencies& dialog_owner_selection_dependencies() noexcept;
void reset_dialog_owner_selection_dependencies() noexcept;

// Native function 0x0046E5FF. Enumerate visible toplevel-style windows for the
// dialog owner: require WS_POPUP (sign bit of GetWindowLongA(-16)), visibility,
// no existing owner and a zero tracked-window probe; skip the cursor node's
// current window; attach the window; allocate and initialize a 24-byte child
// node; copy the cursor window to child +0x10, link the child at cursor +0x0C
// and make it the new cursor. Always return one.
int __stdcall enumerate_dialog_owner_window(
    void* window, void* cursor_parameter) noexcept;

// Native function 0x0046E523. For a nonzero selection value store it at +0x10.
// If the supplied window already belongs to an owner chain, walk owner windows
// to the final terminal window and attach it. Otherwise attach directly when
// the tracked-window probe reports one; else enumerate the window thread and
// attach the final cursor node to the topmost parent of the supplied window.
void __fastcall select_dialog_owner(
    void* receiver, void* unused_edx, void* selection,
    void* window) noexcept;

}  // namespace caocao::native
