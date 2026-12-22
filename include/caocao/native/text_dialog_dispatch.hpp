#pragma once

#include <caocao/native/window_state.hpp>

#include <cstdint>

namespace caocao::native {

using TextDialogEditorPredicateEntry = std::uint32_t(__cdecl*)() noexcept;
using TextDialogObjectPredicateEntry =
    std::uint32_t(__fastcall*)(const void* object, void* unused_edx) noexcept;
using TextDialogShowFixedEntry = void(__cdecl*)(
    void* window, std::uint32_t field_10, std::uint32_t field_14,
    std::uint32_t field_0c) noexcept;
using TextDialogConfirmFixedEntry = std::uint32_t(__cdecl*)(
    void* window, std::uint32_t field_10, std::uint32_t field_14,
    std::uint32_t field_0c) noexcept;
using TextDialogConstructorEntry = void*(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using TextDialogCreateChildEntry = std::intptr_t(__fastcall*)(
    void* object, void* unused_edx, void* parent, void* field_24) noexcept;
using TextDialogRenderFragmentEntry = void(__fastcall*)(
    void* unused_receiver, void* unused_edx,
    const std::uint8_t* text) noexcept;
using TextDialogPumpEntry = std::uint32_t(__fastcall*)(void* object) noexcept;
using TextDialogDestroyChildEntry = void(__fastcall*)(void* object) noexcept;
using TextDialogDestroyBaseEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using TextDialogInitializeQuantityEntry = std::int32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t resource, void* parent,
    const std::uint8_t* text, std::uint32_t flag) noexcept;
using TextDialogDestroyMembersEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;

struct TextDialogDispatchDependencies {
  TextDialogEditorPredicateEntry editor_mode_40b922;
  TextDialogObjectPredicateEntry fixed_state_is_zero_41a0a4;
  GetWindowRectangleEntry get_window_rect;
  TextDialogShowFixedEntry show_fixed_474b78;
  TextDialogConfirmFixedEntry confirm_fixed_474b0f;
  TextDialogConstructorEntry construct_text_472ed0;
  TextDialogConstructorEntry construct_composite_472e90;
  TextDialogCreateChildEntry create_child_46d3d2;
  TextDialogRenderFragmentEntry render_fragment_46d43a;
  TextDialogPumpEntry pump_46d4d7;
  TextDialogDestroyChildEntry destroy_child_46d3f9;
  TextDialogDestroyBaseEntry destroy_base_40df90;
  TextDialogInitializeQuantityEntry initialize_quantity_46dc1c;
  TextDialogDestroyMembersEntry destroy_members_472f10;
};

TextDialogDispatchDependencies& text_dialog_dispatch_dependencies() noexcept;
void reset_text_dialog_dispatch_dependencies() noexcept;

// Native function 0x0046D9A4. Choose the ordinary fixed text dialog unless
// both editor-mode and fixed-state predicates are zero. Ordinary mode zero
// opens resource 0x0153 and returns zero; modes one and two open resource
// 0x0154 with alternate text and return its normalized boolean result.
// Quantity mode zero constructs the text composite, reads the parent window
// rectangle, creates and renders the list child, pumps and destroys it, then
// destroys the base object. Quantity modes one and two construct the general
// composite, initialize modal resource 0x015A with flag one or zero, destroy
// its members, and preserve the modal result.
std::uint32_t __cdecl dispatch_text_dialog_46d9a4(
    void* window, std::uint32_t field_2, const std::uint16_t* text,
    std::int32_t mode) noexcept;

}  // namespace caocao::native
