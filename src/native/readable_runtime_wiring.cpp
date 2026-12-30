#include <caocao/native/readable_runtime_wiring.hpp>

#include <caocao/native/application_menu_extensions.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/avi_playback.hpp>
#include <caocao/native/cd_audio_state.hpp>
#include <caocao/native/configuration_block_access.hpp>
#include <caocao/native/configuration_window_procedure.hpp>
#include <caocao/native/dialog_text.hpp>
#include <caocao/native/display_capability_state.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/file_open.hpp>
#include <caocao/native/fixed_receiver_wrappers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/list_control_procedures.hpp>
#include <caocao/native/mark_resource_loading.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/palette_loading.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/settings_dialog.hpp>
#include <caocao/native/status_window_setup.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/startup_attract_loop.hpp>
#include <caocao/native/startup_resource_helpers.hpp>
#include <caocao/native/startup_scene_sequences.hpp>
#include <caocao/native/text_dialog_confirmation.hpp>
#include <caocao/native/text_dialog_save_load.hpp>
#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/dialog_flow.hpp>
#include <caocao/native/dialog_tracking_procedures.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>
#include <cstdio>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {

namespace {

bool readable_runtime_trace = false;
bool readable_native_diagnostic = false;

}  // namespace

std::uint32_t __fastcall allocate_memory_holder(
    void* holder, void* unused_edx, std::uintptr_t size,
    std::uint8_t flags) noexcept;

namespace {

template <typename To>
To address_as(std::uintptr_t value) noexcept {
  return reinterpret_cast<To>(value);
}

template <typename To>
To address_as(const void* value) noexcept {
  return reinterpret_cast<To>(const_cast<void*>(value));
}

template <typename T>
T native_global(std::uintptr_t address) noexcept {
  T value{};
  std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
  return value;
}

std::intptr_t __stdcall readable_dialog_box_param_a(
    void* instance, const char* template_name, void* parent,
    void* procedure, std::intptr_t parameter) noexcept {
  const auto trace = readable_runtime_trace || readable_native_diagnostic;
  if (trace) {
    std::fprintf(stderr,
                 "readable-dialog-box begin instance=%p template=%p "
                 "parent=%p procedure=%p parameter=%ld\n",
                 instance, template_name, parent, procedure,
                 static_cast<long>(parameter));
    std::fflush(stderr);
  }
  const auto result = ::DialogBoxParamA(
      static_cast<HINSTANCE>(instance), template_name,
      static_cast<HWND>(parent),
      static_cast<DLGPROC>(resolve_readable_dialog_procedure(procedure)),
      static_cast<LPARAM>(parameter));
  if (trace) {
    std::fprintf(stderr, "readable-dialog-box end result=%p error=%lu\n",
                 reinterpret_cast<void*>(result),
                 static_cast<unsigned long>(::GetLastError()));
    std::fflush(stderr);
  }
  return result;
}

std::intptr_t __stdcall readable_create_dialog_param_a(
    void* instance, const char* template_name, void* parent,
    void* procedure, std::intptr_t parameter) noexcept {
  if (readable_runtime_trace || readable_native_diagnostic) {
    std::fprintf(stderr,
                 "readable-create-dialog begin instance=%p template=%p "
                 "parent=%p procedure=%p parameter=%ld\n",
                 instance, template_name, parent, procedure,
                 static_cast<long>(parameter));
    std::fflush(stderr);
  }
  const auto result = reinterpret_cast<std::intptr_t>(::CreateDialogParamA(
      static_cast<HINSTANCE>(instance), template_name,
      static_cast<HWND>(parent),
      static_cast<DLGPROC>(resolve_readable_dialog_procedure(procedure)),
      static_cast<LPARAM>(parameter)));
  if (readable_runtime_trace || readable_native_diagnostic) {
    std::fprintf(stderr,
                 "readable-create-dialog end result=%p error=%lu\n",
                 reinterpret_cast<void*>(result),
                 static_cast<unsigned long>(::GetLastError()));
    std::fflush(stderr);
  }
  return result;
}

void synchronize_native_window_state() noexcept {
  const auto instance = native_global<std::uint32_t>(0x004B6A60U);
  const auto window = native_global<std::uint32_t>(0x004B6A68U);
  if (instance != 0U) {
    set_dialog_instance(reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(instance)));
  }
  if (window != 0U) {
    set_dialog_parent(reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(window)));
  }
  if (window != 0U) set_game_window_handle(window);

  auto& scene = startup_scene_dependencies();
  const auto width = native_global<std::uint32_t>(0x0048E858U);
  const auto height = native_global<std::uint32_t>(0x0048E85CU);
  if (width != 0U) scene.screen_first = width;
  if (height != 0U) scene.screen_second = height;
}

