#pragma once

#include <caocao/native/styled_text_renderer.hpp>

#include <cstdint>

namespace caocao::native {

using WindowHoverControlIdEntry = std::int32_t (__stdcall*)(void* window) noexcept;
using WindowHoverRecordTripleEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t index) noexcept;
using WindowHoverInitializeBlockEntry = void* (__fastcall*)(
    void* block, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third,
    std::uint32_t count) noexcept;
using WindowHoverInitializeFieldsEntry = std::uint32_t (__fastcall*)(
    void* block, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;
using WindowHoverClientRectangleEntry = std::int32_t (__stdcall*)(
    void* window, StyledTextRectangle* rectangle) noexcept;
using WindowHoverSystemColorEntry = std::uint32_t (__stdcall*)(
    std::int32_t index) noexcept;
using WindowHoverDrawControlEntry = void (__cdecl*)(
    void* device_context, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode,
    std::int32_t* rectangle) noexcept;
using WindowHoverDrawBorderEntry = void (__cdecl*)(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept;
using WindowHoverRenderStyledTextEntry = void (__fastcall*)(
    void* block, void* unused_edx, void* device_context,
    StyledTextRectangle* rectangle, const char* text,
    std::uint32_t mode) noexcept;

struct WindowHoverState {
  std::uint32_t* selected_record_index;
  std::uint32_t* record_index_table;
  std::uint8_t* records;
};

struct WindowHoverDependencies {
  WindowHoverControlIdEntry get_control_id;
  WindowHoverRecordTripleEntry read_record_triple;
  WindowHoverInitializeBlockEntry initialize_block;
  WindowHoverInitializeFieldsEntry initialize_fields;
  WindowHoverClientRectangleEntry get_client_rectangle;
  WindowHoverSystemColorEntry get_system_color;
  WindowHoverDrawControlEntry draw_styled_control;
  WindowHoverDrawBorderEntry draw_default_border;
  WindowHoverRenderStyledTextEntry render_styled_text;
};

WindowHoverDependencies& window_hover_renderer_dependencies() noexcept;
WindowHoverState& window_hover_renderer_state() noexcept;
void reset_window_hover_renderer_dependencies() noexcept;
void reset_window_hover_renderer_state() noexcept;

// Native function 0x00477697. Read the two record colours, resolve the target
// control id, initialize a 0x26-entry render block, measure the control client
// rectangle, install the matching colour at +0/+4/+8 and render mode five.
void __cdecl render_hover_record_477697(
    void* device_context, void* window, void* record) noexcept;

// Native function 0x004775C6. Resolve control ids 0x56F/0x572/0x575, draw the
// selected item with system colours when its byte index matches, otherwise draw
// the default border and render the selected record through 0x00477697.
void __cdecl render_window_hover_4775c6(
    void* unused_context, void* device_context, void* window,
    std::uint32_t hovered_index) noexcept;

}  // namespace caocao::native
