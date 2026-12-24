#pragma once

#include <caocao/native/action_text_render.hpp>

#include <cstdint>

namespace caocao::native {

using ActionClassRowResolveEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::int32_t action_index) noexcept;
using ActionClassRowPrepareEntry = void(__fastcall*)(
    void* object, void* unused_edx, void* row) noexcept;
using ActionClassRowKindEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t action_index) noexcept;
using ActionClassRowClassRecordEntry = const void*(__fastcall*)(
    std::uint32_t identity, void* unused_edx) noexcept;
using ActionClassRowSendMessageEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ActionClassRowFormatEntry = int(__cdecl*)(
    char* output, const char* format, ...) noexcept;
using ActionClassRowTextEntry = const char*(__cdecl*)(
    std::uint32_t index) noexcept;
using ActionClassRowCountEntry = std::uint8_t(__cdecl*)(
    std::uint32_t selection) noexcept;
using ActionClassRowEffectTextEntry = void(__cdecl*)(
    char* output, std::int32_t identity, std::uint8_t state) noexcept;
using ActionClassRowGlobalEntry = const void*(__cdecl*)() noexcept;
using ActionClassRowBindingEntry = std::uint8_t(__fastcall*)(
    const void* global_record, void* unused_edx, std::uint32_t identity) noexcept;
using ActionClassRowMatchingEntry = std::uint8_t(__fastcall*)(
    const void* global_record, void* unused_edx, std::uint32_t identity) noexcept;
using ActionClassRowActionNameEntry = const char*(__fastcall*)(
    void* action_record, void* unused_edx) noexcept;
using ActionClassRowImageListDrawEntry = std::int32_t(__stdcall*)(
    void* image_list, std::int32_t index, void* device_context,
    std::int32_t x, std::int32_t y, std::uint32_t flags) noexcept;
using ActionClassRowSetTextColorEntry = std::uint32_t(__stdcall*)(
    void* device_context, std::uint32_t color) noexcept;
using ActionClassRowDrawTextEntry = void(__fastcall*)(
    void* object, void* unused_edx, void* row, char* text,
    NativeTextRectangle* rectangle, std::uint32_t flags) noexcept;

struct ActionClassRowRenderDependencies {
  ActionClassRowResolveEntry resolve_record;
  ActionClassRowPrepareEntry prepare_row;
  ActionClassRowKindEntry action_kind;
  ActionClassRowClassRecordEntry class_record;
  ActionClassRowSendMessageEntry send_message;
  ActionClassRowFormatEntry format;
  ActionClassRowTextEntry category_text;
  ActionClassRowTextEntry state_text;
  ActionClassRowEffectTextEntry format_effect;
  ActionClassRowGlobalEntry global_record;
  ActionClassRowBindingEntry binding;
  ActionClassRowMatchingEntry matching;
  ActionClassRowActionNameEntry action_name;
  ActionClassRowCountEntry count_actions;
  ActionClassRowImageListDrawEntry image_list_draw;
  ActionClassRowSetTextColorEntry set_text_color;
  ActionClassRowDrawTextEntry draw_text;
};

ActionClassRowRenderDependencies& action_class_row_render_dependencies() noexcept;
void reset_action_class_row_render_dependencies() noexcept;

// Render one class-definition row. The native function supports all thirteen
// column kinds, preserves the class-image rectangle advance, selected-row
// colouring, class-state and availability predicates, and the formatting and
// DC text-colour save/restore order of 0x0046776A.
void __fastcall render_action_class_row(
    void* object, void* unused_edx, void* row) noexcept;

}  // namespace caocao::native