std::uint32_t __fastcall allocate_startup_resource(
    void* receiver, void*, std::uint32_t size,
    std::uint32_t mode) noexcept {
  return allocate_memory_holder(
      receiver, nullptr, static_cast<std::uintptr_t>(size),
      static_cast<std::uint8_t>(mode));
}

void __cdecl fatal_startup_resource(const char* message) noexcept {
  (void)release_renderer_state(address_as<std::uint32_t>(message));
}

std::uint32_t __fastcall load_startup_logo(
    void* receiver, void*, const char* name) noexcept {
  return read_lzss_resource(receiver, name) ? 1U : 0U;
}

bool __fastcall open_lzss_file(
    void* receiver, void*, const char* path,
    std::int32_t mode) noexcept {
  return static_cast<NativeFileHandle*>(receiver)->open_file_with_retry(
             path, static_cast<std::uint16_t>(mode)) != 0U;
}

std::uint32_t __fastcall read_lzss_file(
    void* receiver, void*, void* buffer,
    std::uint32_t size) noexcept {
  return read_file_default_read_file(
      receiver, nullptr, buffer, size);
}

void __fastcall seek_lzss_file(
    void* receiver, void*, std::int32_t offset,
    std::int32_t origin) noexcept {
  seek_file(
      receiver, nullptr, offset, static_cast<std::uint32_t>(origin));
}

std::uint32_t __fastcall load_startup_message(
    void* receiver, void*, const char* name,
    std::uint32_t mode) noexcept {
  return static_cast<NativeFileHandle*>(receiver)->open_file_with_retry(
      name, static_cast<std::uint16_t>(mode));
}

std::uint16_t __fastcall startup_status_word(
    const void* receiver, void*) noexcept {
  return field_u16_compare_session_mode0(receiver);
}

void __cdecl startup_audio_control(std::uint32_t value) noexcept {
  synchronize_native_window_state();
  enable_game_menu(value);
}

void __cdecl startup_configure_mci(
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth, std::uint32_t fifth) noexcept {
  (void)play_avi(
      fixed_string_state().data(),
      address_as<void*>(game_window_handle()),
      static_cast<std::uint16_t>(first), static_cast<std::int32_t>(second),
      static_cast<std::int32_t>(third), static_cast<std::int32_t>(fourth),
      0U, fifth);
}

void __cdecl renderer_reset_adapter() noexcept {
  synchronize_native_window_state();
  reset_window_layout();
}

void __fastcall close_fixed_menu_adapter(void* receiver, void*) noexcept {
  (void)stop_cd_audio(receiver);
}

void __cdecl pump_mouse_adapter() noexcept {
  wait_for_cursor_interaction_end();
}

void __fastcall construct_context_adapter(void* receiver, void*) noexcept {
  (void)clear_first_u32_and_return(receiver);
}

void __cdecl configure_sequence_adapter(
    std::uint32_t index, std::uint32_t mode) noexcept {
  load_palette_resource(index, static_cast<std::uint8_t>(mode));
}

void __fastcall load_logo_adapter(
    void* receiver, void*, const char* name) noexcept {
  (void)read_lzss_resource(receiver, name);
}

std::uint32_t __fastcall query_holder_adapter(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  return container_extent_pointer(receiver, first, second, third);
}

void __fastcall bind_context_adapter(
    void* receiver, void*, std::uint32_t index,
    std::uint32_t output) noexcept {
  (void)decompress_lzss_resource(
      receiver, static_cast<std::int32_t>(index),
      address_as<std::uint8_t*>(output));
}

void __fastcall finalize_context_adapter(void* receiver, void*) noexcept {
  (void)close_owned_handle(static_cast<std::uint32_t*>(receiver));
}

void __cdecl present_frame_adapter() noexcept {
  retain_render_frame();
}

void __cdecl select_surface_adapter(std::uint32_t surface) noexcept {
  select_surface_draw_base(static_cast<std::int32_t>(surface));
}

void __cdecl finish_frame_adapter() noexcept {
  refresh_selected_surface();
}

void __cdecl draw_bitmap_adapter(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t data) noexcept {
  draw_surface_bitmap(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y),
      width, static_cast<std::int32_t>(height),
      address_as<const std::uint8_t*>(data));
}

void __cdecl wait_tick_adapter() noexcept {
  release_render_frame();
}

void __cdecl flush_input_adapter() noexcept {
  restore_loaded_palette();
}

void __cdecl queue_scene_adapter(std::uint32_t amount) noexcept {
  run_cursor_hold_scaled_by_thirty(static_cast<std::int32_t>(amount));
}

