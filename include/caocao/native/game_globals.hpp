#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct NativeWindowRectangle;

struct GlobalStateSnapshot {
  std::uint32_t value_global_state_snapshot_slot_1;
  std::uint32_t value_global_state_snapshot_slot_2;
  std::uint32_t value_global_state_snapshot_slot_3;
  std::uint32_t value_global_state_snapshot_slot_4;
  std::uint32_t value_global_state_snapshot_slot_5;
  std::uint32_t value_global_state_snapshot_slot_6;
  std::uint32_t value_global_state_snapshot_slot_7;
  std::uint16_t value_main_slot_1;
  std::uint32_t value_global_state_snapshot_slot_8;
  std::uint16_t value_global_state_snapshot_slot_9;
  std::uint32_t value_system_global_predicate;
  std::uint32_t value_global_state_snapshot_slot_10;
  std::uint32_t value_global_state_snapshot_slot_11;
  std::uint32_t value_global_state_snapshot_slot_12;
  std::uint32_t value_global_state_snapshot_slot_13;
  std::uint16_t value_global_state_snapshot_slot_14;
  std::uint16_t value_global_state_snapshot_slot_15;
  std::uint8_t value_global_state_snapshot_slot_16;
  std::uint8_t value_global_state_snapshot_slot_17;
  std::uint8_t value_global_state_snapshot_slot_18;
  std::uint8_t value_global_state_snapshot_slot_19;
  std::uint8_t value_global_state_snapshot_slot_20;
  std::uint8_t value_global_state_snapshot_slot_21;
  std::uint8_t value_global_state_snapshot_slot_22;
  std::uint8_t value_global_state_snapshot_slot_23;
  std::uint8_t value_global_state_snapshot_slot_24;
  std::uint8_t value_global_state_snapshot_slot_25;
  std::uint8_t value_global_state_snapshot_slot_26;
  std::uint32_t value_global_state_snapshot_slot_27;
  std::uint8_t value_default_map_width;
  std::uint8_t value_default_map_height;
  std::uint8_t value_global_state_snapshot_slot_28;
  std::uint8_t value_global_state_snapshot_slot_29;
  std::uint32_t value_global_state_snapshot_slot_30;
  std::uint32_t value_main_slot_2;
  std::uint32_t value_global_state_snapshot_slot_31;
  std::uint32_t value_global_state_snapshot_slot_32;
  std::uint32_t value_global_state_snapshot_slot_33;
  std::uint32_t value_global_state_snapshot_slot_34;
  std::uint16_t value_map_grid_state_snapshot_slot_1;
  std::uint16_t value_map_grid_state_snapshot_slot_2;
  std::uint32_t value_global_state_snapshot_slot_35;
  std::uint32_t value_global_state_snapshot_slot_36;
  std::array<std::uint8_t, 0x79> fixed_six_stride_state;
  std::array<std::uint8_t, 0x4A> fixed_text_layout_state;
};

using TriangleTable = std::array<std::int16_t, 10000>;

struct RendererGlobalSnapshot {
  std::uint32_t current_surface_index;
  std::uint32_t surface_width_renderer_global_snapshot;
  std::uint32_t surface_height_renderer_global_snapshot;
  std::uint32_t surface_mode;
  std::uint32_t surface_mask;
  std::uint32_t primary_surface_state;
  std::uint32_t secondary_surface_state;
  std::uint32_t primary_color;
  std::uint32_t primary_tail_color;
  std::uint32_t secondary_color;
  std::uint32_t secondary_tail_color;
  std::uint32_t clip_left;
  std::uint32_t clip_top;
  std::uint32_t clip_right;
  std::uint32_t clip_bottom;
  std::uint32_t vertical_orientation;
  std::uint32_t draw_base;
  std::array<std::uint8_t, 0xC0> draw_palette_block;
  std::uint32_t draw_palette_count;
  std::array<std::uint8_t, 0x101> text_conversion_block;
  std::uint32_t text_codepage;
  std::uint32_t text_wide_encoding;
  std::uint32_t text_default_char;
  std::uint32_t text_lead_byte_1;
  std::uint32_t text_lead_byte_2;
  std::uint32_t text_lead_byte_3;
  std::array<std::uint8_t, 0x100> text_case_mapping;
  std::uint32_t text_mapping_api_mode;
  std::uint32_t text_string_type_api_mode;
  std::array<std::uint8_t, 0x10> palette_bitmask;
};

