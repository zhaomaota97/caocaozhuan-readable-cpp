#pragma once

#include <cstdint>

namespace caocao::native {

struct SessionRect {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

using SessionObjectEntry = void(__fastcall*)(void* object, void* unused_edx);
using SessionObjectValueEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value);
using SessionStateEntry = void(__fastcall*)(void* state, void* unused_edx);
using SessionCdeclValueEntry = void(__cdecl*)(std::uint32_t value);
using SessionVoidEntry = void(__cdecl*)();
using SessionPaletteEntry = void(__cdecl*)(
    std::uint32_t resource, std::uint32_t restart);
using SessionByteQuery = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx);
using SessionWordQuery = std::uint16_t(__fastcall*)(
    const void* object, void* unused_edx);
using SessionU32Query = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx);
using SessionPresetByteQuery = std::uint8_t(__cdecl*)();
using SessionObjectPointerQuery = void*(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t size,
    std::uint32_t first, std::uint32_t second);
using SessionDecodeEntry = std::uint32_t(__fastcall*)(
    void* decoder, void* unused_edx, std::uint32_t size, void* data);
using SessionBitmapEntry = void(__cdecl*)(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, void* pixels);
using SessionMenuBarEntry = void(__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t style, std::int32_t variant,
    std::int32_t resource, const void* text, std::int32_t flag);
using SessionSplashTextEntry = void(__cdecl*)(
    SessionRect* rectangle, std::uint32_t width, std::uint32_t height,
    const void* text, std::int32_t first, std::int32_t second,
    std::int32_t third);
using SessionFillEntry = void(__cdecl*)(
    void* data, std::uint32_t size, std::uint8_t value);
using SessionConfiguredNameEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::uint16_t* output,
    std::uint32_t selector);
using SessionObjectTextEntry = void(__fastcall*)(
    void* object, void* unused_edx, const void* text);
using SessionMapOriginEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint8_t x, std::uint8_t y);
using SessionMapCameraEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint32_t left,
    std::uint32_t top, std::uint32_t right, std::uint32_t bottom);
using SessionWindowQuery = void*(__stdcall*)();
using SessionWindowVisibleQuery = std::uint32_t(__stdcall*)(void* window);
using SessionClientRectEntry = std::int32_t(__stdcall*)(
    void* window, SessionRect* rectangle);
using SessionWindowUpdateEntry = std::int32_t(__stdcall*)(void* window);

struct FreshGameSessionDependencies {
  SessionObjectEntry clear_action_record;
  SessionCdeclValueEntry toggle_status_ui;
  SessionCdeclValueEntry update_game_window_cursor;
  SessionObjectEntry initialize_direct_sound_receiver;
  SessionObjectEntry prepare_direct_sound_receiver;
  SessionObjectValueEntry set_direct_sound_mode;
  SessionWindowQuery fixed_session_window;
  SessionWindowVisibleQuery is_window_visible;
  SessionObjectEntry hide_session_window;
  SessionVoidEntry close_action_dialog;
  SessionObjectValueEntry set_game_status_mode;
  SessionStateEntry set_notice_text_from_record;
  SessionCdeclValueEntry clear_fixed_battle_flag;
  SessionPresetByteQuery read_preset_11;
  SessionPresetByteQuery read_preset_4;
  SessionByteQuery read_scene_resource_byte;
  SessionVoidEntry refresh_surface_rectangle;
  SessionPaletteEntry load_palette_resource;
  SessionMenuBarEntry draw_menu_bar;
  SessionObjectValueEntry set_text_surface_state;
  SessionObjectValueEntry set_text_surface_color;
  SessionSplashTextEntry draw_splash_text;
  SessionVoidEntry restore_loaded_palette;
  SessionObjectValueEntry set_session_resource_mode;
  SessionVoidEntry set_global_16bit_limits;
  SessionObjectPointerQuery resource_data;
  SessionObjectTextEntry open_logo_resource;
  SessionDecodeEntry decode_logo_resource;
  SessionObjectEntry close_logo_resource;
  SessionBitmapEntry draw_surface_bitmap;
  SessionWindowQuery fixed_game_window;
  SessionClientRectEntry get_client_rect;
  SessionStateEntry initialize_hex_map_surface;
  SessionObjectEntry reset_action_object;
  SessionFillEntry fill_bytes;
  SessionObjectValueEntry initialize_unit_record;
  SessionStateEntry wait_map_resource_thread;
  SessionObjectValueEntry set_timing_deadline;
  SessionVoidEntry wait_for_timing;
  SessionVoidEntry release_and_fade_loaded_palette;
  SessionMapCameraEntry initialize_map_camera;
  SessionVoidEntry restore_window_frame;
  SessionWordQuery read_status_word;
  SessionVoidEntry maximize_game_window;
  SessionCdeclValueEntry write_map_flags;
  SessionVoidEntry retain_render_frame;
  SessionCdeclValueEntry enable_game_menu;
  SessionStateEntry build_battle_unit_records;
  SessionObjectValueEntry clear_unit_mask;
  SessionObjectValueEntry clear_configuration_mask;
  SessionByteQuery read_configuration;
  SessionByteQuery read_unit_condition;
  SessionObjectValueEntry store_unit_condition;
  SessionObjectEntry prepare_action_movement_image;
  SessionConfiguredNameEntry select_configured_unit_name;
  SessionMapOriginEntry set_map_origin;
  SessionObjectEntry copy_map_words;
  SessionObjectEntry refresh_map_region;
  SessionVoidEntry release_render_frame;
  SessionObjectEntry close_direct_sound_receiver;
  SessionWindowUpdateEntry update_window;
  SessionVoidEntry drain_renderer_messages;
  SessionU32Query read_map_left;
  SessionObjectValueEntry store_map_left;
  SessionU32Query read_map_top;
  SessionObjectValueEntry store_map_top;
  SessionObjectEntry destroy_action_record;
};

FreshGameSessionDependencies& fresh_game_session_dependencies() noexcept;
FreshGameSessionDependencies fresh_game_session_default_dependencies() noexcept;
void reset_fresh_game_session_dependencies() noexcept;

// Initialize the zero-saved-mode session. This is the native path that clears
// the previous battle state, initializes presentation and sound resources,
// stages all 115 unit records, builds the battle unit table, applies friendly
// availability masks and refreshes the map. The routine intentionally does
// not treat presentation callbacks as side-effect free: their exact order and
// arguments are part of the recovered behavior.
void __fastcall initialize_fresh_game_session(void* state, void*) noexcept;

}  // namespace caocao::native