void __cdecl prepare_scene_adapter() noexcept {
  release_and_fade_loaded_palette();
}

void __cdecl initialize_text_adapter() noexcept {
  fade_palette_to_black();
}

void __cdecl title_control_audio_zero_adapter() noexcept {
  startup_audio_control(0U);
}

void __fastcall title_close_fixed_menu_adapter(
    void* receiver, void* unused) noexcept {
  (void)destroy_system_close_audio(receiver, unused);
}

void __fastcall title_stop_sound_adapter(
    void* receiver, void* unused) noexcept {
  (void)unused;
  stop_direct_sound_stop_direct_sound_adapter(
      static_cast<DirectSoundState*>(receiver));
}

void __fastcall configure_title_state_adapter(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_state(
      fixed_text_layout_cursor().surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall configure_title_color_adapter(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_color(
      fixed_text_layout_cursor().surface,
      static_cast<std::uint8_t>(value));
}

void __cdecl size_surface_adapter(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface(state, color, tail_color);
}

std::uint32_t __cdecl query_icon_adapter(std::uint32_t index) noexcept {
  return read_configuration_block(index);
}

std::uint32_t __cdecl read_logo_loop_adapter() noexcept {
  return render_frame_lock_count();
}

void __fastcall destruct_context_adapter(void* receiver, void*) noexcept {
  (void)destroy_action_record(static_cast<std::uint32_t*>(receiver));
}

void __fastcall apply_global_mode_adapter(
    void* receiver, void*, std::uint32_t value) noexcept {
  *static_cast<std::uint8_t*>(receiver) = static_cast<std::uint8_t>(value);
}

void __cdecl size_window_adapter(
    std::uint32_t width, std::uint32_t height,
    std::uint32_t flags) noexcept {
  synchronize_native_window_state();
  resize_game_window(
      static_cast<std::int32_t>(width), static_cast<std::int32_t>(height),
      flags);
}

void __fastcall initialize_renderer_adapter(void*, void*) noexcept {
  (void)initialize_display_capabilities();
}

void __cdecl initialize_scene_adapter() noexcept {
  drain_renderer_messages_after_delay();
}

void __fastcall reset_message_state_adapter(
    void* receiver, void*) noexcept {
  (void)initialize_cursor_and_return_one(receiver, nullptr);
}

void __cdecl set_scene_mode_adapter(std::uint32_t value) noexcept {
  (void)set_dialog_action_word(static_cast<std::uint16_t>(value));
}

void __cdecl initialize_menu_adapter(std::uint32_t value) noexcept {
  update_game_window_cursor(static_cast<std::int32_t>(value));
}

void __cdecl bind_resources_adapter() noexcept {
  bind_startup_resources();
}

void __cdecl prepare_render_adapter(std::uint32_t value) noexcept {
  (void)write_global_main_slot_2(value);
}

void __cdecl start_audio_adapter() noexcept {
  rebuild_game_menu();
}

void __cdecl shutdown_runtime_adapter(std::uint32_t mode) noexcept {
  (void)destroy_game_runtime(mode);
}

}  // namespace

void* resolve_readable_dialog_procedure(void* procedure) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(procedure);
  switch (address) {
    case 0x0041C069U:
      return start_dialog_window_procedure();
    case 0x0041BADDU:
      return reinterpret_cast<void*>(&configuration_window_procedure);
    case 0x0046CE1CU:
      return reinterpret_cast<void*>(&selection_window_procedure);
    case 0x0046CEA9U:
      return reinterpret_cast<void*>(&list_control_window_run_slot_2);
    case 0x0046CF36U:
      return reinterpret_cast<void*>(&list_control_window_run_slot_3);
    case 0x0046D00BU:
      return reinterpret_cast<void*>(&configuration_window_procedure);
    case 0x0046D0F8U:
      return reinterpret_cast<void*>(&dialog_tracking_window);
    case 0x00479164U:
      return reinterpret_cast<void*>(&dispatch_settings_dialog);
    case 0x0047AE9CU:
      return reinterpret_cast<void*>(&action_panel_dialog_proc);
    case 0x004195AFU:
      return reinterpret_cast<void*>(&status_window_proc_slot0);
    case 0x004199CBU:
      return reinterpret_cast<void*>(&status_window_proc_slot1);
    case 0x00419AE8U:
      return reinterpret_cast<void*>(&status_window_proc_slot2);
    case 0x00419C05U:
      return reinterpret_cast<void*>(&status_window_proc_slot3);
    default:
      return procedure;
  }
}

void set_readable_runtime_trace(bool enabled) noexcept {
  readable_runtime_trace = enabled;
}

bool readable_runtime_trace_enabled() noexcept {
  return readable_runtime_trace;
}

