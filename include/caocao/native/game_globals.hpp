#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct NativeWindowRectangle;

struct GlobalStateSnapshot {
  std::uint32_t value_4bc014;
  std::uint32_t value_4bcb88;
  std::uint32_t value_48ecd4;
  std::uint32_t value_4bcc48;
  std::uint32_t value_4abf98;
  std::uint32_t value_4abf9c;
  std::uint32_t value_4af4bc;
  std::uint16_t value_498074;
  std::uint32_t value_4ae4c0;
  std::uint16_t value_497ae0;
  std::uint32_t value_492e20;
  std::uint32_t value_492e08;
  std::uint32_t value_4ae4bc;
  std::uint32_t value_4b69b0;
  std::uint32_t value_4b69b4;
  std::uint16_t value_4b0770;
  std::uint16_t value_4b0772;
  std::uint8_t value_4ae4b8;
  std::uint8_t value_4aab90;
  std::uint8_t value_4aab94;
  std::uint8_t value_4aeb48;
  std::uint8_t value_4aab78;
  std::uint8_t value_4af4b8;
  std::uint8_t value_4ae4d8;
  std::uint8_t value_4af4a0;
  std::uint8_t value_4aeb60;
  std::uint8_t value_4af488;
  std::uint8_t value_4a1120;
  std::uint32_t value_498070;
  std::uint8_t value_4b422c;
  std::uint8_t value_4b422d;
  std::uint8_t value_4ac63c;
  std::uint8_t value_4bcc3c;
  std::uint32_t value_4bccd0;
  std::uint32_t value_4bd004;
  std::uint32_t value_4b93b4;
  std::uint32_t value_4bc030;
  std::uint32_t value_4bc028;
  std::uint32_t value_4bc02c;
  std::uint16_t value_49ceb4;
  std::uint16_t value_49ceb6;
  std::uint32_t value_48baec;
  std::uint32_t value_497738;
  std::array<std::uint8_t, 0x79> fixed_six_stride_state_4b6930;
  std::array<std::uint8_t, 0x4A> fixed_text_layout_state_492f38;
};

using TriangleTable = std::array<std::int16_t, 10000>;

struct RendererGlobalSnapshot {
  std::uint32_t current_surface_index;
  std::uint32_t surface_width_4b9220;
  std::uint32_t surface_height_4b9ae0;
  std::uint32_t surface_mode_4b88b8;
  std::uint32_t surface_mask_4b8278;
  std::uint32_t primary_surface_state_4ba3e0;
  std::uint32_t secondary_surface_state_4b75c0;
  std::uint32_t primary_color_4b9c70;
  std::uint32_t primary_tail_color_4b93b8;
  std::uint32_t secondary_color_4b80e8;
  std::uint32_t secondary_tail_color_4b8408;
  std::uint32_t clip_left_4bd120;
  std::uint32_t clip_top_4bd124;
  std::uint32_t clip_right_4bd128;
  std::uint32_t clip_bottom_4bd12c;
  std::uint32_t vertical_orientation_4b8a48;
  std::uint32_t draw_base_4ba21c;
  std::array<std::uint8_t, 0xC0> draw_palette_block_4bd060;
  std::uint32_t draw_palette_count_4bd760;
  std::array<std::uint8_t, 0x101> text_conversion_block_4bcde8;
  std::uint32_t text_codepage_4bcff0;
  std::uint32_t text_wide_encoding_4bd884;
  std::uint32_t text_default_char_4bcff4;
  std::uint32_t text_lead_byte_1_4bcff8;
  std::uint32_t text_lead_byte_2_4bcffc;
  std::uint32_t text_lead_byte_3_4bd000;
  std::array<std::uint8_t, 0x100> text_case_mapping_4bcef0;
  std::uint32_t text_mapping_api_mode_4bd018;
  std::uint32_t text_string_type_api_mode_4bd020;
  std::array<std::uint8_t, 0x10> palette_bitmask_4b78e8;
};

struct SurfaceUpdateSnapshot {
  std::uint32_t current_surface_index;
  std::uint32_t update_mode_4bc018;
  std::uint32_t copy_disabled_4bc02c;
  std::uint32_t legacy_palette_mode_4b7db0;
  std::uint32_t source_surface_4b9948;
  std::uint32_t window_4bbe80;
  std::uint32_t palette_4b8bdc;
  std::int32_t rectangle_x_4b7dc8;
  std::int32_t rectangle_y_4b7f58;
  std::int32_t rectangle_width_4b7a90;
  std::int32_t rectangle_height_4b7c20;
  std::uint32_t draw_base_4ba21c;
};

