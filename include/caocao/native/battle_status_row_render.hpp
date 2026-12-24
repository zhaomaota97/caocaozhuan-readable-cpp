#pragma once

#include <caocao/native/character_glyph.hpp>

#include <cstdint>

namespace caocao::native {

using BattleStatusResolveRecordEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::int32_t action_index) noexcept;
using BattleStatusPrepareEntry = void(__fastcall*)(
    void* object, void* unused_edx, void* status_row) noexcept;
using BattleStatusUnitNameEntry = void*(__fastcall*)(
    void* unit_record, void* unused_edx) noexcept;
using BattleStatusByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using BattleStatusClassTextEntry = const char*(__cdecl*)(
    std::uint32_t class_index) noexcept;
using BattleStatusVirtual54Entry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using BattleStatusVirtual20Entry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t argument) noexcept;
using BattleStatusSetTextColorEntry = std::uint32_t(__stdcall*)(
    void* device_context, std::uint32_t color) noexcept;
using BattleStatusImageListDrawEntry = std::int32_t(__stdcall*)(
    void* image_list, std::int32_t index, void* device_context,
    std::int32_t x, std::int32_t y, std::uint32_t flags) noexcept;
using BattleStatusDrawTextEntry = void(__fastcall*)(
    void* object, void* unused_edx, void* status_row, char* text,
    NativeTextRectangle* rectangle, std::uint32_t flags) noexcept;
using BattleStatusFormatNameEntry = void(__cdecl*)(
    char* output, const char* name) noexcept;
using BattleStatusFormatClassEntry = void(__cdecl*)(
    char* output, const char* format) noexcept;
using BattleStatusFormatUnsignedEntry = void(__cdecl*)(
    char* output, std::uint32_t value) noexcept;

struct BattleStatusRowRenderDependencies {
  BattleStatusResolveRecordEntry resolve_record_index;
  BattleStatusPrepareEntry prepare_row;
  BattleStatusUnitNameEntry unit_name;
  BattleStatusByteEntry icon_index;
  BattleStatusByteEntry class_index;
  BattleStatusClassTextEntry class_text;
  BattleStatusVirtual54Entry virtual_54;
  BattleStatusVirtual20Entry virtual_20;
  BattleStatusByteEntry status_value;
  BattleStatusSetTextColorEntry set_text_color;
  BattleStatusImageListDrawEntry image_list_draw;
  BattleStatusDrawTextEntry draw_text;
  BattleStatusFormatNameEntry format_name;
  BattleStatusFormatClassEntry format_class;
  BattleStatusFormatUnsignedEntry format_unsigned;
};

BattleStatusRowRenderDependencies& battle_status_row_render_dependencies() noexcept;
void reset_battle_status_row_render_dependencies() noexcept;

// Draw every item in one native battle-status control row. Resolve the
// 0x46-byte unit record from the row's action index, prepare the row, then walk
// the byte-sized item count. Message 0x1019 supplies the selected/checked style
// pair and message 0x101D supplies each item width. Preserve the three item
// forms: an ImageList icon followed by the unit name, class text, or the unit
// status byte. The status form changes the text colour to 0x80 only when the
// object's vtable+0x54 predicate succeeds and vtable+0x20 for the action index
// then returns zero. Draw with the item's style and advance the shared
// rectangle to each native right edge plus five.
void __fastcall render_battle_status_row(
    void* object, void* unused_edx, void* status_row) noexcept;

}  // namespace caocao::native