void set_readable_native_diagnostic(bool enabled) noexcept {
  readable_native_diagnostic = enabled;
}

bool readable_native_diagnostic_enabled() noexcept {
  return readable_native_diagnostic;
}

void install_readable_runtime_dependencies() noexcept {
  set_application_menu_extensions_enabled(true);
  set_dialog_box_param_a_entry(&readable_dialog_box_param_a);
  set_create_dialog_param_a_entry(&readable_create_dialog_param_a);

  auto& confirmation = text_dialog_confirmation_dependencies();
  confirmation.confirm_mode_zero = &load_text_dialog_progress;
  confirmation.confirm_mode_nonzero = &save_text_dialog_progress;

  set_lzss_open_entry(&open_lzss_file);
  set_lzss_read_entry(&read_lzss_file);
  set_lzss_seek_entry(&seek_lzss_file);

  startup_resource_dependencies() = {
      &allocate_startup_resource,
      &fatal_startup_resource,
      &load_startup_logo,
      &load_startup_message,
      &startup_status_word,
      &startup_audio_control,
      &startup_configure_mci,
      &initialize_startup_scene_run,
      &run_startup_attract_loop,
      &shutdown_runtime_adapter,
  };

  auto& scene = startup_scene_dependencies();
  scene.renderer_reset = &renderer_reset_adapter;
  scene.close_fixed_menu = &close_fixed_menu_adapter;
  scene.pump_mouse = &pump_mouse_adapter;
  scene.construct_context = &construct_context_adapter;
  scene.configure_sequence = &configure_sequence_adapter;
  scene.load_logo = &load_logo_adapter;
  scene.query_holder = &query_holder_adapter;
  scene.bind_context = &bind_context_adapter;
  scene.finalize_context = &finalize_context_adapter;
  scene.present_frame = &present_frame_adapter;
  scene.select_surface = &select_surface_adapter;
  scene.finish_frame = &finish_frame_adapter;
  scene.draw_bitmap_draw_map_viewport_border = &draw_bitmap_adapter;
  scene.wait_tick = &wait_tick_adapter;
  scene.flush_input = &flush_input_adapter;
  scene.queue_scene = &queue_scene_adapter;
  scene.prepare_scene = &prepare_scene_adapter;
  scene.initialize_text = &initialize_text_adapter;
  scene.size_surface = &size_surface_adapter;
  scene.query_icon = &query_icon_adapter;
  scene.read_logo_loop = &read_logo_loop_adapter;
  scene.destruct_context = &destruct_context_adapter;
  scene.control_audio = &startup_audio_control;
  scene.apply_global_mode = &apply_global_mode_adapter;
  scene.size_window_startup_scene_dependencies = &size_window_adapter;
  scene.initialize_renderer = &initialize_renderer_adapter;
  scene.initialize_scene_startup_scene_dependencies =
      &initialize_scene_adapter;
  scene.initialize_buffers = &initialize_primary_startup_buffers;
  scene.load_marker_resource = &load_mark_resource;
  scene.reset_message_state = &reset_message_state_adapter;
  scene.set_scene_mode = &set_scene_mode_adapter;
  scene.initialize_menu = &initialize_menu_adapter;
  scene.bind_resources = &bind_resources_adapter;
  scene.prepare_render = &prepare_render_adapter;
  scene.start_audio = &start_audio_adapter;
  scene.configure_attract_audio = &configure_attract_audio;
  scene.present_logo = &present_scene_logo;
  scene.configure_startup_audio = &configure_startup_audio;
  scene.present_title = &present_startup_title;

  // Native 0x0042F754 performs these calls in this order when the scripted
  // scenario mode takes over from the title scene. Keep the recovered runtime
  // wiring faithful so 0x22 cannot continue dispatching while the title loop
  // is still alive.
  auto& title_exit = title_scene_exit_dependencies();
  title_exit.pump_mouse = &pump_mouse_adapter;
  title_exit.control_audio_with_zero = &title_control_audio_zero_adapter;
  title_exit.close_fixed_menu = &title_close_fixed_menu_adapter;
  title_exit.stop_sound = &title_stop_sound_adapter;
  title_exit.drain_renderer_input = &drain_renderer_messages_before_delay;
  title_exit.configure_text_title_scene_exit_dependencies_slot_1 =
      &configure_title_state_adapter;
  title_exit.configure_text_title_scene_exit_dependencies_slot_2 =
      &configure_title_color_adapter;
  title_exit.finish_scene = &refresh_selected_surface;
  title_exit.configure_audio = &startup_configure_mci;
  title_exit.initialize_text = &initialize_text_adapter;
}

}  // namespace caocao::native
