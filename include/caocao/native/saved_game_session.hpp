#pragma once

#include <caocao/native/fresh_game_session.hpp>

#include <cstdint>

namespace caocao::native {

using SavedActionRecordDestroyEntry = std::uint32_t(__fastcall*)(void*, void*);
using SavedWindowActivateEntry = void*(__stdcall*)(void*);
using SavedU32Query = std::uint32_t(__cdecl*)();

struct SavedGameSessionDependencies {
  SessionObjectEntry clear_action_record;
  SessionCdeclValueEntry toggle_status_ui;
  SessionCdeclValueEntry update_game_window_cursor;
  SessionObjectEntry initialize_direct_sound_receiver;
  SessionObjectEntry prepare_direct_sound_receiver;
  SessionObjectValueEntry set_direct_sound_mode;
  SessionVoidEntry close_action_dialog;
  SessionStateEntry set_notice_text_from_record;
  SessionCdeclValueEntry clear_fixed_battle_flag;
  SessionVoidEntry clear_battle_state_marker;
  SessionVoidEntry refresh_surface_rectangle;
  SessionPaletteEntry load_palette_resource;
  SessionMenuBarEntry draw_menu_bar;
  SessionObjectValueEntry set_text_surface_state;
  SessionObjectValueEntry set_text_surface_color;
  SessionSplashTextEntry draw_splash_text;
  SessionVoidEntry restore_loaded_palette;
  SavedU32Query read_session_mode_marker;
  SessionObjectValueEntry set_session_resource_mode;
  SessionObjectPointerQuery resource_data;
  SessionObjectTextEntry open_logo_resource;
  SessionDecodeEntry decode_logo_resource;
  SessionObjectEntry close_logo_resource;
  SessionBitmapEntry draw_surface_bitmap;
  SessionWindowQuery fixed_game_window;
  SessionClientRectEntry get_client_rect;
  SessionStateEntry wait_map_resource_thread;
  SessionStateEntry initialize_hex_map_surface;
  SessionVoidEntry release_and_fade_loaded_palette;
  SessionMapCameraEntry initialize_map_camera;
  SessionVoidEntry restore_window_frame;
  SessionWordQuery read_status_word;
  SessionVoidEntry maximize_game_window;
  SessionVoidEntry clear_map_state_marker;
  SessionByteQuery read_configuration;
  SessionObjectEntry prepare_action_movement_image;
  SessionVoidEntry retain_render_frame;
  SessionCdeclValueEntry enable_game_menu;
  SessionConfiguredNameEntry select_configured_unit_name;
  SessionMapOriginEntry set_map_origin;
  SessionObjectEntry copy_map_words;
  SessionObjectEntry refresh_map_region;
  SessionVoidEntry release_render_frame;
  SessionVoidEntry drain_renderer_messages;
  SessionObjectEntry close_direct_sound_receiver;
  SessionByteQuery read_direct_sound_state;
  SessionObjectValueEntry set_direct_sound_state;
  SessionObjectValueEntry set_timing_deadline;
  SessionVoidEntry wait_for_timing;
  SavedWindowActivateEntry activate_window;
  SessionWindowUpdateEntry update_window;
  SavedActionRecordDestroyEntry destroy_action_record;
};

SavedGameSessionDependencies& saved_game_session_dependencies() noexcept;
void reset_saved_game_session_dependencies() noexcept;

// Restore the session selected by the incoming state mode. This path runs when
// the saved-mode word is nonzero: it preserves the loaded unit table, clears
// transient interaction fields, rebuilds presentation and camera state,
// prepares configured movement images, selects the first configured unit and
// completes the sound/window handoff. The low byte of the action-record
// destructor result is intentionally masked to zero, matching the native ABI.
std::uint32_t __fastcall restore_saved_game_session(void* state, void*) noexcept;

}  // namespace caocao::native
