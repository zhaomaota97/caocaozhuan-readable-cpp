#pragma once

#include <caocao/native/styled_text_renderer.hpp>

#include <cstdint>

namespace caocao::native {

using SessionControlClientRectEntry = std::int32_t (__stdcall*)(
    void* window, StyledTextRectangle* rectangle) noexcept;
using SessionControlIdEntry = std::int32_t (__stdcall*)(
    void* window) noexcept;
using SessionControlStyledTextEntry = void (__fastcall*)(
    void* render_block, void* unused_edx, void* device_context,
    StyledTextRectangle* rectangle, const char* text,
    std::uint32_t mode) noexcept;

struct SessionDialogPaintDependencies {
  SessionControlClientRectEntry get_client_rect;
  SessionControlIdEntry get_control_id;
  SessionControlStyledTextEntry render_styled_text;
};

SessionDialogPaintDependencies&
session_dialog_paint_dependencies() noexcept;
void reset_session_dialog_paint_dependencies() noexcept;

// Query the control client rectangle and ID, then render the matching session
// status block: controls 0x560, 0x564, 0x565, 0x566 through 0x569 and 0x56A
// select block offsets 0x114 through 0x1F4 and modes 1, 3, 5 or 6.
void __fastcall paint_session_dialog_control(
    void* session, void* unused_edx, void* device_context,
    void* control) noexcept;

}  // namespace caocao::native
