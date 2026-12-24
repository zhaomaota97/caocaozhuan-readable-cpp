#pragma once

#include <cstdint>

namespace caocao::native {

using ItemUseTextEntry = void(__cdecl*)(
    const void* ignored, const char* format, std::uint32_t argument);
using ItemUseConstructEntry = void*(__fastcall*)(void* record);
using ItemUseDestroyEntry = std::uint32_t(__fastcall*)(void* record);
using ItemUseCloseEntry = std::uint32_t(__fastcall*)(
    void* resource, void*);
using ItemUseDecodeEntry = std::uint32_t(__fastcall*)(
    void* resource, void*, std::uint32_t index,
    std::uint8_t* output);
using ItemUseMoveTextEntry = void(__fastcall*)(
    void* text_layout, void*, std::uint32_t x, std::uint32_t y);
using ItemUseSurfaceEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color);
using ItemUseDataEntry = std::uint32_t(__fastcall*)(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count);
using ItemUseTextStateEntry = void(__fastcall*)(
    void* text_layout, void*, std::uint32_t value);
using ItemUseByteQueryEntry = std::uint8_t(__fastcall*)(
    const void* record, void*, std::uint32_t index);
using ItemUseVoidEntry = void(__cdecl*)();
using ItemUseStringCopyEntry = void*(__cdecl*)(
    void* destination, const void* source);
using ItemUseClassQueryEntry = std::uint32_t(__cdecl*)(
    std::uint32_t class_index);
using ItemUseSoundEntry = void(__fastcall*)(
    void* sound_state, std::int32_t sound,
    std::int32_t restart);
using ItemUseScaledValueEntry = std::uint8_t(__fastcall*)(
    const void* record, void*, std::int32_t count);
using ItemUsePredicateEntry = bool(__cdecl*)();
using ItemUseResourceOpenEntry = bool(__fastcall*)(
    void* resource, void*, const char* path);
using ItemUsePointerQueryEntry = void*(__fastcall*)(
    void* object, void*);
using ItemUseDialogEntry = void(__fastcall*)(
    void* dialog, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t style);
using ItemUseBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap);
using ItemUseActionEventEntry = void(__cdecl*)(
    std::uint32_t action, std::uint32_t event_code,
    std::uint32_t start_delay, std::uint32_t end_delay);
using ItemUseU32Entry = std::uint32_t(__cdecl*)();
using ItemUseTextLengthEntry = std::uint32_t(__cdecl*)(const char*);
using ItemUseDeadlineEntry = void(__fastcall*)(
    void* timing, void*, std::uint32_t amount);
using ItemUseDelayEntry = void(__cdecl*)(std::int32_t amount);

struct ItemUsePresentationDependencies {
  ItemUseTextEntry draw_text;
  ItemUseDestroyEntry destroy_action_record;
  ItemUseDecodeEntry decode_resource;
  ItemUseMoveTextEntry move_text;
  ItemUseSurfaceEntry configure_primary_surface;
  ItemUseDataEntry resource_data;
  ItemUseConstructEntry construct_action_record;
  ItemUseTextStateEntry set_text_color;
  ItemUseTextLengthEntry text_length;
  ItemUseByteQueryEntry read_record_availability;
  ItemUseVoidEntry wait_for_timing;
  ItemUseStringCopyEntry copy_string;
  ItemUseClassQueryEntry condition_class;
  ItemUseSoundEntry play_sound;
  ItemUseScaledValueEntry scaled_value;
  ItemUseVoidEntry release_render_frame;
  void(__fastcall* draw_dialog_top_layer)(void*, void*);
  ItemUsePredicateEntry configuration_is_three;
  ItemUseResourceOpenEntry open_resource;
  ItemUseVoidEntry retain_render_frame;
  ItemUsePointerQueryEntry copy_nondigit_name;
  ItemUseByteQueryEntry read_class_selector;
  ItemUseDialogEntry draw_dialog;
  ItemUseBitmapEntry draw_bitmap;
  ItemUseActionEventEntry play_action_event;
  ItemUseU32Entry read_map_height;
  ItemUseU32Entry read_map_width;
  ItemUsePointerQueryEntry identity;
  std::uint32_t(__cdecl* execute_title_action)(
      std::uint32_t mode, const std::uint32_t* arguments);
  ItemUseCloseEntry close_resource;
  ItemUseDelayEntry run_cursor_hold_iterations;
  ItemUseDeadlineEntry set_deadline;
  ItemUseTextStateEntry set_surface_state;
  ItemUseTextStateEntry set_shadow_enabled;
  const char* item_resource_path;
};

ItemUsePresentationDependencies& item_use_presentation_dependencies() noexcept;
void reset_item_use_presentation_dependencies() noexcept;

// Display one item-use record. The first two native register arguments are
// intentionally unused; the item index and variant are the two stack words.
void __fastcall render_item_use_presentation(
    void* unused_ecx, void* unused_edx, std::uint32_t item_index,
    std::uint8_t variant) noexcept;

}  // namespace caocao::native
