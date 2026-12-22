#pragma once

#include <caocao/native/window_client_rectangle.hpp>

#include <cstdint>

namespace caocao::native {

using ActionDialogDetailGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t control) noexcept;
using ActionDialogDetailEnabledEntry = std::int32_t(__stdcall*)(
    void* window) noexcept;
using ActionDialogDetailRectangleEntry = std::int32_t(__stdcall*)(
    void* window, NativeClientRectangle* rectangle) noexcept;
using ActionDialogDetailRenderEntry = void(__fastcall*)(
    void* render_block, void* unused_edx, void* device_context,
    NativeClientRectangle* rectangle, const char* text,
    std::uint32_t mode) noexcept;

struct ActionDialogDetailDependencies {
  ActionDialogDetailGetItemEntry get_dialog_item;
  ActionDialogDetailEnabledEntry is_window_enabled;
  ActionDialogDetailRectangleEntry get_client_rectangle;
  ActionDialogDetailRenderEntry render_styled_text_46146f;
};

ActionDialogDetailDependencies&
action_dialog_detail_dependencies() noexcept;
void reset_action_dialog_detail_dependencies() noexcept;

// Native function 0x0046A6AE. Paint the matching enabled detail control 0x58E
// or 0x58F through its corresponding stride-0x20 styled-text block.
void __fastcall draw_action_dialog_detail_46a6ae(
    void* receiver, void* unused_edx, void* device_context,
    void* window) noexcept;

}  // namespace caocao::native
