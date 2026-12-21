#pragma once

#include <cstdint>

namespace caocao::native {

struct RichEditModalPoint {
  std::int32_t x;
  std::int32_t y;
};

struct RichEditModalRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

struct RichEditModalSize {
  std::int32_t cx;
  std::int32_t cy;
};

using ModalLayoutGetDcEntry = void* (__stdcall*)(void* window) noexcept;
using ModalLayoutGetDeviceCapsEntry = std::int32_t (__stdcall*)(
    void* device_context, std::int32_t index) noexcept;
using ModalLayoutMulDivEntry = std::int32_t (__stdcall*)(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept;
using ModalLayoutCreateFontEntry = void* (__stdcall*)(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept;
using ModalLayoutSelectObjectEntry = void* (__stdcall*)(
    void* device_context, void* object) noexcept;
using ModalLayoutGetTextExtentEntry = std::int32_t (__stdcall*)(
    void* device_context, const char* text, std::int32_t count,
    RichEditModalSize* size) noexcept;
using ModalLayoutDeleteObjectEntry = std::int32_t (__stdcall*)(
    void* object) noexcept;
using ModalLayoutReleaseDcEntry = std::int32_t (__stdcall*)(
    void* window, void* device_context) noexcept;
using ModalLayoutGetDlgItemEntry = void* (__stdcall*)(
    void* window, std::int32_t identifier) noexcept;
using ModalLayoutGetRectangleEntry = std::int32_t (__stdcall*)(
    void* window, RichEditModalRectangle* rectangle) noexcept;
using ModalLayoutScreenToClientEntry = std::int32_t (__stdcall*)(
    void* window, RichEditModalPoint* point) noexcept;
using ModalLayoutSetWindowPositionEntry = std::int32_t (__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept;
using ModalLayoutGetWindowLongEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t index) noexcept;
using ModalLayoutSetWindowLongEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t index, std::int32_t value) noexcept;
using ModalLayoutSetWindowTextEntry = std::int32_t (__stdcall*)(
    void* window, const char* text) noexcept;
using ModalLayoutGetWindowEntry = void* (__stdcall*)(
    void* window, std::uint32_t command) noexcept;
using ModalLayoutGetClassNameEntry = std::int32_t (__stdcall*)(
    void* window, char* class_name, std::int32_t capacity) noexcept;
using ModalLayoutCompareClassNameEntry = std::int32_t (__cdecl*)(
    const char* left, const char* right) noexcept;
using ModalLayoutSetFocusEntry = void* (__stdcall*)(void* window) noexcept;
using ModalLayoutGetParentEntry = void* (__stdcall*)(void* window) noexcept;
using ModalLayoutCenterWindowEntry = void (__cdecl*)(
    void* window, void* anchor) noexcept;

struct RichEditModalLayoutDependencies {
  ModalLayoutGetDcEntry get_dc;
  ModalLayoutGetDeviceCapsEntry get_device_caps;
  ModalLayoutMulDivEntry mul_div;
  ModalLayoutCreateFontEntry create_font;
  ModalLayoutSelectObjectEntry select_object;
  ModalLayoutGetTextExtentEntry get_text_extent;
  ModalLayoutDeleteObjectEntry delete_object;
  ModalLayoutReleaseDcEntry release_dc;
  ModalLayoutGetDlgItemEntry get_dlg_item;
  ModalLayoutGetRectangleEntry get_window_rectangle;
  ModalLayoutScreenToClientEntry screen_to_client;
  ModalLayoutSetWindowPositionEntry set_window_position;
  ModalLayoutGetWindowLongEntry get_window_long;
  ModalLayoutSetWindowLongEntry set_window_long;
  ModalLayoutSetWindowTextEntry set_window_text;
  ModalLayoutGetRectangleEntry get_client_rectangle;
  ModalLayoutGetWindowEntry get_window;
  ModalLayoutGetClassNameEntry get_class_name;
  ModalLayoutCompareClassNameEntry compare_class_name;
  ModalLayoutSetFocusEntry set_focus;
  ModalLayoutGetParentEntry get_parent;
  ModalLayoutCenterWindowEntry center_window;
};

RichEditModalLayoutDependencies& rich_edit_modal_layout_dependencies() noexcept;
void reset_rich_edit_modal_layout_dependencies() noexcept;

// Native function 0x0046F335. Measure every newline-delimited line with the
// original 9-point Song font, resize the 0x534 text control and dialog around
// the measured extent, refresh text and style, discover up to three BUTTON
// siblings, sort them by screen-left, distribute them across the remaining
// client width, focus any default button, and center the dialog over its parent.
void __fastcall layout_rich_edit_modal_46f335(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