struct PaletteSnapshot {
  std::uint32_t palette_4b8bdc;
  std::uint32_t range_first_4b8bd8;
  std::uint32_t range_count_4b9ad8;
  std::uint32_t legacy_palette_mode_4b7db0;
  std::uint32_t surface_count_4bc028;
  std::array<std::uint8_t, 0x400> palette_block_4b9548;
  std::array<std::uint8_t, 0x400> native_entries_4b9e10;
};

constexpr std::size_t kSurfaceSnapshotCapacity = 16;

struct SurfaceInitializationSnapshot {
  std::uint32_t selected_index_4bd044;
  std::uint32_t surface_count_4bc028;
  std::uint32_t draw_base_4ba21c;
  std::uint32_t state_4ba3b8;
  std::uint32_t state_4ba210;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> widths_4b9220;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> heights_4b9ae0;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> modes_4b88b8;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> masks_4b8278;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> primary_states_4ba3e0;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> secondary_states_4b75c0;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> primary_colors_4b9c70;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> primary_tails_4b93b8;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> secondary_colors_4b80e8;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> secondary_tails_4b8408;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> dirty_x_4b7dc8;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> dirty_y_4b7f58;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> dirty_width_4b7a90;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> dirty_height_4b7c20;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> objects_4b7750;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> surfaces_4b9948;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> windows_4bbe80;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> offsets_x_4b8598;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> offsets_y_4b859c;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> clip_left_4bd120;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> clip_top_4bd124;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> clip_right_4bd128;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> clip_bottom_4bd12c;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> rect_x_4b8be0;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> rect_y_4b8be4;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> rect_width_4b8be8;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> rect_height_4b8bec;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> values_4ba228;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> retained_objects_4b78f8;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> vertical_orientations_4b8a48;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> height_deltas_4ba570;
  std::uint32_t main_device_context_4b78e0;
  std::uint32_t main_map_mode_4ba3bc;
  std::uint32_t main_selected_0_4ba218;
  std::uint32_t main_selected_1_4b7a88;
  std::uint32_t main_object_0_4b9e00;
  std::uint32_t main_object_1_4b9e04;
  std::uint32_t palette_4b8bdc;
  std::uint32_t input_queue_count_4bc01c;
  std::uint32_t input_queue_write_4bc020;
  std::uint32_t input_queue_read_4bc024;
  std::array<std::uint16_t, kSurfaceSnapshotCapacity> input_queue_values_4ba3c0;
};

struct RendererSetupSnapshot {
  std::uint32_t selected_index_4bd044;
  std::uint32_t surface_count_4bc028;
  std::uint32_t draw_base_4ba21c;
  std::uint32_t main_device_context_4b78e0;
  std::uint32_t main_map_mode_4ba3bc;
  std::uint32_t main_selected_0_4ba218;
  std::uint32_t main_selected_1_4b7a88;
  std::uint32_t main_object_0_4b9e00;
  std::uint32_t main_object_1_4b9e04;
  std::uint32_t palette_4b8bdc;
  std::uint32_t legacy_palette_mode_4b7db0;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> objects_4b7750;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> retained_4b78f8;
  std::array<std::uint32_t, kSurfaceSnapshotCapacity> surfaces_4b9948;
  std::array<std::uint8_t, 0x38> pre_renderer_state_4b7580;
  std::array<std::uint8_t, 0x38> text_metrics_4bd0e0;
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
  std::uint32_t requested_width_4b75b8;
  std::uint32_t requested_height_4ba220;
  std::uint32_t resize_flags_4b9e08;
};

struct WindowLayoutRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

