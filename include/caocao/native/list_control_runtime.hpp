#pragma once

#include <cstdint>

namespace caocao::native {

using ListControlDrawStateEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t device_context,
    std::uint32_t window) noexcept;
using ListControlPaintItemEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, void* device_context, void* window) noexcept;
using ListControlIndexedByteEntry = std::uint8_t(*)(
    const void* object, std::uint32_t index) noexcept;
using ListControlLookupEntry = std::uint32_t(*)(
    const void* head, std::uint32_t key, std::uint32_t* output) noexcept;
using ListControlShowWindowEntry = int(__stdcall*)(void* window, int command) noexcept;
using ListControlSetParentEntry = void*(__stdcall*)(void* window, void* parent) noexcept;
using ListControlDestroyWindowChainEntry = void(__fastcall*)(void* receiver) noexcept;
using ListControlGetParentEntry = void*(__stdcall*)(void* window) noexcept;
using ListControlSetActiveWindowEntry = void*(__stdcall*)(void* window) noexcept;
using ListControlDestroyWindowEntry = int(__stdcall*)(void* window) noexcept;
using ListControlDestroyImageListEntry = int(__stdcall*)(void* image_list) noexcept;
using ListControlResetActionPanelEntry = void(__fastcall*)(void* object) noexcept;

struct ListControlRuntimeDependencies {
  ListControlDrawStateEntry draw_state;
  ListControlPaintItemEntry paint_item;
  ListControlIndexedByteEntry indexed_byte;
  ListControlLookupEntry lookup_value;
  ListControlShowWindowEntry show_window;
  ListControlSetParentEntry set_parent;
  ListControlDestroyWindowChainEntry destroy_window_chain;
  ListControlGetParentEntry get_parent;
  ListControlSetActiveWindowEntry set_active_window;
  ListControlDestroyWindowEntry destroy_window;
  ListControlDestroyImageListEntry destroy_image_list;
  ListControlResetActionPanelEntry reset_action_panel;
};

ListControlRuntimeDependencies& list_control_runtime_dependencies() noexcept;
void reset_list_control_runtime_dependencies() noexcept;

void set_list_control_window(void* window) noexcept;
void* list_control_window_default_list_window() noexcept;
void set_list_control_main_window(void* window) noexcept;
void* list_control_main_window() noexcept;
void* list_control_tracker() noexcept;
void set_list_control_tracker(void* tracker) noexcept;
void set_list_control_image_list(void* image_list) noexcept;
std::int32_t& list_control_image_list_count() noexcept;

// Native function 0x0046EACC. Paint the receiver and its +0x24 subobject with
// the same device context and window, preserving the second call's EAX result.
std::uint32_t __fastcall paint_list_control(
    void* receiver, void* unused_edx, void* device_context, void* window) noexcept;

// Native function 0x0046CD5E. Select the fixed 0x3C-byte action row by the low
// byte of the first argument and return one indexed byte from its +0x1E table.
std::uint32_t __fastcall list_control_table_byte(
    void* unused_receiver, void* unused_edx, std::uint32_t row,
    std::uint32_t column) noexcept;

// Native function 0x0046D1D5. Look up a key through the configured global
// tracker and return zero when it is absent or the lookup fails.
std::uint32_t list_control_lookup(std::uint32_t key) noexcept;

// Native function 0x0046D96F. Hide the fixed list window, reparent it to the
// main game window, then run the verified window-chain teardown on the receiver.
void __fastcall hide_reparent_list_control(void* receiver) noexcept;

// Native function 0x0046D3F9. Clear receiver +0x28, reactivate the parent of
// receiver +4, then destroy that window.
void __fastcall destroy_list_control_window(void* receiver) noexcept;

// Native function 0x0046CBC9. Release one image-list reference, destroy the
// fixed image list when the count reaches zero, then reset the action panel.
void __fastcall release_list_control_image_list(void* receiver) noexcept;

}  // namespace caocao::native
