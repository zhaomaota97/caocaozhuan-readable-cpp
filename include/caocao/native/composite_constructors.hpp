#pragma once

#include <cstdint>

namespace caocao::native {

// Native function 0x00472960. Construct the text-window base, construct the
// window-image object at +0x2028, install vtable 0x00486FE8 and return the
// receiver.
void* __fastcall construct_text_window_472960(
    void* object, void* unused_edx) noexcept;

// Native function 0x00472A50. Construct the text composite, construct the
// nested layout at +0x24, install vtable 0x00487010 and return the receiver.
void* __fastcall construct_text_layout_composite_472a50(
    void* object, void* unused_edx) noexcept;

// Native function 0x00472AB0. Construct the nested layout, initialize its
// 0x26-entry render block, install vtable 0x00487038, clear +0x50 and copy
// the two paired fields, then return the receiver.
void* __fastcall construct_layout_render_composite_472ab0(
    void* object, void* unused_edx) noexcept;

// Native function 0x00472CB0. Construct the text layout and its nested objects,
// install vtable 0x004870E8, clear +0x50/+0x54 and return the receiver.
void* __fastcall construct_nested_text_layout_472cb0(
    void* object, void* unused_edx) noexcept;

// Native function 0x00472F50. Construct three render blocks at +0x30 with
// stride 0x20, construct three window-image objects at +0x90 with stride 0x14,
// install vtable 0x00487278 and initialize the scalar tail.
void* __fastcall construct_render_table_472f50(
    void* object, void* unused_edx) noexcept;

// Native function 0x00472B80. Destroy the windows object at +0x24, then run
// the subobject cleanup through 0x0040E460 on the receiver itself.
void __fastcall destroy_layout_windows_472b80(
    void* object, void* unused_edx) noexcept;

// Native function 0x0043E3A0. Destroy the windows object at +0x24, then run
// the subobject cleanup through 0x0040E460 on the receiver itself.
void __fastcall destroy_composite_subobjects_43e3a0(
    void* object, void* unused_edx) noexcept;

// Native function 0x00472DE0. Destroy the text object at +0xE8C, the windows
// objects at +0xDB4 and +0x5C in that order, then the layout base object.
void __fastcall destroy_nested_text_layout_472de0(
    void* object, void* unused_edx) noexcept;

// Native function 0x004726A0. Destroy the three +0x90 window-image objects in
// reverse order with stride 0x14 through 0x0040E1F0.
void __fastcall destroy_window_image_range_4726a0(
    void* object, void* unused_edx) noexcept;

// Native function 0x00472600. Destroy the +0x6A0 window-image range, then the
// windows object at +8.
void __fastcall destroy_window_image_roots_472600(
    void* object, void* unused_edx) noexcept;

// Native function 0x004726D0. Destroy the +0x27C subobject, the +0x1B0 image
// range, the +0xE0 windows object and the +0xC windows object in order.
void __fastcall destroy_nested_windows_4726d0(
    void* object, void* unused_edx) noexcept;

// Native function 0x00472750. Destroy the +0x778 subobject, then the +0x6A0
// and +0xC windows objects in order.
void __fastcall destroy_nested_subobjects_472750(
    void* object, void* unused_edx) noexcept;

// Native function 0x00473110. Run the draw-state cleanup, optionally free the
// receiver when bit zero of flags is set, and return the original receiver.
void* __fastcall destroy_draw_state_473110(
    void* object, void* unused_edx, std::uint32_t flags) noexcept;

// Native function 0x004728C0. Construct the text-base object at +0xC, the
// text-layout object at +0x6A0 and the text object at +0x778, then clear the
// receiver dword and byte +8.
void* __fastcall construct_nested_window_4728c0(
    void* object, void* unused_edx) noexcept;

// Native function 0x004729C0. Destroy the window-image object at +0x2028,
// then the text-window base object at offset zero.
void __fastcall destroy_window_base_4729c0(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