struct WindowLayoutSnapshot {
  std::array<std::uint8_t, 0x54> rectangle_4b4250;
  std::uint32_t width_48e858;
  std::uint32_t height_48e85c;
  std::uint32_t game_window_4b6a68;
  std::uint32_t size_window_4b6a8c;
  WindowLayoutRectangle rectangle_4b7548;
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
void set_avi_mci_device_497ae0(std::uint16_t device) noexcept;
std::uint16_t avi_mci_device_497ae0() noexcept;
void set_avi_completion_flag_497a90(std::uint32_t value) noexcept;
std::uint32_t avi_completion_flag_497a90() noexcept;
void set_avi_continue_flag_497a94(std::uint32_t value) noexcept;
std::uint32_t avi_continue_flag_497a94() noexcept;
void set_avi_hook_handle_497a98(std::uintptr_t hook) noexcept;
std::uintptr_t avi_hook_handle_497a98() noexcept;
void set_avi_overlay_window_497a9c(std::uintptr_t window) noexcept;
std::uintptr_t avi_overlay_window_497a9c() noexcept;

std::uint32_t write_global_4bc014(std::uint32_t value) noexcept;
void set_window_callback_4bc010(std::uintptr_t callback) noexcept;
std::uintptr_t window_callback_4bc010() noexcept;
void set_window_callback_4bc014(std::uintptr_t callback) noexcept;
std::uintptr_t window_callback_4bc014() noexcept;
std::uint32_t clear_global_4bcb88() noexcept;
std::uint32_t write_global_48ecd4(std::uint32_t value) noexcept;
std::uint32_t exchange_global_4bcc48(std::uint32_t value) noexcept;
std::uint32_t retry_heap_allocation_481000(std::uint32_t size) noexcept;
std::uint32_t next_random_47fae7() noexcept;
std::uint32_t random_modulo_47fb13(std::uint32_t limit) noexcept;
std::uint8_t random_less_than_47fb32(std::uint32_t threshold) noexcept;
void clear_initialization_globals_4297a8() noexcept;
std::uint16_t selected_status_object_count_498074() noexcept;
void set_selected_status_object_count_498074(std::uint16_t count) noexcept;
void set_status_action_mask_498070(std::uint32_t mask) noexcept;
std::uint8_t scene_status_mode_4aab94() noexcept;
void set_scene_status_mode_4aab94(std::uint8_t value) noexcept;
void clear_global_4abf9c_43327a() noexcept;
void clear_global_492e20() noexcept;
void clear_global_492e08() noexcept;
void clear_global_4ae4bc() noexcept;
std::uint32_t* fixed_owned_handle_4ae4bc() noexcept;
std::uint16_t read_global_4b0770() noexcept;
void write_global_4b0770(std::uint16_t value) noexcept;
std::uint8_t* global_state_4b0770() noexcept;
std::uint16_t read_global_word_4b0772() noexcept;
void write_global_word_4b0772(std::uint16_t value) noexcept;
void initialize_global_pair_4b69b0() noexcept;
std::uint32_t* fixed_global_sound_state_4b69b0() noexcept;
void clear_global_byte_4ae4b8_42b302() noexcept;
void clear_global_byte_4aab90_42b31b() noexcept;
void clear_global_byte_4aeb48_42b334() noexcept;
void clear_global_byte_4aab78_42b34d() noexcept;
void clear_global_byte_4af4b8_42b366() noexcept;
void clear_global_byte_4ae4d8_42b37f() noexcept;
void clear_global_byte_4af4a0_42b398() noexcept;
void clear_global_byte_4aeb60_42b3b1() noexcept;
void clear_global_byte_4af488_42b3ca() noexcept;
void clear_global_byte_4a1120_42b3e3() noexcept;
std::uint32_t consume_global_4ae4c0() noexcept;
void set_main_window_start_state(std::uint32_t value) noexcept;
std::uint32_t match_one_and_global_word_41f480(
    void* object, std::uint32_t expected_one,
    std::uint32_t expected_word) noexcept;
std::uint32_t global_497ae0_is_not_ffff() noexcept;
std::uint32_t mci_playback_state_41f707() noexcept;
void pause_mci_playback_41f76b() noexcept;
std::uint32_t play_mci_with_notification_41f7a1(
    std::uint32_t window) noexcept;
void pause_current_mci_audio_41f8ba() noexcept;
std::uint32_t resume_current_mci_audio_41f8c9() noexcept;
std::uint32_t initialize_avi_device_41f05f() noexcept;
void initialize_fixed_avi_device_41ef70() noexcept;
std::uint32_t initialize_avi_device_41f072() noexcept;
std::uint32_t initialize_avi_device_41f7fe() noexcept;
std::uint32_t mci_playback_is_paused_41f6b3() noexcept;
std::uint32_t seek_and_play_avi_41f3e4(
    void* player, std::uint32_t window) noexcept;
std::uint32_t close_avi_player_41f0cb(void* player, void* window) noexcept;
void center_avi_overlay_41f2da(void* player, void* window) noexcept;
std::uint32_t close_fixed_avi_player_41f80d(void* window) noexcept;
void center_fixed_avi_overlay_41f84f(void* window) noexcept;
std::uint32_t initialize_avi_player_41f13b(
    void* player, void* window, const char* path) noexcept;
void clear_global_bit_498070_42852f(std::uint32_t bit) noexcept;
std::uint16_t allocate_first_clear_bit_4284c5() noexcept;
void write_global_byte_4ac63c_40b900(std::uint8_t value) noexcept;
std::uint8_t read_global_byte_4ac63c() noexcept;
void write_global_byte_4ac63d(std::uint8_t value) noexcept;
std::uint8_t read_global_byte_4ac63d() noexcept;
bool global_byte_4ac63c_equals_3_40b922() noexcept;
std::uint8_t global_palette_stretch_enabled_4bcc3c() noexcept;
std::int32_t resolve_code_page_4836e0(std::int32_t requested) noexcept;
std::uint32_t initialize_code_page_4834d0(
    std::int32_t requested) noexcept;
void initialize_default_code_page_4839b0() noexcept;
void rebuild_text_conversion_tables_4837d0() noexcept;
std::uint32_t coordinate_within_global_limits_435cd1(
    const std::uint8_t* coordinate) noexcept;
void read_selected_surface_dimensions_47d1a5(
    std::uint32_t* width, std::uint32_t* height) noexcept;
void* create_renderer_surface_47ee63(
    std::uint32_t index, std::int32_t width, std::int32_t height) noexcept;
std::uint32_t resize_selected_surface_47ee0d(
    std::int32_t width, std::int32_t height) noexcept;
std::uint32_t rebuild_renderer_surfaces_47cb16() noexcept;
std::uint32_t register_renderer_surface_47ca88(
    void* window, std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept;
void set_selected_surface_mode_47d1ca(std::uint32_t value) noexcept;
void configure_selected_primary_surface_47d1f1(
    std::uint32_t state, std::uint32_t color, std::uint32_t tail_color) noexcept;
void configure_selected_secondary_surface_47d239(
    std::uint32_t state, std::uint32_t color, std::uint32_t tail_color) noexcept;
void calculate_selected_surface_clip_47d281(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height) noexcept;
std::uint32_t selected_surface_pixel_address_47d308(
    std::uint32_t offset, std::uint32_t y) noexcept;
void plot_surface_pixel_47d3eb(std::int32_t x, std::int32_t y) noexcept;
void draw_surface_horizontal_line_47d77b(
    std::int32_t x, std::int32_t y, std::int32_t end_x) noexcept;
void draw_surface_vertical_line_47d89b(
    std::int32_t x, std::int32_t y, std::int32_t end_y) noexcept;
bool intersect_surface_rectangle_47d689(
    std::array<std::int32_t, 4>& output,
    const std::array<std::int32_t, 4>& rectangle,
    const std::array<std::int32_t, 4>& clip) noexcept;
void plot_surface_pattern_pixel_47db25(
    std::int32_t x, std::int32_t y, std::uint8_t pattern) noexcept;
void draw_surface_line_47da09(std::array<std::int32_t, 4>& line) noexcept;
void draw_surface_clipped_line_47d4be(
    std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2,
    std::uint32_t pattern_bits) noexcept;
void fill_surface_solid_rectangle_47dc50(
    const std::array<std::int32_t, 4>& rectangle) noexcept;
void draw_surface_rectangle_47dbc3(
    std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2,
    std::int32_t mode) noexcept;
void draw_surface_bitmap_47e09b(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
void capture_surface_bitmap_47e251(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
void draw_surface_masked_bitmap_47e382(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
void update_animated_palette_47e867(
    std::int32_t first, std::uint32_t count,
    const std::uint8_t* source) noexcept;
void read_palette_rgb_47e9f1(
    std::int32_t first, std::int32_t count,
    std::uint8_t* output) noexcept;
void fill_surface_pattern_rectangle_47dd8f(
    const std::array<std::int32_t, 4>& rectangle) noexcept;
void draw_surface_rectangle_outline_47df7b(
    const std::array<std::int32_t, 4>& rectangle) noexcept;
void blend_surface_rectangle_47c966(
    std::int32_t surface_index, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height) noexcept;
void add_surface_dirty_rectangle_47c883(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height) noexcept;
bool update_surface_frame_counter_47eba5(std::int32_t operation) noexcept;
void select_surface_draw_base_47cae3(std::int32_t surface_index) noexcept;
void refresh_selected_surface_41e68f() noexcept;
void* allocate_system_palette_47f445(
    std::int32_t first, std::int32_t count,
    std::uint8_t* palette_entries) noexcept;
void rebuild_black_reserved_palette_47f56c() noexcept;
void rebuild_surface_palette_47c754(
    std::int32_t first, std::int32_t count) noexcept;
void initialize_surface_palette_47cd4f() noexcept;
void refresh_surface_rectangle_47d340() noexcept;
void initialize_renderer_surfaces_47cf49() noexcept;
void query_work_area_47ec2b(
    std::int32_t& width, std::int32_t& height) noexcept;
void resize_game_window_47ec82(
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept;
void set_window_layout_state(const WindowLayoutSnapshot& state) noexcept;
WindowLayoutSnapshot window_layout_snapshot() noexcept;
void* window_layout_object_4b4250() noexcept;
void set_window_layout_origin_47b739(std::int32_t x,
                                     std::int32_t y) noexcept;
NativeWindowRectangle* window_frame_bounds_47b75a(
    NativeWindowRectangle* rectangle) noexcept;
NativeWindowRectangle* auxiliary_frame_bounds_47bac7(
    NativeWindowRectangle* rectangle) noexcept;
void restore_window_frame_47bb9f() noexcept;
void maximize_game_window_47bc6b() noexcept;
void set_game_window_border_47bc88(std::int32_t enabled) noexcept;
void preserve_window_layout_extents_47bd6e() noexcept;
void* choose_window_placement_47bde5(void* window, void* placement) noexcept;
void constrain_window_layout_47b410(std::int32_t x, std::int32_t y) noexcept;
void reset_window_layout_47b4f7() noexcept;
WindowGeometrySnapshot window_geometry_snapshot() noexcept;
void release_surface_47ef1f(std::uint32_t surface_index) noexcept;
void destroy_renderer_surfaces_47d107() noexcept;
void terminate_renderer_47f304(std::uint32_t exit_code) noexcept;
std::uintptr_t window_proc_47ef5f(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
RendererSetupSnapshot renderer_setup_snapshot() noexcept;
SurfaceUpdateSnapshot surface_update_snapshot() noexcept;
PaletteSnapshot palette_snapshot() noexcept;
SurfaceInitializationSnapshot surface_initialization_snapshot() noexcept;
void expand_draw_palette_47d38d(
    std::uint32_t ignored, std::int32_t count,
    const std::uint8_t* source) noexcept;
void expand_palette_bitmask_47d723(std::uint32_t bits) noexcept;
void reset_differential_draw_palette_state() noexcept;
void clear_text_conversion_state_483790() noexcept;
std::uint8_t text_conversion_byte_4bcde8(std::size_t index) noexcept;
std::uint8_t text_case_mapping_byte_4bcef0(std::size_t index) noexcept;
void set_differential_global_value(std::uint32_t address,
                                   std::uint32_t value) noexcept;
std::uint8_t global_byte_4b2c28() noexcept;
void set_global_byte_4b2c28(std::uint8_t value) noexcept;
std::uint8_t global_byte_4b4230() noexcept;
void set_global_byte_4b4230(std::uint8_t value) noexcept;
void set_map_view_origin_49ceb4_49ceb6(std::uint16_t x,
                                       std::uint16_t y) noexcept;
std::array<std::uint32_t, 3> menu_reset_values_48bae0() noexcept;
void set_menu_reset_values_48bae0(
    std::uint32_t value_48bae0, std::uint32_t value_48bae4,
    std::uint32_t value_48bae8) noexcept;
std::uint8_t* differential_unit_record_4b2c50(
    std::uint32_t index) noexcept;
std::uint8_t* differential_action_record_4a1b68(
    std::uint32_t index) noexcept;
const std::uint8_t* differential_unit_records_4b2c50(
    std::size_t& byte_count) noexcept;
void seed_differential_unit_records_4b2c50(std::uint8_t value) noexcept;
std::uint8_t* differential_global_object_4b4250(
    std::size_t& byte_count) noexcept;
std::uint8_t* differential_global_object_4b6c78(
    std::size_t& byte_count) noexcept;
std::uint8_t* differential_global_object_4b5df0(
    std::size_t& byte_count) noexcept;
void initialize_triangle_table_427b5c() noexcept;
const TriangleTable& triangle_table_snapshot() noexcept;
std::uint16_t triangle_table_value_498080(std::size_t index) noexcept;
void set_triangle_table_value_498080(std::size_t index,
                                     std::uint16_t value) noexcept;
GlobalStateSnapshot global_state_snapshot() noexcept;
std::uint32_t map_resource_selection_48baec() noexcept;
void set_map_resource_selection_48baec(std::uint32_t value) noexcept;
std::uint32_t state_flag_497738() noexcept;
void set_state_flag_497738(std::uint32_t value) noexcept;
std::uint32_t flag_word_4b3d10() noexcept;
void set_flag_word_4b3d10(std::uint32_t value) noexcept;
RendererGlobalSnapshot renderer_global_state_snapshot() noexcept;

}  // namespace caocao::native
