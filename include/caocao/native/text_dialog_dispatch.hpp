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
  TextDialogEditorPredicateEntry editor_mode;
  TextDialogObjectPredicateEntry fixed_state_is_zero;
  GetWindowRectangleEntry get_window_rect;
  TextDialogShowFixedEntry show_fixed;
  TextDialogConfirmFixedEntry confirm_fixed;
  TextDialogConstructorEntry construct_text;
  TextDialogConstructorEntry construct_composite;
  TextDialogCreateChildEntry create_child;
  TextDialogRenderFragmentEntry render_fragment;
  TextDialogPumpEntry pump_quantity_dialog_initialization_dependencies;
  TextDialogDestroyChildEntry destroy_child_text_dialog_dispatch_dependencies;
  TextDialogDestroyBaseEntry destroy_base_text_dialog_dispatch_dependencies;
  TextDialogInitializeQuantityEntry initialize_quantity;
  TextDialogDestroyMembersEntry destroy_members;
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
std::uint32_t __cdecl dispatch_text_dialog(
    void* window, std::uint32_t field_2, const std::uint16_t* text,
    std::int32_t mode) noexcept;

}  // namespace caocao::native