struct SurfaceUpdateSnapshot {
  std::uint32_t current_surface_index;
  std::uint32_t update_mode;
  std::uint32_t copy_disabled;
  std::uint32_t legacy_palette_mode;
  std::uint32_t source_surface;
  std::uint32_t window_surface_update_snapshot;
  std::uint32_t palette_palette_snapshot;
  std::int32_t rectangle_x;
  std::int32_t rectangle_y;
  std::int32_t rectangle_width;
  std::int32_t rectangle_height;
  std::uint32_t draw_base;
};

struct PaletteSnapshot {
  std::uint32_t palette_palette_snapshot;
  std::uint32_t range_first;
  std::uint32_t range_count;
  std::uint32_t legacy_palette_mode;
  std::uint32_t surface_count;
  std::array<std::uint8_t, 0x400> palette_block;
  std::array<std::uint8_t, 0x400> native_entries;
};

constexpr std::size_t kSurfaceSnapshotCapacity = 16;

struct SurfaceInitializationSnapshot {
  std::uint32_t selected_index;
  std::uint32_t surface_count;
  std::uint32_t draw_base;
  std::uint32_t state_surface_initialization_snapshot_slot_1;
  std::uint32_t state_surface_initialization_snapshot_slot_2;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> widths;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> heights;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> modes;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> masks;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> primary_states;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> secondary_states;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> primary_colors;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> primary_tails;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> secondary_colors;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> secondary_tails;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> dirty_x;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> dirty_y;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> dirty_width;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> dirty_height;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> objects_surface_initialization_snapshot;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> surfaces;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> windows;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> offsets_x;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> offsets_y;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> clip_left;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> clip_top;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> clip_right;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> clip_bottom;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> rect_x;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> rect_y;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> rect_width;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> rect_height;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> values;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> retained_objects;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> vertical_orientations;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> height_deltas;
  std::uint32_t main_device_context;
  std::uint32_t main_map_mode;
  std::uint32_t main_selected_0;
  std::uint32_t main_selected_1;
  std::uint32_t main_object_0;
  std::uint32_t main_object_1;
  std::uint32_t palette_palette_snapshot;
  std::uint32_t input_queue_count;
  std::uint32_t input_queue_write;
  std::uint32_t input_queue_read;
  std::array<std::uint16_t, kSurfaceSnapshotCapacity> input_queue_values;
};

struct RendererSetupSnapshot {
  std::uint32_t selected_index;
  std::uint32_t surface_count;
  std::uint32_t draw_base;
  std::uint32_t main_device_context;
  std::uint32_t main_map_mode;
  std::uint32_t main_selected_0;
  std::uint32_t main_selected_1;
  std::uint32_t main_object_0;
  std::uint32_t main_object_1;
  std::uint32_t palette_palette_snapshot;
  std::uint32_t legacy_palette_mode;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> objects_surface_initialization_snapshot;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> retained;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> surfaces;
  std::array<std::uint8_t, 0x38> pre_renderer_state;
  std::array<std::uint8_t, 0x38> text_metrics;
};

using SystemParametersInfoEntry = std::int32_t(__stdcall*)(
    std::uint32_t action, std::uint32_t parameter, void* data,
    std::uint32_t win_ini);
using GetSystemMetricsEntry = std::int32_t(__stdcall*)(std::int32_t index);
using SetWindowPositionEntry = std::int32_t(__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags);
using GetWindowRectangleEntry = std::int32_t(__stdcall*)(
    void* window, void* rectangle) noexcept;
using MoveWindowEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint);
using RebuildRendererSurfacesEntry = std::uint32_t(__cdecl*)() noexcept;
using CreateRendererSurfaceEntry = void*(__cdecl*)(
    std::uint32_t index, std::int32_t width, std::int32_t height) noexcept;
using InitializeSurfacePaletteEntry = void(__cdecl*)() noexcept;
using ResizeSelectedSurfaceEntry = std::uint32_t(__cdecl*)(
    std::int32_t width, std::int32_t height) noexcept;
using ResizeGameWindowEntry = void(__cdecl*)(
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept;
using SelectSurfaceDrawBaseEntry = void(__cdecl*)(
    std::int32_t surface_index) noexcept;
using MciSendCommandEntry = std::uint32_t(__stdcall*)(
    std::uint32_t device, std::uint32_t message, std::uintptr_t flags,
    void* parameters) noexcept;
using UnhookWindowsHookExEntry = std::int32_t(__stdcall*)(void* hook) noexcept;
using SetActiveWindowEntry = void*(__stdcall*)(void* window) noexcept;
using GetWindowThreadProcessIdEntry = std::uint32_t(__stdcall*)(
    void* window, std::uint32_t* process_id) noexcept;
using SetWindowsHookExEntry = void*(__stdcall*)(
    std::int32_t hook_type, void* hook_proc, void* module,
    std::uint32_t thread_id) noexcept;
using CallNextHookExEntry = std::int32_t(__stdcall*)(
    void* hook, std::int32_t code, std::uintptr_t wparam,
    void* info) noexcept;
using SetCursorEntry = void*(__stdcall*)(void* cursor) noexcept;
using MessageBoxEntry = std::int32_t(__stdcall*)(
    void* window, const char* text, const char* caption,
    std::uint32_t type) noexcept;

struct WindowGeometrySnapshot {
  std::uint32_t requested_width;
  std::uint32_t requested_height;
  std::uint32_t resize_flags;
};

struct WindowLayoutRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

struct WindowLayoutSnapshot {
  std::array<std::uint8_t, 0x54> rectangle_run;
  std::uint32_t width_window_layout_snapshot;
  std::uint32_t height_window_layout_snapshot;
  std::uint32_t game_window;
  std::uint32_t size_window_window_layout_snapshot;
  WindowLayoutRectangle rectangle_set_window_layout_state;
};

void set_system_parameters_info_entry(SystemParametersInfoEntry entry) noexcept;
SystemParametersInfoEntry get_system_parameters_info_entry() noexcept;
void set_get_system_metrics_entry(GetSystemMetricsEntry entry) noexcept;
GetSystemMetricsEntry get_get_system_metrics_entry() noexcept;
void set_set_window_position_entry(SetWindowPositionEntry entry) noexcept;
SetWindowPositionEntry get_set_window_position_entry() noexcept;
void set_get_client_rectangle_entry(GetWindowRectangleEntry entry) noexcept;
GetWindowRectangleEntry get_get_client_rectangle_entry() noexcept;
void set_window_geometry_rectangle_entry(
    GetWindowRectangleEntry entry) noexcept;
GetWindowRectangleEntry get_window_geometry_rectangle_entry() noexcept;
void set_move_window_entry(MoveWindowEntry entry) noexcept;
MoveWindowEntry get_move_window_entry() noexcept;
void set_rebuild_renderer_surfaces_entry(
    RebuildRendererSurfacesEntry entry) noexcept;
RebuildRendererSurfacesEntry get_rebuild_renderer_surfaces_entry() noexcept;
void set_create_renderer_surface_entry(
    CreateRendererSurfaceEntry entry) noexcept;
CreateRendererSurfaceEntry get_create_renderer_surface_entry() noexcept;
void set_initialize_surface_palette_entry(
    InitializeSurfacePaletteEntry entry) noexcept;
InitializeSurfacePaletteEntry get_initialize_surface_palette_entry() noexcept;
void set_resize_selected_surface_entry(
    ResizeSelectedSurfaceEntry entry) noexcept;
ResizeSelectedSurfaceEntry get_resize_selected_surface_entry() noexcept;
void set_resize_game_window_entry(ResizeGameWindowEntry entry) noexcept;
ResizeGameWindowEntry get_resize_game_window_entry() noexcept;
void set_select_surface_draw_base_entry(
    SelectSurfaceDrawBaseEntry entry) noexcept;
SelectSurfaceDrawBaseEntry get_select_surface_draw_base_entry() noexcept;
void set_mci_send_command_entry(MciSendCommandEntry entry) noexcept;
MciSendCommandEntry get_mci_send_command_entry() noexcept;
void set_unhook_windows_hook_ex_entry(UnhookWindowsHookExEntry entry) noexcept;
UnhookWindowsHookExEntry get_unhook_windows_hook_ex_entry() noexcept;
void set_set_active_window_entry(SetActiveWindowEntry entry) noexcept;
SetActiveWindowEntry get_set_active_window_entry() noexcept;
void set_get_window_thread_process_id_entry(
    GetWindowThreadProcessIdEntry entry) noexcept;
GetWindowThreadProcessIdEntry get_get_window_thread_process_id_entry() noexcept;
void set_set_windows_hook_ex_entry(SetWindowsHookExEntry entry) noexcept;
SetWindowsHookExEntry get_set_windows_hook_ex_entry() noexcept;
void set_call_next_hook_ex_entry(CallNextHookExEntry entry) noexcept;
CallNextHookExEntry get_call_next_hook_ex_entry() noexcept;
void set_set_cursor_entry(SetCursorEntry entry) noexcept;
SetCursorEntry get_set_cursor_entry() noexcept;
void set_message_box_entry(MessageBoxEntry entry) noexcept;
MessageBoxEntry get_message_box_entry() noexcept;
void set_avi_mci_device(std::uint16_t device) noexcept;
std::uint16_t avi_mci_device() noexcept;
void set_avi_completion_flag(std::uint32_t value) noexcept;
std::uint32_t avi_completion_flag() noexcept;
void set_avi_continue_flag(std::uint32_t value) noexcept;
std::uint32_t avi_continue_flag() noexcept;
void set_avi_hook_handle(std::uintptr_t hook) noexcept;
std::uintptr_t avi_hook_handle() noexcept;
void set_avi_overlay_window(std::uintptr_t window) noexcept;
std::uintptr_t avi_overlay_window() noexcept;

std::uint32_t write_global_main_slot_1(std::uint32_t value) noexcept;
void set_window_callback_run_slot_1(std::uintptr_t callback) noexcept;
std::uintptr_t window_callback_game_globals_slot_1() noexcept;
void set_window_callback_run_slot_2(std::uintptr_t callback) noexcept;
std::uintptr_t window_callback_game_globals_slot_2() noexcept;
std::uint32_t clear_global_main() noexcept;
std::uint32_t write_global_main_slot_2(std::uint32_t value) noexcept;
std::uint32_t exchange_global(std::uint32_t value) noexcept;
std::uint32_t retry_heap_allocation(std::uint32_t size) noexcept;
std::uint32_t next_random() noexcept;
std::uint32_t random_modulo(std::uint32_t limit) noexcept;
std::uint8_t random_less_than(std::uint32_t threshold) noexcept;
void clear_initialization_globals() noexcept;
std::uint16_t selected_status_object_count() noexcept;
void set_selected_status_object_count(std::uint16_t count) noexcept;
void set_status_action_mask(std::uint32_t mask) noexcept;
std::uint8_t scene_status_mode() noexcept;
void set_scene_status_mode(std::uint8_t value) noexcept;
void clear_global_initialize_eight_records() noexcept;
void clear_global_game_globals_slot_1() noexcept;
void clear_global_game_globals_slot_2() noexcept;
void clear_global_game_globals_slot_3() noexcept;
std::uint32_t* fixed_owned_handle() noexcept;
std::uint16_t read_global_pulse_status_mask() noexcept;
void write_global_set_status_flag_write_and_restore(std::uint16_t value) noexcept;
std::uint8_t* global_state() noexcept;
std::uint16_t read_global_word() noexcept;
void write_global_word(std::uint16_t value) noexcept;
void initialize_global_pair() noexcept;
std::uint32_t* fixed_global_sound_state() noexcept;
void clear_global_byte_initialize_global_slot_1() noexcept;
void clear_global_byte_initialize_global_slot_2() noexcept;
void clear_global_byte_initialize_global_slot_3() noexcept;
void clear_global_byte_initialize_global_slot_4() noexcept;
void clear_global_byte_initialize_global_slot_5() noexcept;
void clear_global_byte_initialize_global_slot_6() noexcept;
void clear_global_byte_initialize_global_slot_7() noexcept;
void clear_global_byte_initialize_global_slot_8() noexcept;
void clear_global_byte_initialize_global_slot_9() noexcept;
void clear_global_byte_initialize_global_slot_10() noexcept;
std::uint32_t consume_global() noexcept;
void set_main_window_start_state(std::uint32_t value) noexcept;
std::uint32_t match_one_and_global_word(
    void* object, std::uint32_t expected_one,
    std::uint32_t expected_word) noexcept;
std::uint32_t sound_state_is_initialized() noexcept;
std::uint32_t mci_playback_state() noexcept;
void pause_mci_playback() noexcept;
std::uint32_t play_mci_with_notification(
    std::uint32_t window) noexcept;
void pause_current_mci_audio() noexcept;
std::uint32_t resume_current_mci_audio() noexcept;
std::uint32_t initialize_avi_device_initialize_fixed_avi_device() noexcept;
void initialize_fixed_avi_device() noexcept;
std::uint32_t initialize_avi_device_run_slot_1() noexcept;
std::uint32_t initialize_avi_device_run_slot_2() noexcept;
std::uint32_t mci_playback_is_paused() noexcept;
std::uint32_t seek_and_play_avi(
    void* player, std::uint32_t window) noexcept;
std::uint32_t close_avi_player(void* player, void* window) noexcept;
void center_avi_overlay(void* player, void* window) noexcept;
std::uint32_t close_fixed_avi_player(void* window) noexcept;
void center_fixed_avi_overlay(void* window) noexcept;
std::uint32_t initialize_avi_player(
    void* player, void* window, const char* path) noexcept;
void clear_global_bit(std::uint32_t bit) noexcept;
std::uint16_t allocate_first_clear_bit() noexcept;
void write_global_byte_set_startup_mode_slot_1(std::uint8_t value) noexcept;
std::uint8_t read_global_byte_render_status_in_mode_two() noexcept;
void write_global_byte_set_startup_mode_slot_2(std::uint8_t value) noexcept;
std::uint8_t read_global_byte_default_read_selector() noexcept;
bool configuration_byte_is_three() noexcept;
std::uint8_t global_palette_stretch_enabled() noexcept;
std::int32_t resolve_code_page(std::int32_t requested) noexcept;
std::uint32_t initialize_code_page(
    std::int32_t requested) noexcept;
void initialize_default_code_page() noexcept;
void rebuild_text_conversion_tables() noexcept;
std::uint32_t coordinate_within_global_limits(
    const std::uint8_t* coordinate) noexcept;
void read_selected_surface_dimensions(
    std::uint32_t* width, std::uint32_t* height) noexcept;
void* create_renderer_surface(
    std::uint32_t index, std::int32_t width, std::int32_t height) noexcept;
std::uint32_t resize_selected_surface(
    std::int32_t width, std::int32_t height) noexcept;
std::uint32_t rebuild_renderer_surfaces() noexcept;
std::uint32_t register_renderer_surface(
    void* window, std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept;
void set_selected_surface_mode(std::uint32_t value) noexcept;
void configure_selected_primary_surface(
    std::uint32_t state, std::uint32_t color, std::uint32_t tail_color) noexcept;
void configure_selected_secondary_surface(
    std::uint32_t state, std::uint32_t color, std::uint32_t tail_color) noexcept;
void calculate_selected_surface_clip(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height) noexcept;
std::uint32_t selected_surface_pixel_address(
    std::uint32_t offset, std::uint32_t y) noexcept;
void plot_surface_pixel(std::int32_t x, std::int32_t y) noexcept;
void draw_surface_horizontal_line(
    std::int32_t x, std::int32_t y, std::int32_t end_x) noexcept;
void draw_surface_vertical_line(
    std::int32_t x, std::int32_t y, std::int32_t end_y) noexcept;
bool intersect_surface_rectangle(
    std::array<std::int32_t, 4>& output,
    const std::array<std::int32_t, 4>& rectangle,
    const std::array<std::int32_t, 4>& clip) noexcept;
void plot_surface_pattern_pixel(
    std::int32_t x, std::int32_t y, std::uint8_t pattern) noexcept;
void draw_surface_line(std::array<std::int32_t, 4>& line) noexcept;
void draw_surface_clipped_line(
    std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2,
    std::uint32_t pattern_bits) noexcept;
void fill_surface_solid_rectangle(
    const std::array<std::int32_t, 4>& rectangle) noexcept;
void draw_surface_rectangle(
    std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2,
    std::int32_t mode) noexcept;
void draw_surface_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
void capture_surface_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
void draw_surface_masked_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
void update_animated_palette(
    std::int32_t first, std::uint32_t count,
    const std::uint8_t* source) noexcept;
void read_palette_rgb(
    std::int32_t first, std::int32_t count,
    std::uint8_t* output) noexcept;
void fill_surface_pattern_rectangle(
    const std::array<std::int32_t, 4>& rectangle) noexcept;
void draw_surface_rectangle_outline(
    const std::array<std::int32_t, 4>& rectangle) noexcept;
void blend_surface_rectangle(
    std::int32_t surface_index, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height) noexcept;
void add_surface_dirty_rectangle(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height) noexcept;
bool update_surface_frame_counter(std::int32_t operation) noexcept;
void select_surface_draw_base(std::int32_t surface_index) noexcept;
void refresh_selected_surface() noexcept;
void* allocate_system_palette(
    std::int32_t first, std::int32_t count,
    std::uint8_t* palette_entries) noexcept;
void rebuild_black_reserved_palette() noexcept;
void rebuild_surface_palette(
    std::int32_t first, std::int32_t count) noexcept;
void initialize_surface_palette() noexcept;
void refresh_surface_rectangle() noexcept;
void initialize_renderer_surfaces() noexcept;
void query_work_area(
    std::int32_t& width, std::int32_t& height) noexcept;
void resize_game_window(
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept;
void set_window_layout_state(const WindowLayoutSnapshot& state) noexcept;
WindowLayoutSnapshot window_layout_snapshot() noexcept;
void* window_layout_object() noexcept;
void set_window_layout_origin(std::int32_t x,
                                     std::int32_t y) noexcept;
NativeWindowRectangle* window_frame_bounds(
    NativeWindowRectangle* rectangle) noexcept;
NativeWindowRectangle* auxiliary_frame_bounds(
    NativeWindowRectangle* rectangle) noexcept;
void restore_window_frame() noexcept;
void maximize_game_window() noexcept;
void set_game_window_border(std::int32_t enabled) noexcept;
void preserve_window_layout_extents() noexcept;
void* choose_window_placement(void* window, void* placement) noexcept;
void constrain_window_layout(std::int32_t x, std::int32_t y) noexcept;
void reset_window_layout() noexcept;
WindowGeometrySnapshot window_geometry_snapshot() noexcept;
void release_surface(std::uint32_t surface_index) noexcept;
void destroy_renderer_surfaces() noexcept;
void terminate_renderer(std::uint32_t exit_code) noexcept;
std::uintptr_t window_proc_game_window_proc(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
RendererSetupSnapshot renderer_setup_snapshot() noexcept;
std::uint8_t* pre_renderer_state_address(
    std::uint32_t address, std::size_t size) noexcept;
SurfaceUpdateSnapshot surface_update_snapshot() noexcept;
PaletteSnapshot palette_snapshot() noexcept;
SurfaceInitializationSnapshot surface_initialization_snapshot() noexcept;
void expand_draw_palette(
    std::uint32_t ignored, std::int32_t count,
    const std::uint8_t* source) noexcept;
void expand_palette_bitmask(std::uint32_t bits) noexcept;
void reset_differential_draw_palette_state() noexcept;
void clear_text_conversion_state() noexcept;
std::uint8_t text_conversion_byte(std::size_t index) noexcept;
std::uint8_t text_case_mapping_byte(std::size_t index) noexcept;
std::uint32_t text_conversion_api_mode() noexcept;
void set_text_conversion_api_mode(std::uint32_t value) noexcept;
std::uint32_t text_case_api_mode() noexcept;
void set_text_case_api_mode(std::uint32_t value) noexcept;
std::uint32_t text_conversion_code_page() noexcept;
void set_text_conversion_code_page(std::uint32_t value) noexcept;
void set_differential_global_value(std::uint32_t address,
                                   std::uint32_t value) noexcept;
std::uint8_t global_byte_default_result() noexcept;
void set_global_byte_default_store_selected(std::uint8_t value) noexcept;
std::uint8_t global_byte_default_global_flags() noexcept;
void set_global_byte_run(std::uint8_t value) noexcept;
void set_map_view_origin(std::uint16_t x,
                                       std::uint16_t y) noexcept;
std::array<std::uint32_t, 3> menu_reset_values() noexcept;
void set_menu_reset_values(
    std::uint32_t value_set_menu_reset_values_slot_1, std::uint32_t value_set_menu_reset_values_slot_2,
    std::uint32_t value_set_menu_reset_values_slot_3) noexcept;
std::uint8_t* differential_unit_record(
    std::uint32_t index) noexcept;
std::uint8_t* differential_action_record(
    std::uint32_t index) noexcept;
const std::uint8_t* differential_unit_records(
    std::size_t& byte_count) noexcept;
void seed_differential_unit_records(std::uint8_t value) noexcept;
std::uint8_t* differential_global_object_default_camera(
    std::size_t& byte_count) noexcept;
std::uint8_t* differential_global_object_default_refresh_fixed_object(
    std::size_t& byte_count) noexcept;
std::uint8_t* differential_global_object_dispatch_action_command(
    std::size_t& byte_count) noexcept;
void initialize_triangle_table() noexcept;
const TriangleTable& triangle_table_snapshot() noexcept;
std::uint16_t triangle_table_value(std::size_t index) noexcept;
void set_triangle_table_value(std::size_t index,
                                     std::uint16_t value) noexcept;
GlobalStateSnapshot global_state_snapshot() noexcept;
std::uint32_t map_resource_selection() noexcept;
void set_map_resource_selection(std::uint32_t value) noexcept;
std::uint32_t state_flag() noexcept;
void set_state_flag(std::uint32_t value) noexcept;
std::uint8_t action_route_activity() noexcept;
void set_action_route_activity(std::uint8_t value) noexcept;
std::uint32_t flag_word() noexcept;
void set_flag_word(std::uint32_t value) noexcept;
RendererGlobalSnapshot renderer_global_state_snapshot() noexcept;
std::uint32_t renderer_handoff_value() noexcept;
std::uint8_t renderer_finalization_flags() noexcept;
void set_renderer_handoff_value(std::uint32_t value) noexcept;
void set_renderer_finalization_flags(std::uint8_t value) noexcept;

}  // namespace caocao::native
