#pragma once

#include <cstdint>

namespace caocao::native {

using ActiveRoundVoidEntry = void(__cdecl*)();
using ActiveRoundThisEntry = void(__fastcall*)(void* object, void*);
using ActiveRoundThisU32Entry =
    std::uint32_t(__fastcall*)(void* object, void*);
using ActiveRoundThisByteEntry =
    std::uint8_t(__fastcall*)(void* object, void*);
using ActiveRoundThisValueEntry = void(__fastcall*)(void* object, void*,
                                                    std::uint32_t value);
using ActiveRoundValueEntry = void(__cdecl*)(std::uint32_t value);
using ActiveRoundSoundEntry = void(__fastcall*)(
    void* object, void*, std::uint32_t sound, std::uint32_t restart);
using ActiveRoundCoordinateQueryEntry =
    const std::uint8_t*(__fastcall*)(void* object, void*);
using ActiveRoundCoordinateEntry =
    std::uint8_t(__cdecl*)(const std::uint8_t* coordinates);
using ActiveRoundRecordByteEntry =
    std::uint8_t(__cdecl*)(const void* record);
using ActiveRoundRecordIdentityEntry =
    std::uint32_t(__cdecl*)(const void* record);
using ActiveRoundMaskedPredicateEntry =
    bool(__fastcall*)(void* record, void*, std::uint32_t mask);
using ActiveRoundStatusEntry = std::uint8_t(__cdecl*)();
using ActiveRoundU32Entry = std::uint32_t(__cdecl*)();
using ActiveRoundActionSelectionEntry =
    void(__fastcall*)(void* object, void*, std::uint32_t value);
using ActiveRoundActionExecutionEntry =
    std::uint32_t(__fastcall*)(void* record, void*);
using ActiveRoundWindowPredicateEntry =
    std::uint32_t(__cdecl*)(std::uint32_t window);
using ActiveRoundWindowEntry = void(__cdecl*)(std::uint32_t window);
using ActiveRoundMessageEntry = std::uint32_t(__cdecl*)(
    std::uint32_t window, std::uint32_t message, std::uint32_t first,
    std::uint32_t second);
using ActiveRoundHoverEntry = void(__fastcall*)(
    void* map, void*, const std::uint8_t* coordinates, std::uint32_t flag);
using ActiveRoundDialogEntry =
    std::uint32_t(__cdecl*)(std::uint32_t mode, std::uint32_t text_address);
using ActiveRoundNameSelectionEntry = void(__fastcall*)(
    void* state, void*, std::uint8_t* name, std::uint32_t mode);
using ActiveRoundOriginEntry = void(__fastcall*)(
    void* map, void*, std::uint32_t x, std::uint32_t y);

struct ActiveBattleRoundDependencies {
  ActiveRoundThisEntry initialize_name;
  ActiveRoundVoidEntry pump_window_message;
  ActiveRoundThisEntry refresh_cursor_fields;
  ActiveRoundThisU32Entry update_map_interaction_state;
  ActiveRoundStatusEntry wait_timing_ready;
  ActiveRoundValueEntry start_timing_delay;
  ActiveRoundThisEntry advance_record_state;
  ActiveRoundThisEntry refresh_map_region;
  ActiveRoundCoordinateQueryEntry update_map_cursor_position;
  ActiveRoundCoordinateEntry action_occupant_at_tile;
  ActiveRoundThisU32Entry read_map_refresh_flag;
  ActiveRoundThisEntry refresh_map_state;
  ActiveRoundRecordByteEntry read_configuration;
  ActiveRoundThisByteEntry read_object_byte;
  ActiveRoundStatusEntry read_action_gate;
  ActiveRoundU32Entry read_game_window;
  ActiveRoundThisEntry reset_unit_action;
  ActiveRoundRecordIdentityEntry read_record_identity;
  ActiveRoundNameSelectionEntry select_configured_unit_name;
  ActiveRoundOriginEntry set_map_origin;
  ActiveRoundValueEntry enable_game_menu;
  ActiveRoundValueEntry update_game_window_cursor;
  ActiveRoundActionSelectionEntry select_action_identity;
  ActiveRoundWindowPredicateEntry is_window_visible;
  ActiveRoundU32Entry read_active_window;
  ActiveRoundActionSelectionEntry select_unit_action_slot;
  ActiveRoundU32Entry read_cursor_interaction;
  ActiveRoundValueEntry toggle_status_ui;
  ActiveRoundSoundEntry play_direct_sound;
  ActiveRoundActionExecutionEntry execute_selected_unit_action;
  ActiveRoundActionSelectionEntry stage_selected_unit_record;
  ActiveRoundMessageEntry send_window_message;
  ActiveRoundWindowEntry set_active_window;
  ActiveRoundHoverEntry render_map_unit_hover;
  ActiveRoundU32Entry rotate_available_unit_selection;
  ActiveRoundThisValueEntry write_object_byte;
  ActiveRoundThisEntry prepare_map_origin_motion;
  ActiveRoundDialogEntry show_round_action;
  ActiveRoundVoidEntry cleanup_inactive_units;
  ActiveRoundThisEntry poll_fixed_scene_count;
  ActiveRoundMaskedPredicateEntry masked_unit_bits;
  ActiveRoundMaskedPredicateEntry record_byte_1e_has_mask;
  ActiveRoundRecordByteEntry read_unit_status;
  ActiveRoundVoidEntry auto_save;
};

ActiveBattleRoundDependencies&
active_battle_round_dependencies() noexcept;
void reset_active_battle_round_dependencies() noexcept;

// Poll the active battle map until the round is interrupted, the map requests
// action mode five, no configured friendly unit remains, or the response from
// the round action becomes nonzero. The native AutoDLL ASave trampoline is
// modelled at both insertion points: a nonzero stop flag saves and returns,
// while an active round resumes immediately after the trampoline. Coordinates,
// unit selection, sound, status visibility and the 35-record scans retain their
// exact 32-bit and byte arithmetic.
void __fastcall execute_active_battle_round(
    void* state, void* unused_edx) noexcept;

}  // namespace caocao::native
