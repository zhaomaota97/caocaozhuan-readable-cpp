#include <caocao/native/game_globals.hpp>

#include <caocao/native/ansi_string_case_mapping.hpp>
#include <caocao/native/audio_output.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/image_memory.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/object_table_lifecycles.hpp>
#include <caocao/native/pixel_operations.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/win32_image_wrappers.hpp>
#include <caocao/native/window_placement.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>

namespace caocao::native {

namespace {

HWND muted_mci_overlay = nullptr;
constexpr std::uint32_t kMutedMciDevice = 0x4d43U;
constexpr std::array<char, 7> kMutedMciWindowClass = {
    'S', 'T', 'A', 'T', 'I', 'C', '\0'};
constexpr std::array<char, 1> kMutedMciWindowTitle = {'\0'};

HWND create_muted_mci_overlay() noexcept {
  if (muted_mci_overlay != nullptr && ::IsWindow(muted_mci_overlay)) {
    return muted_mci_overlay;
  }
  muted_mci_overlay = ::CreateWindowExA(
      0, kMutedMciWindowClass.data(), kMutedMciWindowTitle.data(), WS_POPUP,
      0, 0, 640, 480, nullptr, nullptr, nullptr, nullptr);
  return muted_mci_overlay;
}

struct MutedMciFindWindow {
  std::uintptr_t low_word;
  HWND window;
};

BOOL CALLBACK find_muted_mci_window(HWND window, LPARAM parameter) noexcept {
  auto* search = reinterpret_cast<MutedMciFindWindow*>(parameter);
  if ((reinterpret_cast<std::uintptr_t>(window) & 0xffffU) ==
      search->low_word) {
    search->window = window;
    return FALSE;
  }
  return TRUE;
}

HWND resolve_muted_mci_callback(std::uintptr_t callback) noexcept {
  MutedMciFindWindow search{callback & 0xffffU, nullptr};
  ::EnumThreadWindows(::GetCurrentThreadId(), find_muted_mci_window,
                      reinterpret_cast<LPARAM>(&search));
  return search.window != nullptr
             ? search.window
             : reinterpret_cast<HWND>(search.low_word);
}

std::uint32_t muted_mci_send_command(
    std::uint32_t device, std::uint32_t message, std::uintptr_t flags,
    void* parameters) noexcept {
  if (message == MCI_OPEN) {
    auto* open = static_cast<MCI_OPEN_PARMSA*>(parameters);
    if (create_muted_mci_overlay() == nullptr) return MCIERR_DEVICE_OPEN;
    if (open != nullptr) open->wDeviceID = kMutedMciDevice;
    return 0U;
  }
  if (message == MCI_STATUS) {
    auto* status = static_cast<MCI_STATUS_PARMS*>(parameters);
    if (status != nullptr) {
      if (status->dwItem == 4U) {
        status->dwReturn = MCI_MODE_STOP;
      } else if (status->dwItem == 0x4001U) {
        status->dwReturn = reinterpret_cast<std::uintptr_t>(
            create_muted_mci_overlay());
      } else {
        status->dwReturn = 0U;
      }
    }
    return 0U;
  }
  if (message == MCI_WHERE) {
    struct RectangleParameters {
      std::uintptr_t callback;
      RECT rectangle;
    };
    auto* rectangle = static_cast<RectangleParameters*>(parameters);
    if (rectangle != nullptr) {
      rectangle->rectangle = RECT{0, 0, 640, 480};
    }
    return 0U;
  }
  if (message == MCI_PLAY) {
    if ((flags & MCI_NOTIFY) != 0U && parameters != nullptr) {
      const auto callback = *static_cast<const std::uintptr_t*>(parameters);
      (void)::PostMessageA(resolve_muted_mci_callback(callback), MM_MCINOTIFY,
                           MCI_NOTIFY_SUCCESSFUL, device);
    }
    return 0U;
  }
  if (message == MCI_CLOSE) {
    if (muted_mci_overlay != nullptr) {
      (void)::DestroyWindow(muted_mci_overlay);
      muted_mci_overlay = nullptr;
    }
    return 0U;
  }
  (void)device;
  return 0U;
}

std::uint32_t __stdcall system_mci_send_command(
    std::uint32_t device, std::uint32_t message, std::uintptr_t flags,
    void* parameters) noexcept {
  record_audio_request({AudioRequestKind::mci, AudioRequestAction::other,
                        "mciSendCommand",
                        static_cast<std::int32_t>(device), message,
                        static_cast<std::uint32_t>(flags)});
  if (is_audio_output_muted()) {
    return muted_mci_send_command(device, message, flags, parameters);
  }
  return static_cast<std::uint32_t>(::mciSendCommandA(
      static_cast<MCIDEVICEID>(device), message,
      static_cast<DWORD_PTR>(flags),
      reinterpret_cast<DWORD_PTR>(parameters)));
}

std::int32_t __stdcall system_unhook_windows_hook_ex(void* hook) noexcept {
  return ::UnhookWindowsHookEx(static_cast<HHOOK>(hook));
}

void* __stdcall system_set_active_window(void* window) noexcept {
  return ::SetActiveWindow(static_cast<HWND>(window));
}

std::uint32_t __stdcall system_get_window_thread_process_id(
    void* window, std::uint32_t* process_id) noexcept {
  return ::GetWindowThreadProcessId(static_cast<HWND>(window),
                                    reinterpret_cast<LPDWORD>(process_id));
}

void* __stdcall system_set_windows_hook_ex(
    std::int32_t hook_type, void* hook_proc, void* module,
    std::uint32_t thread_id) noexcept {
  return ::SetWindowsHookExA(hook_type, static_cast<HOOKPROC>(hook_proc),
                             static_cast<HINSTANCE>(module), thread_id);
}

std::int32_t __stdcall system_call_next_hook_ex(
    void* hook, std::int32_t code, std::uintptr_t wparam,
    void* info) noexcept {
  return static_cast<std::int32_t>(::CallNextHookEx(
      static_cast<HHOOK>(hook), code, static_cast<WPARAM>(wparam),
      reinterpret_cast<LPARAM>(info)));
}

void* __stdcall system_set_cursor(void* cursor) noexcept {
  return ::SetCursor(static_cast<HCURSOR>(cursor));
}

std::int32_t __stdcall system_message_box(
    void* window, const char* text, const char* caption,
    std::uint32_t type) noexcept {
  return ::MessageBoxA(static_cast<HWND>(window), text, caption, type);
}

std::uintptr_t global_set_window_callback = 0;
std::uintptr_t global_window_proc_slot_1 = 0;
std::uint32_t global_clear_global_slot_1 = 0;
std::uint32_t avi_completion_flag_storage = 0;
std::uint32_t avi_continue_flag_storage = 0;
std::uintptr_t avi_hook_handle_storage = 0;
std::uintptr_t avi_overlay_window_storage = 0;
std::uint32_t global_next_random = 0;
std::uint32_t global_exchange_global = 0;
std::uint32_t renderer_handoff_state = 0;
std::uint8_t renderer_finalization_flag_state = 0;
std::uint32_t global_clear_initialization_globals_slot_1 = 0x4abf98U;
std::uint32_t global_set_differential_global_value_slot_1 = 0;
std::uint32_t global_clear_initialization_globals_slot_2 = 0x4af4bcU;
std::uint16_t global_clear_initialization_globals_slot_3 = 0x8074U;
std::uint32_t global_consume_global = 1U;
std::uint16_t global_set_avi_mci_device = 0U;
std::uint32_t global_clear_global_slot_2 = 0x00492e20U;
std::uint32_t global_clear_global_slot_3 = 0x00492e08U;
std::uint32_t global_clear_global_slot_4 = 0x004ae4bcU;
alignas(8) std::array<std::uint32_t, 2> fixed_sound_state{
    0x004b69b0U, 0x000069b4U};
alignas(4) std::array<std::uint8_t, 0x30> configuration_state_bytes{
    0, 0, 0x72, 0x07, 0};

constexpr std::uintptr_t kNativeFixedSoundState = 0x004B69B0U;
constexpr std::uintptr_t kNativeFixedOwnedHandle = 0x004AE4BCU;
constexpr std::uintptr_t kNativeResourceModeState = 0x00492E20U;
constexpr std::uintptr_t kNativePaletteHolder = 0x00492E08U;
constexpr std::uintptr_t kNativeMapContainer = 0x004AE4A8U;
constexpr std::uintptr_t kNativeUnitSpriteContainer = 0x004AAB80U;
constexpr std::uintptr_t kNativeUnitTileContainer = 0x004AEB38U;
constexpr std::uintptr_t kNativeActionBlockContainer = 0x004AAB68U;
constexpr std::uintptr_t kNativeGridContainer = 0x004AF4A8U;
constexpr std::uintptr_t kNativeImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kNativeStreamContainer = 0x004AF490U;
constexpr std::uintptr_t kNativeTextureContainer = 0x004AEB50U;
constexpr std::uintptr_t kNativePrimaryBuffer = 0x004AF478U;
constexpr std::uintptr_t kNativePanelBuffer = 0x004A1110U;
constexpr std::uintptr_t kNativeConfigurationState = 0x004B0770U;
constexpr std::uintptr_t kNativeAviMciDevice = 0x00497AE0U;
constexpr std::uintptr_t kNativeAviCompletionFlag = 0x00497A90U;
constexpr std::uintptr_t kNativeAviContinueFlag = 0x00497A94U;
constexpr std::uintptr_t kNativeAviHookHandle = 0x00497A98U;
constexpr std::uintptr_t kNativeAviOverlayWindow = 0x00497A9CU;
constexpr std::uintptr_t kNativeSelectedStatusObjectCount = 0x00498074U;
constexpr std::uintptr_t kNativeWindowCallback = 0x004BC010U;
constexpr std::uintptr_t kNativeWindowProcedure = 0x004BC014U;
constexpr std::uintptr_t kNativeClearGlobal = 0x004BCB88U;
constexpr std::uintptr_t kNativeRandomState = 0x0048ECD4U;
constexpr std::uintptr_t kNativeExchangeGlobal = 0x004BCC48U;
constexpr std::uintptr_t kNativeClearInitializationOne = 0x004ABF98U;
constexpr std::uintptr_t kNativeClearInitializationTwo = 0x004AF4BCU;
constexpr std::uintptr_t kNativeActionSlotMask = 0x00498070U;
constexpr std::uintptr_t kNativeCoordinateWidth = 0x004B422CU;
constexpr std::uintptr_t kNativeCoordinateHeight = 0x004B422DU;
constexpr std::uintptr_t kNativeDefaultByte = 0x004B2C28U;
constexpr std::uintptr_t kNativeGlobalFlags = 0x004B4230U;
constexpr std::uintptr_t kNativePaletteStretch = 0x004BCC3CU;
constexpr std::uintptr_t kNativeMapCodePage = 0x004BCCD0U;
constexpr std::uintptr_t kNativeResolveCodePage = 0x004BD004U;
constexpr std::uintptr_t kNativeCodePage = 0x004BCFF0U;
constexpr std::uintptr_t kNativeWideEncoding = 0x004BD884U;
constexpr std::uintptr_t kNativeLocale = 0x004BCFF4U;
constexpr std::uintptr_t kNativeLeadByteOne = 0x004BCFF8U;
constexpr std::uintptr_t kNativeLeadByteTwo = 0x004BCFFCU;
constexpr std::uintptr_t kNativeLeadByteThree = 0x004BD000U;
constexpr std::uintptr_t kNativeTextMappingApi = 0x004BD018U;
constexpr std::uintptr_t kNativeTextStringTypeApi = 0x004BD020U;
constexpr std::uintptr_t kNativeMapOriginX = 0x0049CEB4U;
constexpr std::uintptr_t kNativeMapOriginY = 0x0049CEB6U;
constexpr std::uintptr_t kNativeMapResourceSelection = 0x0048BAECU;
constexpr std::uintptr_t kNativeStateFlag = 0x00497738U;
constexpr std::uintptr_t kNativeActionRouteActivity = 0x004B2C1CU;
constexpr std::uintptr_t kNativeSceneStatusMode = 0x004AAB94U;
constexpr std::uintptr_t kNativeMenuResetValues = 0x0048BAE0U;
constexpr std::uintptr_t kNativeRendererHandoff = 0x004BCBC8U;
constexpr std::uintptr_t kNativeRendererFinalizationFlags = 0x004BCBF9U;
constexpr std::uintptr_t kNativeDrawPaletteCount = 0x004BD760U;

extern std::uint32_t global_fill_surface_pattern_rectangle;
extern std::uint32_t global_allocate_first_clear_bit;
extern std::uint8_t global_coordinate_within_global_limits;
extern std::uint8_t global_set_differential_global_value_slot_2;
extern std::uint8_t global_set_differential_global_value_slot_3;
extern std::uint8_t global_set_differential_global_value_slot_4;
extern std::uint8_t global_global_palette_stretch_enabled;
extern std::uint32_t global_map_multibyte_case;
extern std::uint32_t global_resolve_code_page;
extern std::uint32_t global_initialize_code_page_slot_1;
extern std::uint32_t global_initialize_code_page_slot_2;
extern std::uint32_t global_initialize_code_page_slot_3;
extern std::uint32_t global_initialize_code_page_slot_4;
extern std::uint32_t global_initialize_code_page_slot_5;
extern std::uint32_t global_initialize_code_page_slot_6;
extern std::uint32_t global_ensure_text_conversion_api_modes_slot_1;
extern std::uint32_t global_ensure_text_conversion_api_modes_slot_2;
extern std::uint16_t global_set_differential_global_value_slot_5;
extern std::uint16_t global_set_differential_global_value_slot_6;
extern std::uint32_t global_set_differential_global_value_slot_7;
extern std::uint32_t global_set_differential_global_value_slot_8;
extern std::uint8_t action_route_activity_state;
extern std::uint8_t global_scene_status_mode;
extern std::array<std::uint32_t, 3> menu_reset_values_storage;

template <typename T>
T& fixed_global_storage(std::uintptr_t address, T& fallback) noexcept {
  return native_image_is_mapped()
      ? *reinterpret_cast<T*>(address)
      : fallback;
}

template <typename T>
T mapped_value_or_zero(std::uintptr_t address) noexcept {
  return native_image_is_mapped()
      ? *reinterpret_cast<const T*>(address)
      : T{};
}

std::uint32_t& clear_global_storage() noexcept {
  return fixed_global_storage(kNativeClearGlobal, global_clear_global_slot_1);
}

std::uint32_t& resource_mode_storage() noexcept {
  return fixed_global_storage(kNativeResourceModeState,
                              global_clear_global_slot_2);
}

std::uint32_t& palette_holder_storage() noexcept {
  return fixed_global_storage(kNativePaletteHolder,
                              global_clear_global_slot_3);
}

std::uintptr_t& window_callback_storage() noexcept {
  return fixed_global_storage(kNativeWindowCallback, global_set_window_callback);
}

std::uintptr_t& window_procedure_storage() noexcept {
  return fixed_global_storage(kNativeWindowProcedure, global_window_proc_slot_1);
}

std::uint32_t& random_state_storage() noexcept {
  return fixed_global_storage(kNativeRandomState, global_next_random);
}

std::uint32_t& exchange_global_storage() noexcept {
  return fixed_global_storage(kNativeExchangeGlobal, global_exchange_global);
}

std::uint32_t& clear_initialization_one_storage() noexcept {
  return fixed_global_storage(kNativeClearInitializationOne,
                              global_clear_initialization_globals_slot_1);
}

std::uint32_t& clear_initialization_two_storage() noexcept {
  return fixed_global_storage(kNativeClearInitializationTwo,
                              global_clear_initialization_globals_slot_2);
}

std::uint32_t& transition_state_storage() noexcept {
  return fixed_global_storage(0x004ABF9CU,
                              global_set_differential_global_value_slot_1);
}

std::uint32_t& consumed_state_storage() noexcept {
  return fixed_global_storage(0x004AE4C0U, global_consume_global);
}

std::uint32_t& action_slot_mask_storage() noexcept {
  return fixed_global_storage(kNativeActionSlotMask,
                              global_allocate_first_clear_bit);
}

std::uint8_t& coordinate_width_storage() noexcept {
  return fixed_global_storage(kNativeCoordinateWidth,
                              global_coordinate_within_global_limits);
}

std::uint8_t& coordinate_height_storage() noexcept {
  return fixed_global_storage(kNativeCoordinateHeight,
                              global_set_differential_global_value_slot_2);
}

std::uint8_t& default_byte_storage() noexcept {
  return fixed_global_storage(kNativeDefaultByte,
                              global_set_differential_global_value_slot_3);
}

std::uint8_t& global_flags_storage() noexcept {
  return fixed_global_storage(kNativeGlobalFlags,
                              global_set_differential_global_value_slot_4);
}

std::uint8_t& palette_stretch_storage() noexcept {
  return fixed_global_storage(kNativePaletteStretch,
                              global_global_palette_stretch_enabled);
}

std::uint32_t& map_code_page_storage() noexcept {
  return fixed_global_storage(kNativeMapCodePage, global_map_multibyte_case);
}

std::uint32_t& resolve_code_page_storage() noexcept {
  return fixed_global_storage(kNativeResolveCodePage, global_resolve_code_page);
}

std::uint32_t& code_page_storage() noexcept {
  return fixed_global_storage(kNativeCodePage,
                              global_initialize_code_page_slot_1);
}

std::uint32_t& wide_encoding_storage() noexcept {
  return fixed_global_storage(kNativeWideEncoding,
                              global_initialize_code_page_slot_2);
}

std::uint32_t& locale_storage() noexcept {
  return fixed_global_storage(kNativeLocale,
                              global_initialize_code_page_slot_3);
}

std::uint32_t& lead_byte_one_storage() noexcept {
  return fixed_global_storage(kNativeLeadByteOne,
                              global_initialize_code_page_slot_4);
}

std::uint32_t& lead_byte_two_storage() noexcept {
  return fixed_global_storage(kNativeLeadByteTwo,
                              global_initialize_code_page_slot_5);
}

std::uint32_t& lead_byte_three_storage() noexcept {
  return fixed_global_storage(kNativeLeadByteThree,
                              global_initialize_code_page_slot_6);
}

std::uint32_t& text_mapping_api_storage() noexcept {
  return fixed_global_storage(kNativeTextMappingApi,
                              global_ensure_text_conversion_api_modes_slot_1);
}

std::uint32_t& text_string_type_api_storage() noexcept {
  return fixed_global_storage(kNativeTextStringTypeApi,
                              global_ensure_text_conversion_api_modes_slot_2);
}

std::uint16_t& map_origin_x_storage() noexcept {
  return fixed_global_storage(kNativeMapOriginX,
                              global_set_differential_global_value_slot_5);
}

std::uint16_t& map_origin_y_storage() noexcept {
  return fixed_global_storage(kNativeMapOriginY,
                              global_set_differential_global_value_slot_6);
}

std::uint32_t& map_resource_selection_storage() noexcept {
  return fixed_global_storage(kNativeMapResourceSelection,
                              global_set_differential_global_value_slot_7);
}

std::uint32_t& state_flag_storage() noexcept {
  return fixed_global_storage(kNativeStateFlag,
                              global_set_differential_global_value_slot_8);
}

std::uint8_t& action_route_activity_storage() noexcept {
  return fixed_global_storage(kNativeActionRouteActivity,
                              action_route_activity_state);
}

std::uint8_t& scene_status_mode_storage() noexcept {
  return fixed_global_storage(kNativeSceneStatusMode, global_scene_status_mode);
}

std::array<std::uint32_t, 3>& menu_reset_values_storage_ref() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint32_t, 3>*>(
        kNativeMenuResetValues);
  }
  return menu_reset_values_storage;
}

std::uint8_t fixed_container_state(std::uintptr_t container,
                                   std::uint8_t fallback) noexcept {
  return native_image_is_mapped()
      ? *reinterpret_cast<const std::uint8_t*>(container + 0x10U)
      : fallback;
}

std::uint32_t& draw_palette_count_storage() noexcept {
  return fixed_global_storage(kNativeDrawPaletteCount,
                              global_fill_surface_pattern_rectangle);
}

std::array<std::uint32_t, 2>& fixed_sound_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint32_t, 2>*>(
        kNativeFixedSoundState);
  }
  return fixed_sound_state;
}

std::array<std::uint8_t, 0x30>& configuration_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint8_t, 0x30>*>(
        kNativeConfigurationState);
  }
  return configuration_state_bytes;
}

std::uint16_t& avi_mci_device_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint16_t*>(kNativeAviMciDevice);
  }
  return global_set_avi_mci_device;
}

std::uint32_t& avi_completion_flag_storage_ref() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeAviCompletionFlag);
  }
  return avi_completion_flag_storage;
}

std::uint32_t& avi_continue_flag_storage_ref() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeAviContinueFlag);
  }
  return avi_continue_flag_storage;
}

std::uintptr_t& avi_hook_handle_storage_ref() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uintptr_t*>(kNativeAviHookHandle);
  }
  return avi_hook_handle_storage;
}

std::uintptr_t& avi_overlay_window_storage_ref() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uintptr_t*>(kNativeAviOverlayWindow);
  }
  return avi_overlay_window_storage;
}

std::uint16_t& selected_status_object_count_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint16_t*>(
        kNativeSelectedStatusObjectCount);
  }
  return global_clear_initialization_globals_slot_3;
}
std::uint8_t global_global_state_snapshot_slot_1 = 0x5aU;
std::uint8_t global_global_state_snapshot_slot_2 = 0x5aU;
std::uint8_t global_scene_status_mode = 0U;
std::uint8_t global_global_state_snapshot_slot_3 = 0x5aU;
std::uint8_t global_global_state_snapshot_slot_4 = 0x5aU;
std::uint8_t global_global_state_snapshot_slot_5 = 0x5aU;
std::uint8_t global_global_state_snapshot_slot_6 = 0x5aU;
std::uint8_t global_global_state_snapshot_slot_7 = 0x5aU;
std::uint8_t global_global_state_snapshot_slot_8 = 0x5aU;
std::uint8_t global_global_state_snapshot_slot_9 = 0x5aU;
std::uint8_t global_global_state_snapshot_slot_10 = 0x5aU;
std::uint32_t global_allocate_first_clear_bit = 0;
namespace { TriangleTable global_triangle_table{}; }
std::uint8_t global_coordinate_within_global_limits = 0;
std::uint8_t global_set_differential_global_value_slot_2 = 0;
std::uint8_t global_set_differential_global_value_slot_3 = 0;
std::uint8_t global_set_differential_global_value_slot_4 = 0;
std::uint8_t global_write_global_byte_slot_1 = 0;
std::uint8_t global_write_global_byte_slot_2 = 0;
std::uint8_t global_global_palette_stretch_enabled = 0;
std::uint8_t action_route_activity_state = 0;
std::uint32_t global_rebuild_text_conversion_tables = 0;
std::uint32_t global_map_multibyte_case = 0;
std::uint32_t global_resolve_code_page = 0;
std::uint32_t selected_surface_index_storage = 0;
std::uint32_t surface_frame_counter_storage = 0;
std::uint32_t renderer_surface_count_storage = 0;
std::uint32_t window_proc_pending_state_storage = 0;
std::uint32_t renderer_termination_state_storage = 0;
std::uint16_t global_set_differential_global_value_slot_5 = 0;
std::uint16_t global_set_differential_global_value_slot_6 = 0;
std::uint32_t global_set_differential_global_value_slot_7 = 0;
std::uint32_t global_set_differential_global_value_slot_8 = 0;
std::array<std::uint32_t, 3> menu_reset_values_storage{};

std::uint32_t& selected_surface_index() noexcept {
  return native_image_is_mapped()
      ? *reinterpret_cast<std::uint32_t*>(
            static_cast<std::uintptr_t>(0x004bd044U))
      : selected_surface_index_storage;
}

std::uint32_t& surface_frame_counter() noexcept {
  return native_image_is_mapped()
      ? *reinterpret_cast<std::uint32_t*>(
            static_cast<std::uintptr_t>(0x004bc018U))
      : surface_frame_counter_storage;
}

std::uint32_t& renderer_surface_count() noexcept {
  return native_image_is_mapped()
      ? *reinterpret_cast<std::uint32_t*>(
            static_cast<std::uintptr_t>(0x004bc028U))
      : renderer_surface_count_storage;
}

std::uint32_t& window_proc_pending_state() noexcept {
  return native_image_is_mapped()
      ? *reinterpret_cast<std::uint32_t*>(
            static_cast<std::uintptr_t>(0x004bc02cU))
      : window_proc_pending_state_storage;
}

std::uint32_t& renderer_termination_state() noexcept {
  return native_image_is_mapped()
      ? *reinterpret_cast<std::uint32_t*>(
            static_cast<std::uintptr_t>(0x004bc030U))
      : renderer_termination_state_storage;
}

constexpr std::uint32_t kUnitRecordBase = 0x004b2c50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::size_t kUnitRecordCount = 0x73U;
constexpr std::size_t kUnitRecordAddressCount = 0xFFU;
std::array<std::uint8_t,
           kUnitRecordStride * kUnitRecordAddressCount>
    unit_records{};
std::array<std::uint8_t, kUnitRecordStride>
    boundary_unit_record{};

constexpr std::size_t kGlobalObjectSizeSlot1 = 0x1b90U;
constexpr std::size_t kGlobalObjectSizeSlot2 = 0x60U;
constexpr std::size_t kGlobalObjectSizeSlot3 = 0x08U;
alignas(4) std::array<std::uint8_t, kGlobalObjectSizeSlot1>
    global_object_differential_global_object_slot_1{};
alignas(4) std::array<std::uint8_t, kGlobalObjectSizeSlot2>
    global_object_differential_global_object_slot_2{};
alignas(4) std::array<std::uint8_t, kGlobalObjectSizeSlot3>
    global_object_differential_global_object_slot_3{0xff, 0xff, 0xff, 0xff,
                         0xff, 0xff, 0xff, 0xff};

std::int32_t __stdcall system_parameters_info(
    std::uint32_t action, std::uint32_t parameter, void* data,
    std::uint32_t win_ini) noexcept {
  return ::SystemParametersInfoA(action, parameter, data, win_ini);
}

std::int32_t __stdcall system_get_system_metrics(
    std::int32_t index) noexcept {
  return ::GetSystemMetrics(index);
}

std::int32_t __stdcall system_set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept {
  return ::SetWindowPos(static_cast<HWND>(window),
                        static_cast<HWND>(insert_after), x, y, width, height,
                        flags);
}

std::int32_t __stdcall system_get_client_rectangle(
    void* window, void* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         static_cast<RECT*>(rectangle));
}

std::int32_t __stdcall system_get_window_rectangle(
    void* window, void* rectangle) noexcept {
  return ::GetWindowRect(static_cast<HWND>(window),
                         static_cast<RECT*>(rectangle));
}

std::int32_t __stdcall system_move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  return ::MoveWindow(static_cast<HWND>(window), x, y, width, height,
                      repaint);
}

SystemParametersInfoEntry system_parameters_info_entry =
    &system_parameters_info;
GetSystemMetricsEntry get_system_metrics_entry = &system_get_system_metrics;
MciSendCommandEntry mci_send_command_entry = &system_mci_send_command;
UnhookWindowsHookExEntry unhook_windows_hook_ex_entry =
    &system_unhook_windows_hook_ex;
SetActiveWindowEntry set_active_window_entry = &system_set_active_window;
GetWindowThreadProcessIdEntry get_window_thread_process_id_entry =
    &system_get_window_thread_process_id;
SetWindowsHookExEntry set_windows_hook_ex_entry = &system_set_windows_hook_ex;
CallNextHookExEntry call_next_hook_ex_entry = &system_call_next_hook_ex;
SetCursorEntry set_cursor_entry = &system_set_cursor;
MessageBoxEntry message_box_entry = &system_message_box;
SetWindowPositionEntry set_window_position_entry =
    &system_set_window_position;
GetWindowRectangleEntry get_client_rectangle_entry =
    &system_get_client_rectangle;
GetWindowRectangleEntry get_window_rectangle_entry =
    &system_get_window_rectangle;
MoveWindowEntry move_window_entry = &system_move_window;
RebuildRendererSurfacesEntry rebuild_renderer_surfaces_entry =
    &rebuild_renderer_surfaces;
CreateRendererSurfaceEntry create_renderer_surface_entry =
    &create_renderer_surface;
InitializeSurfacePaletteEntry initialize_surface_palette_entry =
    &initialize_surface_palette;
ResizeSelectedSurfaceEntry resize_selected_surface_entry =
    &resize_selected_surface;
ResizeGameWindowEntry resize_game_window_entry = &resize_game_window;
SelectSurfaceDrawBaseEntry select_surface_draw_base_entry =
    &select_surface_draw_base;

// The renderer keeps parallel arrays in one zero-initialized native BSS range.
// Preserve that shared address space so indexing one array cannot accidentally
// diverge from the adjacent arrays used by later reconstructed functions.
constexpr std::uint32_t kRendererBssBase = 0x004b75b8U;
constexpr std::size_t kRendererBssSize = 0x3008U;
std::array<std::uint8_t, kRendererBssSize> renderer_bss{};

std::uint8_t* renderer_bss_data() noexcept {
  return native_image_is_mapped()
      ? reinterpret_cast<std::uint8_t*>(
            static_cast<std::uintptr_t>(kRendererBssBase))
      : renderer_bss.data();
}

constexpr std::uint32_t kPreRendererStateBase = 0x004b7580U;
constexpr std::size_t kPreRendererStateSize = 0x38U;
std::array<std::uint8_t, kPreRendererStateSize> pre_renderer_state{};

std::uint8_t* pre_renderer_state_data() noexcept {
  return native_image_is_mapped()
      ? reinterpret_cast<std::uint8_t*>(
            static_cast<std::uintptr_t>(kPreRendererStateBase))
      : pre_renderer_state.data();
}
constexpr std::uint32_t kTextMetricsBase = 0x004bd0e0U;
constexpr std::size_t kTextMetricsSize = 0x38U;

constexpr std::uint32_t kSurfaceWindowBase = 0x004bbe80U;
constexpr std::size_t kSurfaceWindowSize = 0x100U;
std::array<std::uint8_t, kSurfaceWindowSize> surface_windows{};

std::uint8_t* surface_windows_data() noexcept {
  return native_image_is_mapped()
      ? reinterpret_cast<std::uint8_t*>(
            static_cast<std::uintptr_t>(kSurfaceWindowBase))
      : surface_windows.data();
}

constexpr std::uint32_t kClipBssBase = 0x004bd120U;
constexpr std::size_t kClipBssSize = 0x640U;
std::array<std::uint8_t, kClipBssSize> clip_bss{};

std::uint8_t* clip_bss_data() noexcept {
  return native_image_is_mapped()
      ? reinterpret_cast<std::uint8_t*>(
            static_cast<std::uintptr_t>(kClipBssBase))
      : clip_bss.data();
}

constexpr std::uint32_t kDrawPaletteBase = 0x004bd060U;
constexpr std::size_t kDrawPaletteSize = 0xC0U;
std::array<std::uint8_t, kDrawPaletteSize> draw_palette_block{};

std::uint8_t* draw_palette_data() noexcept {
  return native_image_is_mapped()
      ? reinterpret_cast<std::uint8_t*>(
            static_cast<std::uintptr_t>(kDrawPaletteBase))
      : draw_palette_block.data();
}

constexpr std::size_t kTextMetricsOffset = kTextMetricsBase - kDrawPaletteBase;
static_assert(kTextMetricsOffset + kTextMetricsSize <= kDrawPaletteSize);

std::uint8_t* text_metrics_data() noexcept {
  return draw_palette_data() + kTextMetricsOffset;
}

constexpr std::uint32_t kTextConversionBlockBase = 0x004bcde8U;
constexpr std::size_t kTextConversionBlockSize = 0x101U;
std::array<std::uint8_t, kTextConversionBlockSize> text_conversion_block{};
constexpr std::uint32_t kTextCaseMappingBase = 0x004bcef0U;
std::array<std::uint8_t, 0x100> text_case_mapping{};

std::uint8_t* text_conversion_data() noexcept {
  return native_image_is_mapped()
      ? reinterpret_cast<std::uint8_t*>(
            static_cast<std::uintptr_t>(kTextConversionBlockBase))
      : text_conversion_block.data();
}

std::uint8_t* text_case_mapping_data() noexcept {
  return native_image_is_mapped()
      ? reinterpret_cast<std::uint8_t*>(
            static_cast<std::uintptr_t>(kTextCaseMappingBase))
      : text_case_mapping.data();
}

std::uint32_t global_initialize_code_page_slot_1 = 0;
std::uint32_t global_initialize_code_page_slot_2 = 0;
std::uint32_t global_initialize_code_page_slot_3 = 0;
std::uint32_t global_initialize_code_page_slot_4 = 0;
std::uint32_t global_initialize_code_page_slot_5 = 0;
std::uint32_t global_initialize_code_page_slot_6 = 0;
std::uint32_t global_ensure_text_conversion_api_modes_slot_1 = 0;
std::uint32_t global_ensure_text_conversion_api_modes_slot_2 = 0;
std::uint32_t global_fill_surface_pattern_rectangle = 0;

struct BuiltInCodePage {
  std::uint32_t code_page;
  std::uint32_t field_4;
  std::uint32_t field_8;
  std::uint32_t field_12;
  std::array<std::array<std::uint8_t, 8>, 4> ranges;
};

constexpr std::array<BuiltInCodePage, 5> kBuiltInCodePages{{
    {932U, 0x82798260U, 0x00000021U, 0U,
     {{{0xa6U, 0xdfU, 0U, 0U, 0U, 0U, 0U, 0U},
       {0xa1U, 0xa5U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x81U, 0x9fU, 0xe0U, 0xfcU, 0U, 0U, 0U, 0U},
       {0x40U, 0x7eU, 0x80U, 0xfcU, 0U, 0U, 0U, 0U}}}},
    {936U, 0xa3daa3c1U, 0x00000020U, 0U,
     {{{0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x81U, 0xfeU, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x40U, 0xfeU, 0U, 0U, 0U, 0U, 0U, 0U}}}},
    {949U, 0xa3daa3c1U, 0x00000020U, 0U,
     {{{0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x81U, 0xfeU, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x41U, 0xfeU, 0U, 0U, 0U, 0U, 0U, 0U}}}},
    {950U, 0xa2e4a2cfU, 0xa2e5001aU, 0x005ba2e8U,
     {{{0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x81U, 0xfeU, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x40U, 0x7eU, 0xa1U, 0xfeU, 0U, 0U, 0U, 0U}}}},
    {1361U, 0xda5eda51U, 0xda5f0020U, 0x0032da6aU,
     {{{0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x81U, 0xd3U, 0xd8U, 0xdeU, 0xe0U, 0xf9U, 0U, 0U},
       {0x31U, 0x7eU, 0x81U, 0xfeU, 0U, 0U, 0U, 0U}}}},
}};

bool renderer_bss_contains(std::uint32_t address,
                           std::size_t width) noexcept {
  const std::uint32_t delta = address - kRendererBssBase;
  return delta <= kRendererBssSize - width;
}

bool pre_renderer_state_contains(std::uint32_t address,
                                 std::size_t width) noexcept {
  const std::uint32_t delta = address - kPreRendererStateBase;
  return delta <= kPreRendererStateSize - width;
}

std::uint8_t* pre_renderer_state_pointer(
    std::uint32_t address, std::size_t size) noexcept {
  if (!pre_renderer_state_contains(address, size)) return nullptr;
  return pre_renderer_state_data() + (address - kPreRendererStateBase);
}

void write_pre_renderer_u16(std::uint32_t address,
                            std::uint16_t value) noexcept {
  if (!pre_renderer_state_contains(address, sizeof(value))) return;
  const auto offset = static_cast<std::size_t>(
      address - kPreRendererStateBase);
  std::memcpy(pre_renderer_state_data() + offset, &value, sizeof(value));
}

void write_pre_renderer_u8(std::uint32_t address,
                           std::uint8_t value) noexcept {
  if (!pre_renderer_state_contains(address, sizeof(value))) return;
  pre_renderer_state_data()[static_cast<std::size_t>(
      address - kPreRendererStateBase)] = value;
}

void write_pre_renderer_u32(std::uint32_t address,
                            std::uint32_t value) noexcept {
  if (!pre_renderer_state_contains(address, sizeof(value))) return;
  const auto offset = static_cast<std::size_t>(
      address - kPreRendererStateBase);
  std::memcpy(pre_renderer_state_data() + offset, &value, sizeof(value));
}

std::uint32_t read_renderer_u32(std::uint32_t address) noexcept {
  if (!renderer_bss_contains(address, sizeof(std::uint32_t))) return 0;
  const auto offset = static_cast<std::size_t>(address - kRendererBssBase);
  std::uint32_t value = 0;
  std::memcpy(&value, renderer_bss_data() + offset, sizeof(value));
  return value;
}

std::uint8_t read_renderer_u8(std::uint32_t address) noexcept {
  if (!renderer_bss_contains(address, sizeof(std::uint8_t))) return 0;
  return renderer_bss_data()[static_cast<std::size_t>(
      address - kRendererBssBase)];
}

void write_renderer_u8(std::uint32_t address, std::uint8_t value) noexcept {
  if (!renderer_bss_contains(address, sizeof(value))) return;
  renderer_bss_data()[static_cast<std::size_t>(
      address - kRendererBssBase)] = value;
}

std::uint8_t* renderer_bss_pointer(std::uint32_t address,
                                   std::size_t size) noexcept {
  if (!renderer_bss_contains(address, size)) return nullptr;
  return renderer_bss_data() + (address - kRendererBssBase);
}

bool surface_window_contains(std::uint32_t address,
                             std::size_t width) noexcept {
  const std::uint32_t delta = address - kSurfaceWindowBase;
  return delta <= kSurfaceWindowSize - width;
}

std::uint32_t read_surface_window(std::uint32_t address) noexcept {
  if (!surface_window_contains(address, sizeof(std::uint32_t))) return 0;
  std::uint32_t value = 0;
  const auto offset = static_cast<std::size_t>(address - kSurfaceWindowBase);
  std::memcpy(&value, surface_windows_data() + offset, sizeof(value));
  return value;
}

void write_surface_window(std::uint32_t address,
                          std::uint32_t value) noexcept {
  if (!surface_window_contains(address, sizeof(value))) return;
  const auto offset = static_cast<std::size_t>(address - kSurfaceWindowBase);
  std::memcpy(surface_windows_data() + offset, &value, sizeof(value));
}

std::array<std::uint8_t, 0x10>
palette_bitmask_snapshot() noexcept {
  std::array<std::uint8_t, 0x10> snapshot{};
  const auto offset = static_cast<std::size_t>(
      0x004b78e8U - kRendererBssBase);
  std::memcpy(snapshot.data(), renderer_bss_data() + offset,
              snapshot.size());
  return snapshot;
}

void write_renderer_u32(std::uint32_t address,
                        std::uint32_t value) noexcept {
  if (!renderer_bss_contains(address, sizeof(value))) return;
  const auto offset = static_cast<std::size_t>(address - kRendererBssBase);
  std::memcpy(renderer_bss_data() + offset, &value, sizeof(value));
}

bool clip_bss_contains(std::uint32_t address,
                       std::size_t width) noexcept {
  const std::uint32_t delta = address - kClipBssBase;
  return delta <= kClipBssSize - width;
}

std::uint32_t read_clip_u32(std::uint32_t address) noexcept {
  if (!clip_bss_contains(address, sizeof(std::uint32_t))) return 0;
  const auto offset = static_cast<std::size_t>(address - kClipBssBase);
  std::uint32_t value = 0;
  std::memcpy(&value, clip_bss_data() + offset, sizeof(value));
  return value;
}

void write_clip_u32(std::uint32_t address, std::uint32_t value) noexcept {
  if (!clip_bss_contains(address, sizeof(value))) return;
  const auto offset = static_cast<std::size_t>(address - kClipBssBase);
  std::memcpy(clip_bss_data() + offset, &value, sizeof(value));
}

bool draw_palette_contains(std::uint32_t address,
                           std::size_t width) noexcept {
  const std::uint32_t delta = address - kDrawPaletteBase;
  return delta <= kDrawPaletteSize - width;
}

void write_draw_palette_u32(std::uint32_t address,
                            std::uint32_t value) noexcept {
  if (!draw_palette_contains(address, sizeof(value))) return;
  const auto offset = static_cast<std::size_t>(address - kDrawPaletteBase);
  std::memcpy(draw_palette_data() + offset, &value, sizeof(value));
}

const BuiltInCodePage* find_built_in_code_page(
    std::uint32_t code_page) noexcept {
  const auto found = std::find_if(
      kBuiltInCodePages.begin(), kBuiltInCodePages.end(),
      [code_page](const BuiltInCodePage& entry) {
        return entry.code_page == code_page;
      });
  return found == kBuiltInCodePages.end() ? nullptr : &*found;
}

void mask_code_page_lead_ranges(std::array<char, 0x100>& values,
                                const CPINFO& code_page_info) noexcept {
  for (std::size_t index = 0;
       index + 1 < sizeof(code_page_info.LeadByte) &&
       code_page_info.LeadByte[index] != 0;
       index += 2) {
    const auto first = code_page_info.LeadByte[index];
    const auto last = code_page_info.LeadByte[index + 1];
    if (last == 0) break;
    for (std::uint32_t value = first; value <= last; ++value) {
      values[value] = ' ';
    }
  }
}

/*
void ensure_text_conversion_api_modes() noexcept {
  WCHAR wide_probe[1] = {};
  CHAR narrow_probe[1] = {};
  if (global_ensure_text_conversion_api_modes_slot_2 == 0) {
    WORD character_type = 0;
    if (::GetStringTypeW(CT_CTYPE1, wide_probe, 1, &character_type) != 0) {
      global_ensure_text_conversion_api_modes_slot_2 = 1;
    } else if (::GetStringTypeA(0, CT_CTYPE1, ", 1,
                               &character_type) != 0) {
      global_ensure_text_conversion_api_modes_slot_2 = 2;
    }
  }
  if (global_ensure_text_conversion_api_modes_slot_1 == 0) {
    if (::LCMapStringW(0, LCMAP_LOWERCASE, L\0, 1, nullptr, 0) != 0) {
      global_ensure_text_conversion_api_modes_slot_1 = 1;
    } else if (::LCMapStringA(0, LCMAP_LOWERCASE, ", 1,
                             nullptr, 0) != 0) {
      global_ensure_text_conversion_api_modes_slot_1 = 2;
    }
  }
}
*/
void ensure_text_conversion_api_modes() noexcept {
  WCHAR wide_probe[1] = {};
  CHAR narrow_probe[1] = {};
  auto& string_type_api = text_string_type_api_storage();
  auto& mapping_api = text_mapping_api_storage();
  if (string_type_api == 0) {
    WORD character_type = 0;
    if (::GetStringTypeW(CT_CTYPE1, wide_probe, 1,
                         &character_type) != 0) {
      string_type_api = 1;
    } else if (::GetStringTypeA(0, CT_CTYPE1, narrow_probe, 1,
                               &character_type) != 0) {
      string_type_api = 2;
    }
  }
  if (mapping_api == 0) {
    if (::LCMapStringW(0, LCMAP_LOWERCASE, wide_probe, 1,
                       nullptr, 0) != 0) {
      mapping_api = 1;
    } else if (::LCMapStringA(0, LCMAP_LOWERCASE, narrow_probe, 1,
                             nullptr, 0) != 0) {
      mapping_api = 2;
    }
  }
}

void map_multibyte_case(
    UINT code_page, LCID locale, DWORD flags,
    const std::array<char, 0x100>& source, std::size_t source_length,
    std::array<std::uint8_t, 0x100>& destination) noexcept {
  destination.fill(0);
  if (source_length == 0 || source_length > source.size()) return;
  map_ansi_string_case(
      static_cast<std::uint32_t>(locale), static_cast<std::uint32_t>(flags),
      source.data(), static_cast<std::int32_t>(source_length),
      reinterpret_cast<char*>(destination.data()), 0x100,
      static_cast<std::uint32_t>(code_page), 0U);
}

std::uint32_t advance_address(std::uint32_t base,
                              std::uint32_t index) noexcept {
  return base + index * sizeof(std::uint32_t);
}

}  // namespace

void set_system_parameters_info_entry(
    SystemParametersInfoEntry entry) noexcept {
  system_parameters_info_entry = entry;
}

SystemParametersInfoEntry get_system_parameters_info_entry() noexcept {
  return system_parameters_info_entry;
}

void set_get_system_metrics_entry(GetSystemMetricsEntry entry) noexcept {
  get_system_metrics_entry = entry;
}

GetSystemMetricsEntry get_get_system_metrics_entry() noexcept {
  return get_system_metrics_entry;
}

void set_mci_send_command_entry(MciSendCommandEntry entry) noexcept {
  mci_send_command_entry = entry;
}

MciSendCommandEntry get_mci_send_command_entry() noexcept {
  return mci_send_command_entry;
}

void set_unhook_windows_hook_ex_entry(
    UnhookWindowsHookExEntry entry) noexcept {
  unhook_windows_hook_ex_entry = entry;
}

UnhookWindowsHookExEntry get_unhook_windows_hook_ex_entry() noexcept {
  return unhook_windows_hook_ex_entry;
}

void set_set_active_window_entry(SetActiveWindowEntry entry) noexcept {
  set_active_window_entry = entry;
}

SetActiveWindowEntry get_set_active_window_entry() noexcept {
  return set_active_window_entry;
}

void set_get_window_thread_process_id_entry(
    GetWindowThreadProcessIdEntry entry) noexcept {
  get_window_thread_process_id_entry = entry;
}

GetWindowThreadProcessIdEntry get_get_window_thread_process_id_entry() noexcept {
  return get_window_thread_process_id_entry;
}

void set_set_windows_hook_ex_entry(SetWindowsHookExEntry entry) noexcept {
  set_windows_hook_ex_entry = entry;
}

SetWindowsHookExEntry get_set_windows_hook_ex_entry() noexcept {
  return set_windows_hook_ex_entry;
}

void set_call_next_hook_ex_entry(CallNextHookExEntry entry) noexcept {
  call_next_hook_ex_entry = entry;
}

CallNextHookExEntry get_call_next_hook_ex_entry() noexcept {
  return call_next_hook_ex_entry;
}

void set_set_cursor_entry(SetCursorEntry entry) noexcept {
  set_cursor_entry = entry;
}

SetCursorEntry get_set_cursor_entry() noexcept {
  return set_cursor_entry;
}

void set_message_box_entry(MessageBoxEntry entry) noexcept {
  message_box_entry = entry;
}

MessageBoxEntry get_message_box_entry() noexcept {
  return message_box_entry;
}

void set_avi_mci_device(std::uint16_t device) noexcept {
  avi_mci_device_storage() = device;
}

std::uint16_t avi_mci_device() noexcept {
  return avi_mci_device_storage();
}

void set_avi_completion_flag(std::uint32_t value) noexcept {
  avi_completion_flag_storage_ref() = value;
}

std::uint32_t avi_completion_flag() noexcept {
  return avi_completion_flag_storage_ref();
}

void set_avi_continue_flag(std::uint32_t value) noexcept {
  avi_continue_flag_storage_ref() = value;
}

std::uint32_t avi_continue_flag() noexcept {
  return avi_continue_flag_storage_ref();
}

void set_avi_hook_handle(std::uintptr_t hook) noexcept {
  avi_hook_handle_storage_ref() = hook;
}

std::uintptr_t avi_hook_handle() noexcept {
  return avi_hook_handle_storage_ref();
}

void set_avi_overlay_window(std::uintptr_t window) noexcept {
  avi_overlay_window_storage_ref() = window;
}

std::uintptr_t avi_overlay_window() noexcept {
  return avi_overlay_window_storage_ref();
}

void set_set_window_position_entry(
    SetWindowPositionEntry entry) noexcept {
  set_window_position_entry = entry;
}

SetWindowPositionEntry get_set_window_position_entry() noexcept {
  return set_window_position_entry;
}

void set_get_client_rectangle_entry(
    GetWindowRectangleEntry entry) noexcept {
  get_client_rectangle_entry = entry;
}

GetWindowRectangleEntry get_get_client_rectangle_entry() noexcept {
  return get_client_rectangle_entry;
}

void set_window_geometry_rectangle_entry(
    GetWindowRectangleEntry entry) noexcept {
  get_window_rectangle_entry = entry;
}

GetWindowRectangleEntry get_window_geometry_rectangle_entry() noexcept {
  return get_window_rectangle_entry;
}

void set_move_window_entry(MoveWindowEntry entry) noexcept {
  move_window_entry = entry;
}

MoveWindowEntry get_move_window_entry() noexcept {
  return move_window_entry;
}

void set_rebuild_renderer_surfaces_entry(
    RebuildRendererSurfacesEntry entry) noexcept {
  rebuild_renderer_surfaces_entry = entry;
}

RebuildRendererSurfacesEntry get_rebuild_renderer_surfaces_entry() noexcept {
  return rebuild_renderer_surfaces_entry;
}

void set_create_renderer_surface_entry(
    CreateRendererSurfaceEntry entry) noexcept {
  create_renderer_surface_entry = entry;
}

CreateRendererSurfaceEntry get_create_renderer_surface_entry() noexcept {
  return create_renderer_surface_entry;
}

void set_initialize_surface_palette_entry(
    InitializeSurfacePaletteEntry entry) noexcept {
  initialize_surface_palette_entry = entry;
}

InitializeSurfacePaletteEntry get_initialize_surface_palette_entry() noexcept {
  return initialize_surface_palette_entry;
}

void set_resize_selected_surface_entry(
    ResizeSelectedSurfaceEntry entry) noexcept {
  resize_selected_surface_entry = entry;
}

ResizeSelectedSurfaceEntry get_resize_selected_surface_entry() noexcept {
  return resize_selected_surface_entry;
}

void set_resize_game_window_entry(ResizeGameWindowEntry entry) noexcept {
  resize_game_window_entry = entry;
}

ResizeGameWindowEntry get_resize_game_window_entry() noexcept {
  return resize_game_window_entry;
}

void set_select_surface_draw_base_entry(
    SelectSurfaceDrawBaseEntry entry) noexcept {
  select_surface_draw_base_entry = entry;
}

SelectSurfaceDrawBaseEntry get_select_surface_draw_base_entry() noexcept {
  return select_surface_draw_base_entry;
}

std::uint32_t write_global_main_slot_1(std::uint32_t value) noexcept {
  window_procedure_storage() = static_cast<std::uintptr_t>(value);
  return value;
}

void set_window_callback_run_slot_1(std::uintptr_t callback) noexcept {
  window_callback_storage() = callback;
}

std::uintptr_t window_callback_game_globals_slot_1() noexcept {
  return window_callback_storage();
}

void set_window_callback_run_slot_2(std::uintptr_t callback) noexcept {
  window_procedure_storage() = callback;
}

std::uintptr_t window_callback_game_globals_slot_2() noexcept {
  return window_procedure_storage();
}

std::uint32_t clear_global_main() noexcept {
  clear_global_storage() = 0;
  return 0;
}

std::uint32_t write_global_main_slot_2(std::uint32_t value) noexcept {
  random_state_storage() = value;
  return value;
}

std::uint32_t exchange_global(std::uint32_t value) noexcept {
  auto& state = exchange_global_storage();
  const std::uint32_t previous = state;
  state = value;
  return previous;
}

std::uint32_t retry_heap_allocation(std::uint32_t size) noexcept {
  const std::uint32_t state = exchange_global_storage();
  if (state == 0) return 0;
  using Callback = int(__cdecl*)(std::uint32_t);
  const auto callback = reinterpret_cast<Callback>(
      static_cast<std::uintptr_t>(state));
  return callback(size) != 0 ? 1U : 0U;
}

std::uint32_t next_random() noexcept {
  auto& state = random_state_storage();
  state = state * 0x41c64e6dU + 0x3039U;
  return (state & 0x7fff0000U) >> 16U;
}

std::uint32_t random_modulo(std::uint32_t limit) noexcept {
  if (limit <= 1U) return 0;
  return next_random() % limit;
}

std::uint8_t random_less_than(std::uint32_t threshold) noexcept {
  return random_modulo(100) < threshold ? 1U : 0U;
}

void clear_initialization_globals() noexcept {
  clear_initialization_one_storage() = 0;
  clear_initialization_two_storage() = 0;
  selected_status_object_count_storage() = 0;
}

std::uint16_t selected_status_object_count() noexcept {
  return selected_status_object_count_storage();
}

void set_selected_status_object_count(std::uint16_t count) noexcept {
  selected_status_object_count_storage() = count;
}

void set_status_action_mask(std::uint32_t mask) noexcept {
  action_slot_mask_storage() = mask;
}

std::uint8_t scene_status_mode() noexcept {
  return scene_status_mode_storage();
}

void set_scene_status_mode(std::uint8_t value) noexcept {
  scene_status_mode_storage() = value;
}

void clear_global_initialize_eight_records() noexcept {
  transition_state_storage() = 0;
}

void clear_global_game_globals_slot_1() noexcept {
  auto* const state = native_image_is_mapped()
                          ? reinterpret_cast<std::uint32_t*>(
                                kNativeResourceModeState)
                          : &global_clear_global_slot_2;
  *state = 0;
}

void clear_global_game_globals_slot_2() noexcept {
  auto* const state = native_image_is_mapped()
                          ? reinterpret_cast<std::uint32_t*>(
                                kNativePaletteHolder)
                          : &global_clear_global_slot_3;
  *state = 0;
}

void clear_global_game_globals_slot_3() noexcept {
  *fixed_owned_handle() = 0;
}

std::uint32_t* fixed_owned_handle() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint32_t*>(kNativeFixedOwnedHandle);
  }
  return &global_clear_global_slot_4;
}

std::uint16_t read_global_pulse_status_mask() noexcept {
  std::uint16_t value = 0;
  std::memcpy(&value, configuration_storage().data(), sizeof(value));
  return value;
}

void write_global_set_status_flag_write_and_restore(std::uint16_t value) noexcept {
  std::memcpy(configuration_storage().data(), &value, sizeof(value));
}

std::uint8_t* global_state() noexcept {
  return configuration_storage().data();
}

std::uint16_t read_global_word() noexcept {
  std::uint16_t value = 0;
  std::memcpy(&value, configuration_storage().data() + 2,
              sizeof(value));
  return value;
}

void write_global_word(std::uint16_t value) noexcept {
  std::memcpy(configuration_storage().data() + 2, &value,
              sizeof(value));
}

void initialize_global_pair() noexcept {
  auto& state = fixed_sound_storage();
  state[0] = 0xffffffffU;
  state[1] = 0;
}

std::uint32_t* fixed_global_sound_state() noexcept {
  return fixed_sound_storage().data();
}

namespace {

void clear_fixed_container_state_byte(
    std::uintptr_t native_address, std::uint8_t& fallback) noexcept {
  if (native_image_is_mapped()) {
    *reinterpret_cast<std::uint8_t*>(native_address + 0x10U) = 0;
  } else {
    fallback = 0;
  }
}

}  // namespace

void clear_global_byte_initialize_global_slot_1() noexcept {
  clear_fixed_container_state_byte(
      kNativeMapContainer, global_global_state_snapshot_slot_1);
}
void clear_global_byte_initialize_global_slot_2() noexcept {
  clear_fixed_container_state_byte(
      kNativeUnitSpriteContainer, global_global_state_snapshot_slot_2);
}
void clear_global_byte_initialize_global_slot_3() noexcept {
  clear_fixed_container_state_byte(
      kNativeUnitTileContainer, global_global_state_snapshot_slot_3);
}
void clear_global_byte_initialize_global_slot_4() noexcept {
  clear_fixed_container_state_byte(
      kNativeActionBlockContainer, global_global_state_snapshot_slot_4);
}
void clear_global_byte_initialize_global_slot_5() noexcept {
  clear_fixed_container_state_byte(
      kNativeGridContainer, global_global_state_snapshot_slot_5);
}
void clear_global_byte_initialize_global_slot_6() noexcept {
  clear_fixed_container_state_byte(
      kNativeImageContainer, global_global_state_snapshot_slot_6);
}
void clear_global_byte_initialize_global_slot_7() noexcept {
  clear_fixed_container_state_byte(
      kNativeStreamContainer, global_global_state_snapshot_slot_7);
}
void clear_global_byte_initialize_global_slot_8() noexcept {
  clear_fixed_container_state_byte(
      kNativeTextureContainer, global_global_state_snapshot_slot_8);
}
void clear_global_byte_initialize_global_slot_9() noexcept {
  clear_fixed_container_state_byte(
      kNativePrimaryBuffer, global_global_state_snapshot_slot_9);
}
void clear_global_byte_initialize_global_slot_10() noexcept {
  clear_fixed_container_state_byte(
      kNativePanelBuffer, global_global_state_snapshot_slot_10);
}

std::uint32_t consume_global() noexcept {
  auto& state = consumed_state_storage();
  const bool was_set = state != 0;
  state = 0;
  return was_set ? 1U : 0U;
}

void set_main_window_start_state(std::uint32_t value) noexcept {
  consumed_state_storage() = value;
}

std::uint32_t match_one_and_global_word(
    void* object, std::uint32_t expected_one,
    std::uint32_t expected_word) noexcept {
  if (expected_word != avi_mci_device_storage() || expected_one != 1U) return 0U;
  auto* const field = static_cast<std::uint8_t*>(object) + 0x14;
  field[0] = 0;
  field[1] = 0;
  field[2] = 0;
  field[3] = 0;
  return 1U;
}

std::uint32_t sound_state_is_initialized() noexcept {
  return avi_mci_device_storage() != 0xffffU ? 1U : 0U;
}

void clear_global_bit(std::uint32_t bit) noexcept {
  const auto word = static_cast<std::uint16_t>(bit);
  if (word < 0x20U) {
    action_slot_mask_storage() &= ~(1U << (word & 0x1fU));
  }
}

std::uint16_t allocate_first_clear_bit() noexcept {
  auto& state = action_slot_mask_storage();
  std::uint32_t bit = 1U;
  std::uint32_t index = 0;
  while (index < 32U && (state & bit) != 0U) {
    ++index;
    bit <<= 1U;
  }
  if (index == 32U) return 0xffffU;
  state |= bit;
  return static_cast<std::uint16_t>(index);
}

void initialize_triangle_table() noexcept {
  std::uint16_t row_start = 0;
  std::uint16_t step = 2;
  std::uint16_t delta = 0;
  for (std::uint32_t row = 0; row < 100U; ++row) {
    auto current = row_start;
    for (std::uint32_t column = 0; column < 100U; ++column) {
      global_triangle_table[row * 100U + column] =
          std::bit_cast<std::int16_t>(current);
      ++delta;
      current = static_cast<std::uint16_t>(current + delta);
    }
    row_start = static_cast<std::uint16_t>(row_start + step);
    delta = static_cast<std::uint16_t>(step - 1U);
    ++step;
  }
}

const TriangleTable& triangle_table_snapshot() noexcept {
  return global_triangle_table;
}

std::uint16_t triangle_table_value(std::size_t index) noexcept {
  return index < global_triangle_table.size()
             ? static_cast<std::uint16_t>(global_triangle_table[index])
             : 0U;
}

void set_triangle_table_value(std::size_t index,
                                     std::uint16_t value) noexcept {
  if (index < global_triangle_table.size()) {
    global_triangle_table[index] = static_cast<std::int16_t>(value);
  }
}

void write_global_byte_set_startup_mode_slot_1(std::uint8_t value) noexcept {
  if (native_image_is_mapped()) {
    *reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(0x004AC63CU)) = value;
  } else {
    global_write_global_byte_slot_1 = value;
  }
}

std::uint8_t read_global_byte_render_status_in_mode_two() noexcept {
  return native_image_is_mapped()
      ? *reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(0x004AC63CU))
      : global_write_global_byte_slot_1;
}

void write_global_byte_set_startup_mode_slot_2(std::uint8_t value) noexcept {
  if (native_image_is_mapped()) {
    *reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(0x004AC63DU)) = value;
  } else {
    global_write_global_byte_slot_2 = value;
  }
}

std::uint8_t read_global_byte_default_read_selector() noexcept {
  return native_image_is_mapped()
      ? *reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(0x004AC63DU))
      : global_write_global_byte_slot_2;
}

std::uint8_t global_palette_stretch_enabled() noexcept {
  return palette_stretch_storage();
}

std::int32_t resolve_code_page(std::int32_t requested) noexcept {
  auto& resolve_flag = resolve_code_page_storage();
  resolve_flag = 0;
  if (requested == -2) {
    resolve_flag = 1;
    return static_cast<std::int32_t>(::GetOEMCP());
  }
  if (requested == -3) {
    resolve_flag = 1;
    return static_cast<std::int32_t>(::GetACP());
  }
  if (requested == -4) {
    resolve_flag = 1;
    return static_cast<std::int32_t>(map_code_page_storage());
  }
  return requested;
}

std::uint32_t initialize_code_page(
    std::int32_t requested) noexcept {
  const std::uint32_t code_page = static_cast<std::uint32_t>(
      resolve_code_page(requested));
  auto& active_code_page = code_page_storage();
  auto& wide_encoding = wide_encoding_storage();
  auto& locale = locale_storage();
  auto& lead_one = lead_byte_one_storage();
  auto& lead_two = lead_byte_two_storage();
  auto& lead_three = lead_byte_three_storage();
  if (code_page == active_code_page) return 0;
  if (code_page == 0) {
    clear_text_conversion_state();
    rebuild_text_conversion_tables();
    return 0;
  }

  if (const BuiltInCodePage* const built_in =
          find_built_in_code_page(code_page);
      built_in != nullptr) {
    clear_text_conversion_state();
    constexpr std::array<std::uint8_t, 4> kCategoryBits{
        1U, 2U, 4U, 8U};
    for (std::size_t group = 0; group < built_in->ranges.size(); ++group) {
      const auto& ranges = built_in->ranges[group];
      for (std::size_t index = 0;
           index + 1 < ranges.size() && ranges[index] != 0;
           index += 2) {
        const std::uint32_t first = ranges[index];
        const std::uint32_t last = ranges[index + 1];
        if (last == 0 || first > last) continue;
        for (std::uint32_t value = first; value <= last; ++value) {
          text_conversion_data()[value + 1U] |= kCategoryBits[group];
        }
      }
    }
    wide_encoding = 1;
    active_code_page = code_page;
    locale = map_code_page_to_windows_codepage(code_page);
    lead_one = built_in->field_4;
    lead_two = built_in->field_8;
    lead_three = built_in->field_12;
    rebuild_text_conversion_tables();
    return 0;
  }

  CPINFO code_page_info{};
  if (::GetCPInfo(code_page, &code_page_info) == 0) {
    if (resolve_code_page_storage() == 0) return 0xffffffffU;
    clear_text_conversion_state();
    rebuild_text_conversion_tables();
    return 0;
  }

  clear_text_conversion_state();
  locale = 0;
  if (code_page_info.MaxCharSize < 2) {
    wide_encoding = 0;
    active_code_page = code_page;
  } else {
    active_code_page = code_page;
    for (std::size_t index = 0;
         index + 1 < sizeof(code_page_info.LeadByte) &&
         code_page_info.LeadByte[index] != 0;
         index += 2) {
      const std::uint32_t first = code_page_info.LeadByte[index];
      const std::uint32_t last = code_page_info.LeadByte[index + 1];
      if (last == 0) break;
      for (std::uint32_t value = first; value <= last; ++value) {
        text_conversion_data()[value + 1U] |= 4U;
      }
    }
    for (std::uint32_t value = 1; value < 0xffU; ++value) {
      text_conversion_data()[value + 1U] |= 8U;
    }
    locale = map_code_page_to_windows_codepage(code_page);
    wide_encoding = 1;
  }
  lead_one = 0;
  lead_two = 0;
  lead_three = 0;
  rebuild_text_conversion_tables();
  return 0;
}

void initialize_default_code_page() noexcept {
  initialize_code_page(-3);
}

void rebuild_text_conversion_tables() noexcept {
  CPINFO code_page_info{};
  const std::uint32_t active_code_page = code_page_storage();
  if (::GetCPInfo(active_code_page, &code_page_info) == 0) {
    for (std::uint32_t value = 0; value < 0x100U; ++value) {
      if (value >= 0x41U && value <= 0x5aU) {
        text_conversion_data()[value + 1U] |= 0x10U;
        text_case_mapping_data()[value] =
            static_cast<std::uint8_t>(value + 0x20U);
      } else if (value >= 0x61U && value <= 0x7aU) {
        text_conversion_data()[value + 1U] |= 0x20U;
        text_case_mapping_data()[value] =
            static_cast<std::uint8_t>(value - 0x20U);
      } else {
        text_case_mapping_data()[value] = 0;
      }
    }
    return;
  }

  ensure_text_conversion_api_modes();
  std::array<char, 0x100> source{};
  for (std::uint32_t value = 0; value < 0x100U; ++value) {
    source[value] = static_cast<char>(value);
  }
  source[0] = ' ';
  mask_code_page_lead_ranges(source, code_page_info);

  std::array<WORD, 0x100> character_types{};
  std::size_t character_count = 0;
  const std::uint32_t locale_value = locale_storage();
  if (text_string_type_api_storage() == 2) {
    const LCID locale = locale_value == 0 ? global_rebuild_text_conversion_tables
                                           : locale_value;
    if (::GetStringTypeA(locale, CT_CTYPE1, source.data(),
                         static_cast<int>(source.size()),
                         character_types.data()) != 0) {
      character_count = source.size();
    }
  } else if (text_string_type_api_storage() == 1) {
    const UINT conversion_code_page = active_code_page == 0
        ? map_code_page_storage()
        : active_code_page;
    const int wide_count = ::MultiByteToWideChar(
        conversion_code_page, 1, source.data(),
        static_cast<int>(source.size()),
        nullptr, 0);
    if (wide_count > 0 && static_cast<std::size_t>(wide_count) <= 0x100U) {
      std::array<wchar_t, 0x100> wide{};
      if (::MultiByteToWideChar(conversion_code_page, 1, source.data(),
                                static_cast<int>(source.size()),
                                wide.data(), wide_count) == wide_count) {
        if (::GetStringTypeW(CT_CTYPE1, wide.data(), wide_count,
                             character_types.data()) != 0) {
          character_count = static_cast<std::size_t>(wide_count);
        }
      }
    }
  }

  std::array<std::uint8_t, 0x100> lowercase{};
  std::array<std::uint8_t, 0x100> uppercase{};
  const LCID locale = static_cast<LCID>(locale_value);
  map_multibyte_case(
      active_code_page, locale, LCMAP_LOWERCASE, source, source.size(),
      lowercase);
  map_multibyte_case(
      active_code_page, locale, LCMAP_UPPERCASE, source, source.size(),
      uppercase);

  for (std::size_t value = 0; value < source.size(); ++value) {
    const WORD character_type =
        value < character_count ? character_types[value] : 0;
    if ((character_type & C1_UPPER) != 0) {
      text_conversion_data()[value + 1U] |= 0x10U;
      text_case_mapping_data()[value] = lowercase[value];
    } else if ((character_type & C1_LOWER) != 0) {
      text_conversion_data()[value + 1U] |= 0x20U;
      text_case_mapping_data()[value] = uppercase[value];
    } else {
      text_case_mapping_data()[value] = 0;
    }
  }
}

bool configuration_byte_is_three() noexcept {
  return read_global_byte_render_status_in_mode_two() == 3;
}

std::uint32_t coordinate_within_global_limits(
    const std::uint8_t* coordinate) noexcept {
  return coordinate[0] < coordinate_width_storage() &&
         coordinate[1] < coordinate_height_storage()
             ? 1U
             : 0U;
}

void read_selected_surface_dimensions(
    std::uint32_t* width, std::uint32_t* height) noexcept {
  const std::uint32_t width_index = selected_surface_index();
  *width = read_renderer_u32(
      advance_address(0x004b9220U, width_index));

  // The native function reloads the index before reading the second parallel
  // array. Keep both loads instead of assuming the global cannot change.
  const std::uint32_t height_index = selected_surface_index();
  *height = read_renderer_u32(
      advance_address(0x004b9ae0U, height_index));
}

std::uint32_t register_renderer_surface(
    void* window, std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  const std::uint32_t index = renderer_surface_count();
  selected_surface_index() = index;
  write_renderer_u32(advance_address(0x004b9220U, index), 0xffffffffU);
  write_surface_window(
      advance_address(0x004bbe80U, index),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window)));
  resize_selected_surface_entry(width, height);
  resize_game_window_entry(width, height, flags != 0U ? 1U : 0x8000U);
  const std::uint32_t result = renderer_surface_count();
  ++renderer_surface_count();
  return result;
}

std::uint32_t rebuild_renderer_surfaces() noexcept {
  if (read_renderer_u32(0x004b9948U) != 0U) return 0U;

  const std::uint32_t count = renderer_surface_count();
  if (std::bit_cast<std::int32_t>(count) > 0) {
    for (std::uint32_t index = 0; index < count; ++index) {
      const std::uint32_t width = read_renderer_u32(
          advance_address(0x004b9220U, index));
      const std::uint32_t height = read_renderer_u32(
          advance_address(0x004b9ae0U, index));
      write_renderer_u32(advance_address(0x004b78f8U, index), 0U);
      void* const surface = create_renderer_surface_entry(
          index, std::bit_cast<std::int32_t>(width),
          std::bit_cast<std::int32_t>(height));
      write_renderer_u32(
          advance_address(0x004b9948U, index),
          static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(surface)));
      if (surface == nullptr) return 0xffffffffU;
      select_object(surface, reinterpret_cast<void*>(static_cast<std::uintptr_t>(
                                read_renderer_u32(advance_address(
                                    0x004b7750U, index)))));
    }
  }

  std::array<std::uint8_t, 24> bitmap{};
  const auto bits = get_object_bits(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          read_renderer_u32(0x004b7750U))), bitmap.data());
  write_renderer_u32(
      0x004ba21cU,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(bits)));
  initialize_surface_palette_entry();

  if (std::bit_cast<std::int32_t>(count) > 0) {
    auto* colors = renderer_bss_pointer(0x004b9548U, 0x400);
    for (std::uint32_t index = 0; index < count; ++index) {
      set_dib_color_table(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(
              read_renderer_u32(advance_address(0x004b9948U, index)))),
          0U, 256U, colors);
    }
  }

  static constexpr char kFontFace[] = "\xCB\xCE\xCC\xE5";
  void* const font = get_create_font_entry()(
      -0x10, 8, 0, 0, 0, 0, 0, 0, 0x86, 0, 0, 0, 0, kFontFace);
  write_renderer_u32(0x004b9e04U,
                     static_cast<std::uint32_t>(
                         reinterpret_cast<std::uintptr_t>(font)));
  write_pre_renderer_u32(0x004b7580U, 0x28U);
  write_pre_renderer_u32(0x004b7584U, 0x20U);
  write_pre_renderer_u32(0x004b7588U, 0x10U);
  write_pre_renderer_u16(0x004b758cU, 1U);
  write_pre_renderer_u16(0x004b758eU, 1U);
  write_pre_renderer_u32(0x004b7590U, 0U);
  write_pre_renderer_u32(0x004b7594U, 0U);
  write_pre_renderer_u32(0x004b7598U, 0U);
  write_pre_renderer_u32(0x004b759cU, 0U);
  write_pre_renderer_u32(0x004b75a0U, 0U);
  write_pre_renderer_u32(0x004b75a4U, 0U);
  write_pre_renderer_u8(0x004b75a8U, 0U);
  write_pre_renderer_u8(0x004b75a9U, 0U);
  write_pre_renderer_u8(0x004b75aaU, 0U);
  write_pre_renderer_u8(0x004b75acU, 0xffU);
  write_pre_renderer_u8(0x004b75adU, 0xffU);
  write_pre_renderer_u8(0x004b75aeU, 0xffU);

  std::array<std::uint8_t, 0x40> initial_bitmap{};
  auto* bitmap_info = pre_renderer_state_pointer(0x004b7580U, 0x28U);
  const std::uint32_t window_value = read_surface_window(0x004bbe80U);
  void* const window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(window_value));
  void* const screen_dc = get_device_context(window);
  void* const main_dc =
      get_create_compatible_device_context_entry()(screen_dc);
  write_renderer_u32(
      0x004b78e0U,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(main_dc)));
  void* const main_bitmap = get_create_dib_bitmap_entry()(
      screen_dc, bitmap_info, 4U, initial_bitmap.data(), bitmap_info, 0U);
  write_renderer_u32(
      0x004b9e00U,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(main_bitmap)));
  write_renderer_u32(
      0x004b7a88U,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          select_object(main_dc, main_bitmap))));
  write_renderer_u32(
      0x004ba3bcU,
      static_cast<std::uint32_t>(set_map_mode(main_dc, 1)));
  write_renderer_u32(
      0x004ba218U,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          select_object(main_dc, font))));
  get_get_text_metrics_entry()(main_dc, text_metrics_data());
  release_device_context(window, screen_dc);

  std::array<std::uint8_t, 0x94> version{};
  const std::uint32_t version_size = 0x94U;
  std::memcpy(version.data(), &version_size, sizeof(version_size));
  get_get_version_ex_entry()(version.data());
  std::uint32_t platform = 0;
  std::memcpy(&platform, version.data() + 16U, sizeof(platform));
  write_renderer_u32(0x004b7db0U, platform == 1U ? 1U : 0U);
  selected_surface_index() = 0U;
  return 0U;
}

std::uint32_t resize_selected_surface(
    std::int32_t width, std::int32_t height) noexcept {
  // The native function samples the selected index once, then uses that saved
  // index for both dimension writes. It reloads the global only after a
  // successful rebuild before restoring the selected draw base.
  const std::uint32_t saved_index = selected_surface_index();
  const std::uint32_t width_address =
      advance_address(0x004b9220U, saved_index);
  const std::uint32_t old_width = read_renderer_u32(width_address);
  write_renderer_u32(width_address, static_cast<std::uint32_t>(width));
  write_renderer_u32(advance_address(0x004b9ae0U, saved_index),
                     static_cast<std::uint32_t>(height));

  if (old_width == 0xffffffffU) return 1U;

  destroy_renderer_surfaces();
  if (rebuild_renderer_surfaces_entry == nullptr) return 0U;
  if (rebuild_renderer_surfaces_entry() != 0U) return 0U;

  const std::uint32_t selected_index = selected_surface_index();
  if (selected_index != 0U) {
    select_surface_draw_base(
        std::bit_cast<std::int32_t>(selected_index));
  }
  return 1U;
}

void* create_renderer_surface(
    std::uint32_t index, std::int32_t width, std::int32_t height) noexcept {
  alignas(std::uint32_t) std::array<std::uint8_t, 0x430> bitmap_info;
  if (initialize_bitmap_info(bitmap_info.data()) == 0U) {
    return nullptr;
  }

  auto* header = reinterpret_cast<std::uint32_t*>(bitmap_info.data());
  const auto orientation = std::bit_cast<std::int32_t>(header[2]);
  const auto offset = advance_address(0x004b8a48U, index);
  if (orientation < 0) {
    write_renderer_u32(offset, 0xffffffffU);
    write_renderer_u32(advance_address(0x004ba570U, index),
                       static_cast<std::uint32_t>(width));
  } else {
    write_renderer_u32(offset, 1U);
    write_renderer_u32(advance_address(0x004ba570U, index),
                       0U - static_cast<std::uint32_t>(width));
  }

  header[1] = static_cast<std::uint32_t>(width);
  header[2] = (static_cast<std::uint32_t>(height) + 0x10U) *
              static_cast<std::uint32_t>(orientation);

  void* const device_context = create_compatible_device_context();
  if (device_context == nullptr) return nullptr;

  void* bits = nullptr;
  void* const bitmap = create_dib_section(
      device_context, bitmap_info.data(), &bits);
  if (bitmap == nullptr) {
    delete_device_context(device_context);
    return nullptr;
  }

  void* const retained = select_object(device_context, bitmap);
  write_renderer_u32(advance_address(0x004b78f8U, index),
                     static_cast<std::uint32_t>(
                         reinterpret_cast<std::uintptr_t>(retained)));
  write_renderer_u32(advance_address(0x004b7750U, index),
                     static_cast<std::uint32_t>(
                         reinterpret_cast<std::uintptr_t>(bitmap)));
  return device_context;
}

void set_selected_surface_mode(std::uint32_t value) noexcept {
  const std::uint32_t index = selected_surface_index();
  write_renderer_u32(advance_address(0x004b88b8U, index), value);

  const std::int32_t signed_value = std::bit_cast<std::int32_t>(value);
  if (signed_value <= 3) {
    // x86 masks the CL shift count to five bits. The recovered instruction is
    // SAR on the positive constant 0x0f, after a 32-bit subtraction.
    const std::uint32_t shift_count = (3U - value) & 0x1fU;
    const std::uint32_t mask = 0x0fU >> shift_count;
    write_renderer_u32(advance_address(0x004b8278U, index), mask);
  }
}

void configure_selected_primary_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  const std::uint32_t index = selected_surface_index();
  write_renderer_u32(advance_address(0x004ba3e0U, index), state);
  if (std::bit_cast<std::int32_t>(
          read_renderer_u32(advance_address(0x004b88b8U, index))) <= 3) {
    color = (color & 0x0fU) + 0x10U;
    tail_color = (tail_color & 0x0fU) + 0x10U;
  }
  write_renderer_u32(advance_address(0x004b9c70U, index), color);
  write_renderer_u32(advance_address(0x004b93b8U, index), tail_color);
}

void configure_selected_secondary_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  const std::uint32_t index = selected_surface_index();
  write_renderer_u32(advance_address(0x004b75c0U, index), state);
  if (std::bit_cast<std::int32_t>(
          read_renderer_u32(advance_address(0x004b88b8U, index))) <= 3) {
    color = (color & 0x0fU) + 0x10U;
    tail_color = (tail_color & 0x0fU) + 0x10U;
  }
  write_renderer_u32(advance_address(0x004b80e8U, index), color);
  write_renderer_u32(advance_address(0x004b8408U, index), tail_color);
}

void calculate_selected_surface_clip(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height) noexcept {
  const std::uint32_t index = selected_surface_index();
  const std::uint32_t x_offset = read_renderer_u32(
      0x004b8598U + index * 2U * sizeof(std::uint32_t));
  const std::uint32_t y_offset = read_renderer_u32(
      0x004b859cU + index * 2U * sizeof(std::uint32_t));

  const std::uint32_t left = static_cast<std::uint32_t>(x) + x_offset;
  write_clip_u32(advance_address(0x004bd120U, index * 4U),
                 std::bit_cast<std::int32_t>(left) < 0 ? 0U : left);

  const std::uint32_t right = x_offset + static_cast<std::uint32_t>(width);
  const std::uint32_t right_bound =
      read_renderer_u32(advance_address(0x004b9220U, index)) - 1U;
  write_clip_u32(advance_address(0x004bd128U, index * 4U),
                 std::bit_cast<std::int32_t>(right) <
                         std::bit_cast<std::int32_t>(right_bound)
                     ? right
                     : right_bound);

  const std::uint32_t top = static_cast<std::uint32_t>(y) + y_offset;
  write_clip_u32(advance_address(0x004bd124U, index * 4U),
                 std::bit_cast<std::int32_t>(top) < 0 ? 0U : top);

  const std::uint32_t bottom = y_offset + static_cast<std::uint32_t>(height);
  const std::uint32_t bottom_bound =
      read_renderer_u32(advance_address(0x004b9ae0U, index)) - 1U;
  write_clip_u32(advance_address(0x004bd12cU, index * 4U),
                 std::bit_cast<std::int32_t>(bottom) <
                         std::bit_cast<std::int32_t>(bottom_bound)
                     ? bottom
                     : bottom_bound);
}

std::uint32_t selected_surface_pixel_address(
    std::uint32_t offset, std::uint32_t y) noexcept {
  const std::uint32_t index = selected_surface_index();
  if (std::bit_cast<std::int32_t>(
          read_renderer_u32(advance_address(0x004b8a48U, index))) >= 0) {
    y = read_renderer_u32(advance_address(0x004b9ae0U, index)) - y + 15U;
  }
  const std::uint32_t width =
      read_renderer_u32(advance_address(0x004b9220U, index));
  const std::uint32_t draw_base = read_renderer_u32(0x004ba21cU);
  return width * y + offset + draw_base;
}

void plot_surface_pixel(std::int32_t x, std::int32_t y) noexcept {
  const std::uint32_t index = selected_surface_index();
  const auto offset_x = read_renderer_u32(
      advance_address(0x004b8598U, index * 2U));
  const auto offset_y = read_renderer_u32(
      advance_address(0x004b859cU, index * 2U));
  const auto pixel_x = std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(x) + offset_x);
  const auto pixel_y = std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(y) + offset_y);

  const auto clip_left = std::bit_cast<std::int32_t>(read_clip_u32(
      advance_address(0x004bd120U, index * 4U)));
  const auto clip_top = std::bit_cast<std::int32_t>(read_clip_u32(
      advance_address(0x004bd124U, index * 4U)));
  const auto clip_right = std::bit_cast<std::int32_t>(read_clip_u32(
      advance_address(0x004bd128U, index * 4U)));
  const auto clip_bottom = std::bit_cast<std::int32_t>(read_clip_u32(
      advance_address(0x004bd12cU, index * 4U)));
  if (pixel_x < clip_left || pixel_x > clip_right ||
      pixel_y < clip_top || pixel_y > clip_bottom) {
    return;
  }

  auto* pixel = reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      selected_surface_pixel_address(
          std::bit_cast<std::uint32_t>(pixel_x),
          std::bit_cast<std::uint32_t>(pixel_y))));
  const auto state = read_renderer_u32(
      advance_address(0x004ba3e0U, index));
  const auto mode = read_renderer_u32(
      advance_address(0x004b88b8U, index));
  const auto primary = read_renderer_u8(
      advance_address(0x004b9c70U, index));
  const auto tail = read_renderer_u8(
      advance_address(0x004b93b8U, index));

  if (state == 0U || state == 4U) {
    *pixel = primary;
  } else if (state == 1U) {
    *pixel ^= primary;
    if (mode != 7U) *pixel = static_cast<std::uint8_t>((*pixel & 0x0fU) | 0x10U);
  } else if (state == 2U) {
    *pixel &= primary;
  } else if (state == 3U) {
    *pixel |= primary;
  } else if (state == 5U) {
    *pixel = tail;
  }

  add_surface_dirty_rectangle(pixel_x, pixel_y, 1, 1);
}

void draw_surface_horizontal_line(
    std::int32_t x, std::int32_t y, std::int32_t end_x) noexcept {
  const std::uint32_t index = selected_surface_index();
  auto* pixel = reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      selected_surface_pixel_address(
          std::bit_cast<std::uint32_t>(x),
          std::bit_cast<std::uint32_t>(y))));
  const auto state = read_renderer_u32(
      advance_address(0x004ba3e0U, index));
  if (state != 0U && state != 1U && state != 2U && state != 3U &&
      state != 4U && state != 5U) {
    return;
  }

  const auto span = std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(end_x) - static_cast<std::uint32_t>(x));
  if (span < 0) return;
  const auto mode = read_renderer_u32(
      advance_address(0x004b88b8U, index));
  for (std::uint32_t counter = 0;
       static_cast<std::int32_t>(counter) <= span; ++counter) {
    const auto pattern = read_renderer_u8(0x004b78e8U + (counter & 0x0fU));
    if (state == 0U || state == 5U) {
      pixel[counter] = pattern;
    } else if (state == 1U) {
      pixel[counter] ^= pattern;
      if (mode != 7U) {
        pixel[counter] = static_cast<std::uint8_t>(
            (pixel[counter] & 0x0fU) | 0x10U);
      }
    } else if (state == 2U) {
      pixel[counter] &= pattern;
    } else if (state == 3U) {
      pixel[counter] |= pattern;
    } else if (pattern != 0U) {
      pixel[counter] = pattern;
    }
  }
}

void draw_surface_vertical_line(
    std::int32_t x, std::int32_t y, std::int32_t end_y) noexcept {
  const std::uint32_t index = selected_surface_index();
  auto* pixel = reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      selected_surface_pixel_address(
          std::bit_cast<std::uint32_t>(x),
          std::bit_cast<std::uint32_t>(y))));
  const auto state = read_renderer_u32(
      advance_address(0x004ba3e0U, index));
  if (state != 0U && state != 1U && state != 2U && state != 3U &&
      state != 4U && state != 5U) {
    return;
  }

  const auto span = std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(end_y) - static_cast<std::uint32_t>(y));
  if (span < 0) return;
  const auto mode = read_renderer_u32(
      advance_address(0x004b88b8U, index));
  const auto stride = read_renderer_u32(
      advance_address(0x004ba570U, index));
  for (std::uint32_t counter = 0;
       static_cast<std::int32_t>(counter) <= span; ++counter) {
    const auto pattern = read_renderer_u8(0x004b78e8U + (counter & 0x0fU));
    if (state == 0U || state == 5U) {
      *pixel = pattern;
    } else if (state == 1U) {
      *pixel ^= pattern;
      if (mode != 7U) {
        *pixel = static_cast<std::uint8_t>((*pixel & 0x0fU) | 0x10U);
      }
    } else if (state == 2U) {
      *pixel &= pattern;
    } else if (state == 3U) {
      *pixel |= pattern;
    } else if (pattern != 0U) {
      *pixel = pattern;
    }
    pixel += stride;
  }
}

bool intersect_surface_rectangle(
    std::array<std::int32_t, 4>& output,
    const std::array<std::int32_t, 4>& rectangle,
    const std::array<std::int32_t, 4>& clip) noexcept {
  output[1] = rectangle[1] > clip[1] ? rectangle[1] : clip[1];
  const auto left = rectangle[0] > clip[0] ? rectangle[0] : clip[0];
  output[0] = left;
  output[2] = rectangle[2] < clip[2] ? rectangle[2] : clip[2];
  output[3] = rectangle[3] < clip[3] ? rectangle[3] : clip[3];

  const auto add_wrapped = [](std::int32_t first,
                              std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) +
        static_cast<std::uint32_t>(second));
  };
  const auto center_x = add_wrapped(left, output[2]) / 2;
  const auto center_y = add_wrapped(output[1], output[3]) / 2;
  return rectangle[0] <= center_x && center_x <= rectangle[2] &&
         rectangle[1] <= center_y && center_y <= rectangle[3] &&
         clip[0] <= center_x && center_x <= clip[2] &&
         clip[1] <= center_y && center_y <= clip[3];
}

void plot_surface_pattern_pixel(
    std::int32_t x, std::int32_t y, std::uint8_t pattern) noexcept {
  const std::uint32_t index = selected_surface_index();
  const auto clip_left = std::bit_cast<std::int32_t>(read_clip_u32(
      advance_address(0x004bd120U, index * 4U)));
  const auto clip_top = std::bit_cast<std::int32_t>(read_clip_u32(
      advance_address(0x004bd124U, index * 4U)));
  const auto clip_right = std::bit_cast<std::int32_t>(read_clip_u32(
      advance_address(0x004bd128U, index * 4U)));
  const auto clip_bottom = std::bit_cast<std::int32_t>(read_clip_u32(
      advance_address(0x004bd12cU, index * 4U)));
  if (x < clip_left || x > clip_right || y < clip_top || y > clip_bottom) {
    return;
  }

  auto* pixel = reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      selected_surface_pixel_address(
          std::bit_cast<std::uint32_t>(x),
          std::bit_cast<std::uint32_t>(y))));
  const auto state = read_renderer_u32(
      advance_address(0x004ba3e0U, index));
  if (state == 0U || state == 5U) {
    *pixel = pattern;
  } else if (state == 1U) {
    *pixel ^= pattern;
    const auto mode = read_renderer_u32(
        advance_address(0x004b88b8U, index));
    if (mode != 7U) {
      *pixel = static_cast<std::uint8_t>((*pixel & 0x0fU) | 0x10U);
    }
  } else if (state == 2U) {
    *pixel &= pattern;
  } else if (state == 3U) {
    *pixel |= pattern;
  } else if (state == 4U) {
    if (pattern != 0U) *pixel = pattern;
  }
}

void draw_surface_line(std::array<std::int32_t, 4>& line) noexcept {
  const auto add_wrapped = [](std::int32_t first,
                              std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) +
        static_cast<std::uint32_t>(second));
  };
  const auto subtract_wrapped = [](std::int32_t first,
                                   std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) -
        static_cast<std::uint32_t>(second));
  };
  const auto absolute_wrapped = [](std::int32_t value) noexcept {
    const auto bits = std::bit_cast<std::uint32_t>(value);
    return std::bit_cast<std::int32_t>(value < 0 ? 0U - bits : bits);
  };
  const auto arithmetic_shift_right_one = [](std::int32_t value) noexcept {
    const auto bits = std::bit_cast<std::uint32_t>(value);
    return std::bit_cast<std::int32_t>((bits >> 1U) | (bits & 0x80000000U));
  };

  const auto delta_x = absolute_wrapped(subtract_wrapped(line[2], line[0]));
  const auto delta_y = absolute_wrapped(subtract_wrapped(line[3], line[1]));
  if (delta_y < delta_x) {
    auto step = line[3] <= line[1] ? -1 : 1;
    if (line[2] < line[0]) {
      std::swap(line[0], line[2]);
      std::swap(line[1], line[3]);
      step = -step;
    }
    plot_surface_pattern_pixel(line[0], line[1], read_renderer_u8(0x004b78e8U));
    std::int32_t error = arithmetic_shift_right_one(delta_x);
    std::uint32_t pattern_index = 1;
    for (;;) {
      line[0] = add_wrapped(line[0], 1);
      if (line[2] < line[0]) break;
      error = subtract_wrapped(error, delta_y);
      if (error < 0) {
        error = add_wrapped(error, delta_x);
        line[1] = add_wrapped(line[1], step);
      }
      plot_surface_pattern_pixel(
          line[0], line[1],
          read_renderer_u8(0x004b78e8U + (pattern_index & 0x0fU)));
      ++pattern_index;
    }
    return;
  }

  auto step = line[2] <= line[0] ? -1 : 1;
  if (line[3] < line[1]) {
    std::swap(line[1], line[3]);
    std::swap(line[0], line[2]);
    step = -step;
  }
  plot_surface_pattern_pixel(line[0], line[1], read_renderer_u8(0x004b78e8U));
  std::int32_t error = arithmetic_shift_right_one(delta_y);
  std::uint32_t pattern_index = 1;
  for (;;) {
    line[1] = add_wrapped(line[1], 1);
    if (line[3] < line[1]) break;
    error = subtract_wrapped(error, delta_x);
    if (error < 0) {
      error = add_wrapped(error, delta_y);
      line[0] = add_wrapped(line[0], step);
    }
    plot_surface_pattern_pixel(
        line[0], line[1],
        read_renderer_u8(0x004b78e8U + (pattern_index & 0x0fU)));
    ++pattern_index;
  }
}

void draw_surface_clipped_line(
    std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2,
    std::uint32_t pattern_bits) noexcept {
  const auto add = [](std::int32_t first, std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) +
        static_cast<std::uint32_t>(second));
  };
  const auto subtract = [](std::int32_t first,
                           std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) -
        static_cast<std::uint32_t>(second));
  };
  const auto add_one = [&add](std::int32_t value) noexcept {
    return add(value, 1);
  };

  const std::uint32_t index = selected_surface_index();
  const std::uint32_t offset = index * 8U;
  const auto surface_x = std::bit_cast<std::int32_t>(
      read_renderer_u32(0x004b8598U + offset));
  const auto surface_y = std::bit_cast<std::int32_t>(
      read_renderer_u32(0x004b859cU + offset));
  const auto local_x1 = add(x1, surface_x);
  const auto local_y1 = add(y1, surface_y);
  const auto local_x2 = add(x2, surface_x);
  const auto local_y2 = add(y2, surface_y);

  expand_palette_bitmask(pattern_bits);

  const std::uint32_t clip_offset = index * 16U;
  const std::array<std::int32_t, 4> clip = {
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd120U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd124U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd128U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd12cU + clip_offset))};

  std::int32_t rect_x{};
  std::int32_t rect_y{};
  std::int32_t rect_width{};
  std::int32_t rect_height{};

  if (x1 == x2) {
    if (local_x1 < clip[0] || local_x1 > clip[2]) return;
    auto top = local_y1;
    auto bottom = local_y2;
    if (bottom < top) std::swap(top, bottom);
    if (top < clip[1]) top = clip[1];
    if (bottom > clip[3]) bottom = clip[3];
    rect_x = local_x1;
    rect_y = top;
    rect_width = 1;
    rect_height = add_one(subtract(bottom, top));
    draw_surface_vertical_line(local_x1, top, bottom);
  } else if (y1 == y2) {
    if (local_y1 < clip[1] || local_y1 > clip[3]) return;
    auto left = local_x1;
    auto right = local_x2;
    if (right < left) std::swap(left, right);
    if (left < clip[0]) left = clip[0];
    if (right > clip[2]) right = clip[2];
    rect_x = left;
    rect_y = local_y1;
    rect_width = add_one(subtract(right, left));
    rect_height = 1;
    draw_surface_horizontal_line(left, local_y1, right);
  } else {
    const auto min_x = local_x1 < local_x2 ? local_x1 : local_x2;
    const auto max_x = local_x1 < local_x2 ? local_x2 : local_x1;
    const auto min_y = local_y1 < local_y2 ? local_y1 : local_y2;
    const auto max_y = local_y1 < local_y2 ? local_y2 : local_y1;
    const std::array<std::int32_t, 4> bounds = {min_x, min_y, max_x, max_y};
    std::array<std::int32_t, 4> clipped = bounds;
    if (!intersect_surface_rectangle(clipped, bounds, clip)) return;
    std::array<std::int32_t, 4> line = {
        local_x1, local_y1, local_x2, local_y2};
    draw_surface_line(line);
    rect_x = clipped[0];
    rect_y = clipped[1];
    rect_width = add_one(subtract(clipped[2], clipped[0]));
    rect_height = add_one(subtract(clipped[3], clipped[1]));
  }

  add_surface_dirty_rectangle(
      rect_x, rect_y, rect_width, rect_height);
}

void fill_surface_solid_rectangle(
    const std::array<std::int32_t, 4>& rectangle) noexcept {
  const auto subtract = [](std::int32_t first,
                           std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) -
        static_cast<std::uint32_t>(second));
  };
  const auto add = [](std::int32_t first, std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) +
        static_cast<std::uint32_t>(second));
  };

  const std::uint32_t index = selected_surface_index();
  const std::uint32_t clip_offset = index * 16U;
  const std::array<std::int32_t, 4> clip = {
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd120U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd124U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd128U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd12cU + clip_offset))};
  std::array<std::int32_t, 4> clipped{};
  if (!intersect_surface_rectangle(clipped, rectangle, clip)) return;

  const auto left = clipped[0];
  const auto top = clipped[1];
  const auto right = clipped[2];
  const auto bottom = clipped[3];
  const auto width = add(subtract(right, left), 1);
  const auto height = add(subtract(bottom, top), 1);
  auto* pixel = reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      selected_surface_pixel_address(
          std::bit_cast<std::uint32_t>(left),
          std::bit_cast<std::uint32_t>(top))));
  auto color = read_renderer_u8(advance_address(0x004b9c70U, index));
  const auto stride = std::bit_cast<std::int32_t>(
      read_renderer_u32(advance_address(0x004ba570U, index)));
  const auto state = read_renderer_u32(
      advance_address(0x004ba3e0U, index));
  const auto row_advance = subtract(stride, width);

  if (state == 1U) {
    if (height > 0) {
      auto remaining_rows = height;
      do {
        if (width > 0) {
          auto remaining_columns = width;
          do {
            *pixel ^= color;
            if (read_renderer_u32(
                    advance_address(0x004b88b8U, index)) != 7U) {
              *pixel = static_cast<std::uint8_t>((*pixel & 0x0fU) | 0x10U);
            }
            ++pixel;
          } while (--remaining_columns != 0);
        }
        pixel += row_advance;
      } while (--remaining_rows != 0);
    }
  } else if (state == 2U || state == 3U) {
    if (height > 0) {
      auto remaining_rows = height;
      do {
        if (width > 0) {
          auto remaining_columns = width;
          do {
            if (state == 2U) {
              *pixel &= color;
            } else {
              *pixel |= color;
            }
            ++pixel;
          } while (--remaining_columns != 0);
        }
        pixel += row_advance;
      } while (--remaining_rows != 0);
    }
  } else if (state == 5U) {
    color = read_renderer_u8(advance_address(0x004b93b8U, index));
    fill_rows(static_cast<std::size_t>(width), height, stride, color,
                     pixel);
  } else if (state == 0U || state == 4U) {
    fill_rows(static_cast<std::size_t>(width), height, stride, color,
                     pixel);
  }

  add_surface_dirty_rectangle(left, top, width, height);
}

void draw_surface_rectangle(
    std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2,
    std::int32_t mode) noexcept {
  const auto add = [](std::int32_t first, std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) +
        static_cast<std::uint32_t>(second));
  };

  const std::uint32_t offset = selected_surface_index() * 8U;
  const auto offset_x = std::bit_cast<std::int32_t>(
      read_renderer_u32(0x004b8598U + offset));
  const auto offset_y = std::bit_cast<std::int32_t>(
      read_renderer_u32(0x004b859cU + offset));
  auto left = add(x1, offset_x);
  auto right = add(x2, offset_x);
  auto top = add(y1, offset_y);
  auto bottom = add(y2, offset_y);
  if (right < left) std::swap(left, right);
  if (bottom < top) std::swap(top, bottom);

  const std::array<std::int32_t, 4> rectangle = {left, top, right, bottom};
  if (mode == 0) {
    fill_surface_solid_rectangle(rectangle);
  } else if (mode == 1) {
    expand_palette_bitmask(0xffffU);
    draw_surface_rectangle_outline(rectangle);
  } else if (mode == 2) {
    fill_surface_pattern_rectangle(rectangle);
  }
}

void draw_surface_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  const auto add = [](std::int32_t first, std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) +
        static_cast<std::uint32_t>(second));
  };
  const auto subtract = [](std::int32_t first,
                           std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) -
        static_cast<std::uint32_t>(second));
  };

  const std::uint32_t index = selected_surface_index();
  const std::uint32_t surface_offset = index * 8U;
  const auto surface_x = std::bit_cast<std::int32_t>(
      read_renderer_u32(0x004b8598U + surface_offset));
  const auto surface_y = std::bit_cast<std::int32_t>(
      read_renderer_u32(0x004b859cU + surface_offset));
  const auto left = add(x, surface_x);
  const auto top = add(y, surface_y);
  const auto right = add(add(left, std::bit_cast<std::int32_t>(width)), -1);
  const auto bottom = add(add(top, height), -1);
  const std::array<std::int32_t, 4> bounds = {left, top, right, bottom};

  const std::uint32_t clip_offset = index * 16U;
  const std::array<std::int32_t, 4> clip = {
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd120U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd124U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd128U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd12cU + clip_offset))};
  std::array<std::int32_t, 4> clipped{};
  if (!intersect_surface_rectangle(clipped, bounds, clip)) return;

  const auto mode = read_renderer_u32(advance_address(0x004b88b8U, index));
  HGLOBAL allocation = nullptr;
  const std::uint8_t* source = bitmap;
  if (mode != 7U) {
    const auto byte_count = static_cast<std::uint32_t>(height) * width;
    allocation = ::GlobalAlloc(0U, byte_count);
    auto* expanded = static_cast<std::uint8_t*>(::GlobalLock(allocation));
    unpack_nibbles(width, static_cast<std::uint32_t>(height), bitmap,
                          expanded);
    source = expanded;
  }

  auto* destination = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(selected_surface_pixel_address(
          std::bit_cast<std::uint32_t>(clipped[0]),
          std::bit_cast<std::uint32_t>(clipped[1]))));
  const auto source_offset = add(
      static_cast<std::int32_t>(
          static_cast<std::uint32_t>(subtract(clipped[1], top)) * width),
      subtract(clipped[0], left));
  source += source_offset;

  const auto clipped_width = add(subtract(clipped[2], clipped[0]), 1);
  const auto clipped_height = add(subtract(clipped[3], clipped[1]), 1);
  const auto stride = std::bit_cast<std::int32_t>(
      read_renderer_u32(advance_address(0x004ba570U, index)));
  const auto state = read_renderer_u32(
      advance_address(0x004ba3e0U, index));
  if (state == 0U || state == 5U) {
    copy_rows(
        static_cast<std::uint32_t>(clipped_width), clipped_height, stride,
        static_cast<std::int32_t>(width), source, destination);
  } else if (state == 1U) {
    xor_pixels(
        clipped_width, clipped_height, stride,
        static_cast<std::int32_t>(width), source, destination,
        std::bit_cast<std::int32_t>(mode));
  } else if (state == 2U) {
    and_pixels(
        clipped_width, clipped_height, stride,
        static_cast<std::int32_t>(width), source, destination);
  } else if (state == 3U) {
    or_pixels(
        clipped_width, clipped_height, stride,
        static_cast<std::int32_t>(width), source, destination);
  } else if (state == 4U) {
    copy_nonzero_pixels(
        clipped_width, clipped_height, stride,
        static_cast<std::int32_t>(width), source, destination,
        std::bit_cast<std::int32_t>(mode));
  }

  if (mode != 7U) {
    ::GlobalUnlock(allocation);
    ::GlobalFree(allocation);
  }
  add_surface_dirty_rectangle(
      clipped[0], clipped[1], clipped_width, clipped_height);
}

void capture_surface_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  const auto add = [](std::int32_t first, std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) +
        static_cast<std::uint32_t>(second));
  };
  const auto subtract = [](std::int32_t first,
                           std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) -
        static_cast<std::uint32_t>(second));
  };

  const std::uint32_t index = selected_surface_index();
  const std::uint32_t surface_offset = index * 8U;
  const auto surface_x = std::bit_cast<std::int32_t>(
      read_renderer_u32(0x004b8598U + surface_offset));
  const auto surface_y = std::bit_cast<std::int32_t>(
      read_renderer_u32(0x004b859cU + surface_offset));
  const auto left = add(x, surface_x);
  const auto top = add(y, surface_y);
  const auto right = add(add(left, std::bit_cast<std::int32_t>(width)), -1);
  const auto bottom = add(add(top, height), -1);
  const std::array<std::int32_t, 4> bounds = {left, top, right, bottom};

  const std::uint32_t clip_offset = index * 16U;
  const std::array<std::int32_t, 4> clip = {
      std::bit_cast<std::int32_t>(read_renderer_u32(
          0x004b8be0U + clip_offset)),
      std::bit_cast<std::int32_t>(read_renderer_u32(
          0x004b8be4U + clip_offset)),
      std::bit_cast<std::int32_t>(read_renderer_u32(
          0x004b8be8U + clip_offset)),
      std::bit_cast<std::int32_t>(read_renderer_u32(
          0x004b8becU + clip_offset))};
  std::array<std::int32_t, 4> clipped{};
  if (!intersect_surface_rectangle(clipped, bounds, clip)) return;

  const auto* source = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(selected_surface_pixel_address(
          std::bit_cast<std::uint32_t>(clipped[0]),
          std::bit_cast<std::uint32_t>(clipped[1]))));
  const auto clipped_width = add(subtract(clipped[2], clipped[0]), 1);
  const auto clipped_height = add(subtract(clipped[3], clipped[1]), 1);
  const auto stride = std::bit_cast<std::int32_t>(
      read_renderer_u32(advance_address(0x004ba570U, index)));
  const auto mode = std::bit_cast<std::int32_t>(
      read_renderer_u32(advance_address(0x004b88b8U, index)));

  if (mode < 4) {
    const auto byte_count = static_cast<std::uint32_t>(height) * width + 1U;
    HGLOBAL allocation = ::GlobalAlloc(0U, byte_count);
    auto* temporary = static_cast<std::uint8_t*>(::GlobalLock(allocation));
    auto* destination = temporary +
        (add(static_cast<std::int32_t>(
                 static_cast<std::uint32_t>(subtract(clipped[1], top)) *
                 width),
             subtract(clipped[0], left)));
    copy_rows_swapped_stride(
        static_cast<std::uint32_t>(clipped_width), clipped_height, stride,
        static_cast<std::int32_t>(width), source, destination);
    pack_nibbles(width, height, temporary, bitmap);
    ::GlobalUnlock(allocation);
    ::GlobalFree(allocation);
  } else {
    auto* destination = bitmap +
        add(static_cast<std::int32_t>(
                static_cast<std::uint32_t>(subtract(clipped[1], top)) *
                width),
            subtract(clipped[0], left));
    copy_rows_swapped_stride(
        static_cast<std::uint32_t>(clipped_width), clipped_height, stride,
        static_cast<std::int32_t>(width), source, destination);
  }
}

void draw_surface_masked_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  const auto add = [](std::int32_t first, std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) +
        static_cast<std::uint32_t>(second));
  };
  const auto subtract = [](std::int32_t first,
                           std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) -
        static_cast<std::uint32_t>(second));
  };

  const std::uint32_t index = selected_surface_index();
  const std::uint32_t surface_offset = index * 8U;
  const auto surface_x = std::bit_cast<std::int32_t>(
      read_renderer_u32(0x004b8598U + surface_offset));
  const auto surface_y = std::bit_cast<std::int32_t>(
      read_renderer_u32(0x004b859cU + surface_offset));
  const auto left = add(x, surface_x);
  const auto top = add(y, surface_y);
  const auto right = add(add(left, std::bit_cast<std::int32_t>(width)), -1);
  const auto bottom = add(add(top, height), -1);
  const std::array<std::int32_t, 4> bounds = {left, top, right, bottom};

  const std::uint32_t clip_offset = index * 16U;
  const std::array<std::int32_t, 4> clip = {
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd120U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd124U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd128U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd12cU + clip_offset))};
  std::array<std::int32_t, 4> clipped{};
  if (!intersect_surface_rectangle(clipped, bounds, clip)) return;

  auto foreground = std::bit_cast<std::int32_t>(width);
  auto background = y;
  const auto masked_mode = std::bit_cast<std::int32_t>(
      read_renderer_u32(advance_address(0x004b75c0U, index)));
  if (masked_mode >= 0) {
    if (masked_mode < 4) {
      foreground = std::bit_cast<std::int32_t>(read_renderer_u32(
          advance_address(0x004b80e8U, index)));
      background = std::bit_cast<std::int32_t>(read_renderer_u32(
          advance_address(0x004b8408U, index)));
    } else if (masked_mode == 4) {
      foreground = std::bit_cast<std::int32_t>(read_renderer_u32(
          advance_address(0x004b80e8U, index)));
      background = 0;
    } else if (masked_mode == 5) {
      foreground = std::bit_cast<std::int32_t>(read_renderer_u32(
          advance_address(0x004b8408U, index)));
      background = std::bit_cast<std::int32_t>(read_renderer_u32(
          advance_address(0x004b80e8U, index)));
    }
  }

  auto* destination = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(selected_surface_pixel_address(
          std::bit_cast<std::uint32_t>(clipped[0]),
          std::bit_cast<std::uint32_t>(clipped[1]))));
  const auto clipped_width = add(subtract(clipped[2], clipped[0]), 1);
  const auto clipped_height = add(subtract(clipped[3], clipped[1]), 1);
  const auto stride = std::bit_cast<std::int32_t>(
      read_renderer_u32(advance_address(0x004ba570U, index)));
  const bool entire_rectangle =
      clipped[0] == left && clipped[1] == top &&
      clipped[2] == right && clipped[3] == bottom;

  if (entire_rectangle && (masked_mode == 0 || masked_mode == 5)) {
    expand_bits_pair(
        static_cast<std::uint32_t>(clipped_width), clipped_height, stride,
        static_cast<std::uint8_t>(foreground),
        static_cast<std::uint8_t>(background), bitmap, destination);
  } else if (entire_rectangle && masked_mode == 4) {
    expand_bits_single(
        static_cast<std::uint32_t>(clipped_width), clipped_height, stride,
        static_cast<std::uint8_t>(foreground),
        static_cast<std::uint32_t>(background), bitmap, destination);
  } else {
    const auto allocation_size =
        static_cast<std::uint32_t>(add(width, 7U)) *
        static_cast<std::uint32_t>(height);
    HGLOBAL allocation = ::GlobalAlloc(0U, allocation_size);
    auto* expanded = static_cast<std::uint8_t*>(::GlobalLock(allocation));
    expand_bits(
        width, static_cast<std::uint32_t>(height), bitmap, expanded,
        static_cast<std::uint32_t>(foreground),
        static_cast<std::uint32_t>(background));
    const auto source_offset = subtract(
        add(std::bit_cast<std::int32_t>(
                static_cast<std::uint32_t>(subtract(clipped[1], top)) *
                width),
            clipped[0]),
        left);
    const auto* source = expanded + source_offset;

    if (masked_mode == 0 || masked_mode == 5) {
      copy_rows(
          static_cast<std::uint32_t>(clipped_width), clipped_height, stride,
          static_cast<std::int32_t>(width), source, destination);
    } else if (masked_mode == 1) {
      xor_pixels(
          clipped_width, clipped_height, stride,
          static_cast<std::int32_t>(width), source, destination,
          std::bit_cast<std::int32_t>(read_renderer_u32(
              advance_address(0x004b88b8U, index))));
    } else if (masked_mode == 2) {
      and_pixels(
          clipped_width, clipped_height, stride,
          static_cast<std::int32_t>(width), source, destination);
    } else if (masked_mode == 3) {
      or_pixels(
          clipped_width, clipped_height, stride,
          static_cast<std::int32_t>(width), source, destination);
    } else if (masked_mode == 4) {
      const auto destination_gap = subtract(stride, clipped_width);
      const auto source_gap = subtract(
          static_cast<std::int32_t>(width), clipped_width);
      if (clipped_height > 0) {
        auto remaining_rows = clipped_height;
        do {
          if (clipped_width > 0) {
            auto remaining_columns = clipped_width;
            do {
              if (*source != 0U) *destination = *source;
              ++source;
              ++destination;
            } while (--remaining_columns != 0);
          }
          source += source_gap;
          destination += destination_gap;
        } while (--remaining_rows != 0);
      }
    }

    ::GlobalUnlock(allocation);
    ::GlobalFree(allocation);
  }

  add_surface_dirty_rectangle(
      clipped[0], clipped[1], clipped_width, clipped_height);
}

void update_animated_palette(
    std::int32_t first, std::uint32_t count,
    const std::uint8_t* source) noexcept {
  const std::uint32_t index = selected_surface_index();
  if (read_renderer_u32(advance_address(0x004b88b8U, index)) != 7U) {
    first = std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) + 0x10U);
  }
  if (first < 10) {
    source = reinterpret_cast<const std::uint8_t*>(
        reinterpret_cast<std::uintptr_t>(source) +
        static_cast<std::uint32_t>(10 - first));
    count = count + static_cast<std::uint32_t>(first) - 10U;
    first = 10;
  }
  auto end = std::bit_cast<std::int32_t>(
      count + static_cast<std::uint32_t>(first));
  if (!(end < 0xf6)) {
    count = static_cast<std::uint32_t>(0xf6 - first);
  }
  end = std::bit_cast<std::int32_t>(
      count + static_cast<std::uint32_t>(first));
  if (first >= end) return;

  const auto shift = static_cast<std::uint32_t>(
      read_renderer_u8(advance_address(0x004ba228U, index))) & 0x1fU;
  const auto shift_byte = [shift](std::uint8_t value) noexcept {
    return shift < 8U
               ? static_cast<std::uint8_t>(value << shift)
               : std::uint8_t{0};
  };
  for (auto palette_index = first; palette_index < end; ++palette_index) {
    const auto target = static_cast<std::uint32_t>(palette_index) * 4U;
    const auto red = shift_byte(*source++);
    write_renderer_u8(0x004b9548U + target, red);
    write_renderer_u8(0x004b9e12U + target, red);
    const auto green = shift_byte(*source++);
    write_renderer_u8(0x004b954aU + target, green);
    write_renderer_u8(0x004b9e10U + target, green);
    const auto blue = shift_byte(*source++);
    write_renderer_u8(0x004b9549U + target, blue);
    write_renderer_u8(0x004b9e11U + target, blue);
  }

  const auto palette_value = read_renderer_u32(0x004b8bdcU);
  auto* palette = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(palette_value));
  if (read_renderer_u32(0x004b7db0U) == 0U) {
    const auto device_context_value = read_renderer_u32(
        advance_address(0x004b9948U, index));
    auto* device_context = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(device_context_value));
    select_palette(device_context, palette, 0);
    realize_palette(device_context);
  } else {
    const auto surface_count = std::bit_cast<std::int32_t>(renderer_surface_count());
    for (std::int32_t surface = 0; surface < surface_count; ++surface) {
      const auto device_context_value = read_renderer_u32(
          advance_address(0x004b9948U,
                          static_cast<std::uint32_t>(surface)));
      set_dib_color_table(
          reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(device_context_value)),
          0, 256, renderer_bss_pointer(0x004b9548U, 0x400));
    }
  }

  auto* entries = renderer_bss_pointer(
      0x004b9e10U + static_cast<std::uint32_t>(first) * 4U,
      static_cast<std::size_t>(count) * 4U);
  animate_palette(palette, static_cast<std::uint32_t>(first), count, entries);

  auto* screen = get_device_context(nullptr);
  if (screen != nullptr) {
    const auto depth = get_device_caps(screen, 0x0c);
    if (depth > 8) {
      blend_surface_rectangle(
          static_cast<std::int32_t>(index), 0, 0,
          std::bit_cast<std::int32_t>(read_renderer_u32(
              advance_address(0x004b9220U, index))),
          std::bit_cast<std::int32_t>(read_renderer_u32(
              advance_address(0x004b9ae0U, index))));
    }
    release_device_context(nullptr, screen);
  }
}

void read_palette_rgb(
    std::int32_t first, std::int32_t count,
    std::uint8_t* output) noexcept {
  const auto index = selected_surface_index();
  if (read_renderer_u32(advance_address(0x004b88b8U, index)) != 7U) {
    first = std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) + 0x10U);
  }
  const auto end = std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(first) +
      static_cast<std::uint32_t>(count));
  if (first >= end) return;

  const auto shift = static_cast<std::uint32_t>(
      read_renderer_u8(advance_address(0x004ba228U, index))) & 0x1fU;
  const auto shift_byte = [shift](std::uint8_t value) noexcept {
    return shift < 8U
               ? static_cast<std::uint8_t>(value >> shift)
               : std::uint8_t{0};
  };
  for (auto palette_index = first; palette_index < end; ++palette_index) {
    const auto source = static_cast<std::uint32_t>(palette_index) * 4U;
    *output++ = shift_byte(read_renderer_u8(0x004b9548U + source));
    *output++ = shift_byte(read_renderer_u8(0x004b954aU + source));
    *output++ = shift_byte(read_renderer_u8(0x004b9549U + source));
  }
}

void fill_surface_pattern_rectangle(
    const std::array<std::int32_t, 4>& rectangle) noexcept {
  const std::uint32_t index = selected_surface_index();
  const std::uint32_t clip_offset = index * 16U;
  const std::array<std::int32_t, 4> clip = {
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd120U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd124U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd128U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd12cU + clip_offset))};
  std::array<std::int32_t, 4> clipped{};
  if (!intersect_surface_rectangle(clipped, rectangle, clip)) return;

  const auto left = clipped[0];
  const auto top = clipped[1];
  const auto right = clipped[2];
  const auto bottom = clipped[3];
  const auto subtract = [](std::int32_t first,
                           std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) -
        static_cast<std::uint32_t>(second));
  };
  const auto add = [](std::int32_t first, std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) +
        static_cast<std::uint32_t>(second));
  };
  const auto width = add(subtract(right, left), 1);
  const auto height = add(subtract(bottom, top), 1);
  auto* pixel = reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      selected_surface_pixel_address(
          std::bit_cast<std::uint32_t>(left),
          std::bit_cast<std::uint32_t>(top))));
  const auto state = read_renderer_u32(
      advance_address(0x004ba3e0U, index));
  const auto mode = read_renderer_u32(
      advance_address(0x004b88b8U, index));
  const auto stride = std::bit_cast<std::int32_t>(read_renderer_u32(
      advance_address(0x004ba570U, index)));
  const auto row_advance = subtract(stride, width);
  const auto pattern_period = draw_palette_count_storage();

  for (std::int32_t y = top; y <= bottom; ++y) {
    const std::uint32_t pattern_row = pattern_period == 0U
        ? 0U
        : static_cast<std::uint32_t>(y % pattern_period);
    for (std::int32_t x = left; x <= right; ++x) {
      const auto pattern = draw_palette_data()[
          static_cast<std::size_t>(pattern_row) * 8U +
          (static_cast<std::uint32_t>(x) & 7U)];
      if (state == 0U || state == 5U) {
        *pixel = pattern;
      } else if (state == 1U) {
        *pixel ^= pattern;
        if (mode != 7U) {
          *pixel = static_cast<std::uint8_t>((*pixel & 0x0fU) | 0x10U);
        }
      } else if (state == 2U) {
        *pixel &= pattern;
      } else if (state == 3U) {
        *pixel |= pattern;
      } else if (state == 4U && pattern != 0U) {
        *pixel = pattern;
      }
      ++pixel;
    }
    pixel += row_advance;
  }

  add_surface_dirty_rectangle(left, top, width, height);
}

void draw_surface_rectangle_outline(
    const std::array<std::int32_t, 4>& rectangle) noexcept {
  const auto subtract = [](std::int32_t first,
                           std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) -
        static_cast<std::uint32_t>(second));
  };
  const auto add = [](std::int32_t first, std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) +
        static_cast<std::uint32_t>(second));
  };

  const std::uint32_t index = selected_surface_index();
  const std::uint32_t clip_offset = index * 16U;
  const std::array<std::int32_t, 4> clip = {
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd120U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd124U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd128U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd12cU + clip_offset))};
  std::array<std::int32_t, 4> clipped{};
  if (!intersect_surface_rectangle(clipped, rectangle, clip)) return;

  const auto left = clipped[0];
  const auto top = clipped[1];
  const auto right = clipped[2];
  const auto bottom = clipped[3];
  const auto width = add(subtract(right, left), 1);
  const auto height = add(subtract(bottom, top), 1);

  if (rectangle[1] == top && rectangle[0] <= left &&
      rectangle[2] >= right) {
    draw_surface_horizontal_line(left, top, right);
    add_surface_dirty_rectangle(left, top, width, 1);
  }

  if (rectangle[0] == left && rectangle[1] <= top) {
    if (rectangle[3] >= bottom) {
      draw_surface_vertical_line(left, top, bottom);
      add_surface_dirty_rectangle(left, top, 1, height);
    }
  }

  if (rectangle[3] == bottom && rectangle[0] <= left) {
    if (rectangle[2] < right) return;
    draw_surface_horizontal_line(left, bottom, right);
    add_surface_dirty_rectangle(left, bottom, width, 1);
  }

  if (rectangle[2] == right && rectangle[1] <= top &&
      bottom <= rectangle[3]) {
    draw_surface_vertical_line(right, top, bottom);
    add_surface_dirty_rectangle(right, top, 1, height);
  }
}

void blend_surface_rectangle(
    std::int32_t surface_index, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height) noexcept {
  if (window_proc_pending_state() != 0 || width == 0 || height == 0) return;

  const std::uint32_t index = static_cast<std::uint32_t>(surface_index);
  const std::uint32_t source_address =
      0x004b9948U + index * sizeof(std::uint32_t);
  const std::uint32_t source_value = read_renderer_u32(source_address);
  if (source_value == 0) return;

  const std::uint32_t palette = read_renderer_u32(0x004b8bdcU);
  const void* source = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(source_value));
  if (read_renderer_u32(0x004b7db0U) == 0) {
    // The native code reads PALETTEENTRY values (R,G,B,flags), then writes a
    // DIB RGBQUAD table with red and blue swapped and flags replaced by zero.
    std::array<std::uint8_t, 0x400> palette_entries{};
    std::array<std::uint8_t, 0x400> dib_colors{};
    get_palette_entries(reinterpret_cast<void*>(
                            static_cast<std::uintptr_t>(palette)),
                        0, 256, palette_entries.data());
    for (std::size_t offset = 0; offset < palette_entries.size();
         offset += 4) {
      dib_colors[offset] = palette_entries[offset + 2];
      dib_colors[offset + 1] = palette_entries[offset + 1];
      dib_colors[offset + 2] = palette_entries[offset];
      dib_colors[offset + 3] = 0;
    }
    set_dib_color_table(const_cast<void*>(source), 0, 256,
                               dib_colors.data());
  }

  const std::uint32_t width_address =
      0x004b9220U + index * sizeof(std::uint32_t);
  const std::uint32_t height_address =
      0x004b9ae0U + index * sizeof(std::uint32_t);
  const std::int32_t surface_width = std::bit_cast<std::int32_t>(
      read_renderer_u32(width_address));
  const std::int32_t surface_height = std::bit_cast<std::int32_t>(
      read_renderer_u32(height_address));
  if (surface_width < width) width = surface_width;
  if (surface_height < height) height = surface_height;

  const std::uint32_t window_value = read_surface_window(
      0x004bbe80U + index * sizeof(std::uint32_t));
  void* window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(window_value));
  void* device_context = get_device_context(window);
  select_palette(device_context, reinterpret_cast<void*>(
                                    static_cast<std::uintptr_t>(palette)),
                 0);
  realize_palette(device_context);
  bitblt_copy(device_context, x, y, width, height,
                     const_cast<void*>(source), x, y);
  release_device_context(window, device_context);
}

namespace {

std::int32_t palette_add_wrapped(std::int32_t left,
                                 std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

std::int32_t palette_subtract_wrapped(std::int32_t left,
                                      std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) - static_cast<std::uint32_t>(right));
}

}  // namespace

void* allocate_system_palette(
    std::int32_t first, std::int32_t count,
    std::uint8_t* palette_entries) noexcept {
  std::array<std::uint8_t, 0x408> logical_palette{};
  const std::uint16_t version = 0x0300U;
  const std::uint16_t entries = 0x0100U;
  std::memcpy(logical_palette.data(), &version, sizeof(version));
  std::memcpy(logical_palette.data() + 2, &entries, sizeof(entries));
  auto* destination = logical_palette.data() + 4;

  void* device_context = get_device_context(nullptr);
  std::int32_t end = palette_add_wrapped(first, count);
  end = palette_subtract_wrapped(end, 1);
  const std::int32_t reserved =
      get_device_caps(device_context, 0x18) / 2;
  get_system_palette_entries(device_context, 0, 256, destination);
  if (first < reserved) first = reserved;
  const std::int32_t maximum = palette_subtract_wrapped(0xff, reserved);
  if (end > maximum) end = maximum;

  std::int32_t index = 0;
  for (; index < first; ++index) destination[index * 4 + 3] = 0;
  if (index <= end) {
    const std::int32_t copy_count = palette_subtract_wrapped(end, index) + 1;
    for (std::int32_t offset = 0; offset < copy_count; ++offset) {
      const auto source_offset =
          static_cast<std::size_t>(index) * 4U + 1U;
      destination[static_cast<std::size_t>(index) * 4U] =
          palette_entries[source_offset + 1U];
      destination[static_cast<std::size_t>(index) * 4U + 1U] =
          palette_entries[source_offset];
      destination[static_cast<std::size_t>(index) * 4U + 2U] =
          palette_entries[source_offset - 1U];
      destination[static_cast<std::size_t>(index) * 4U + 3U] = 1;
      ++index;
    }
  }
  for (; index < 0x100; ++index) destination[index * 4 + 3] = 0;
  release_device_context(nullptr, device_context);
  return create_palette(logical_palette.data());
}

void rebuild_black_reserved_palette() noexcept {
  std::array<std::uint8_t, 0x408> logical_palette{};
  const std::uint16_t version = 0x0300U;
  const std::uint16_t entries = 0x0100U;
  std::memcpy(logical_palette.data(), &version, sizeof(version));
  std::memcpy(logical_palette.data() + 2, &entries, sizeof(entries));
  auto* destination = logical_palette.data() + 4;
  for (std::int32_t index = 0; index < 0x100; ++index) {
    destination[index * 4] = 0;
    destination[index * 4 + 1] = 0;
    destination[index * 4 + 2] = 0;
    destination[index * 4 + 3] = 4;
  }
  void* device_context = get_device_context(nullptr);
  void* palette = create_palette(logical_palette.data());
  void* previous = select_palette(device_context, palette, 0);
  realize_palette(device_context);
  void* restored = select_palette(device_context, previous, 0);
  get_delete_object_entry()(restored);
  release_device_context(nullptr, device_context);
}

void rebuild_surface_palette(
    std::int32_t first, std::int32_t count) noexcept {
  const std::uint32_t old_palette_value = read_renderer_u32(0x004b8bdcU);
  if (old_palette_value == 0) return;
  get_delete_object_entry()(reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(old_palette_value)));
  rebuild_black_reserved_palette();

  auto* palette_entries = renderer_bss_pointer(0x004b9548U, 0x400);
  void* palette = allocate_system_palette(
      first, count, palette_entries);
  write_renderer_u32(
      0x004b8bdcU,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(palette)));
  auto* native_entries = renderer_bss_pointer(0x004b9e10U, 0x400);
  get_palette_entries(palette, 0, 256, native_entries);
  for (std::uint32_t offset = 0; offset < 0x400; offset += 4) {
    write_renderer_u8(0x004b9548U + offset,
                      read_renderer_u8(0x004b9e12U + offset));
    write_renderer_u8(0x004b954aU + offset,
                      read_renderer_u8(0x004b9e10U + offset));
    write_renderer_u8(0x004b9549U + offset,
                      read_renderer_u8(0x004b9e11U + offset));
  }

  if (read_renderer_u32(0x004b7db0U) != 0 &&
      std::bit_cast<std::int32_t>(renderer_surface_count()) > 0) {
    for (std::int32_t index = 0; index <
             std::bit_cast<std::int32_t>(renderer_surface_count()); ++index) {
      const std::uint32_t source_value = read_renderer_u32(
          0x004b9948U + static_cast<std::uint32_t>(index) *
                            sizeof(std::uint32_t));
      set_dib_color_table(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(source_value)),
          0, 256, palette_entries);
    }
  }

  const std::uint32_t window_value = read_surface_window(
      0x004bbe80U + selected_surface_index() * sizeof(std::uint32_t));
  void* window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(window_value));
  void* device_context = get_device_context(window);
  select_palette(device_context, palette, 0);
  if (realize_palette(device_context) != 0) {
    invalidate_rect(window, nullptr, 1);
    update_window(window);
  }
  release_device_context(window, device_context);
  write_renderer_u32(0x004b8bd8U, std::bit_cast<std::uint32_t>(first));
  write_renderer_u32(0x004b9ad8U, std::bit_cast<std::uint32_t>(count));
}

void initialize_surface_palette() noexcept {
  std::uint8_t base_red = 0;
  for (std::uint32_t block = 0; block < 32U; ++block) {
    const std::uint8_t level =
        static_cast<std::uint8_t>(base_red + 7U);
    const std::uint32_t entry = block * 8U;
    const auto write_entry = [entry](std::uint32_t index,
                                     std::uint8_t red, std::uint8_t green,
                                     std::uint8_t blue) noexcept {
      const auto address = 0x004b9548U + (entry + index) * 4U;
      write_renderer_u8(address, red);
      write_renderer_u8(address + 1U, green);
      write_renderer_u8(address + 2U, blue);
    };

    write_entry(0, base_red, base_red, base_red);
    write_renderer_u8(0x004b9548U + entry * 4U + 3U, level);
    write_entry(1, level, 0, 0);
    write_entry(2, 0, 0, level);
    write_entry(3, level, 0, level);
    write_entry(4, 0, level, 0);
    write_entry(5, level, level, 0);
    write_entry(6, 0, level, level);
    write_entry(7, level, level, level);
    base_red = static_cast<std::uint8_t>(base_red + 8U);
  }

  static constexpr std::array<std::uint8_t, 48> kFixedCube{{
      0x00, 0x00, 0x00, 0xa0, 0x00, 0x00, 0x00, 0x00, 0xa0,
      0xa0, 0x00, 0xa0, 0x00, 0xa0, 0x00, 0xa0, 0xa0, 0x00,
      0x00, 0xa0, 0xa0, 0xa0, 0xa0, 0xa0, 0x80, 0x80, 0x80,
      0xff, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0xff,
      0x00, 0xff, 0x00, 0xff, 0xff, 0x00, 0x00, 0xff, 0xff,
      0xff, 0xff, 0xff,
  }};
  for (std::uint32_t index = 0; index < 16U; ++index) {
    const auto address = 0x004b9588U + index * 4U;
    write_renderer_u8(address, kFixedCube[index * 3U]);
    write_renderer_u8(address + 1U, kFixedCube[index * 3U + 1U]);
    write_renderer_u8(address + 2U, kFixedCube[index * 3U + 2U]);
  }

  rebuild_black_reserved_palette();
  auto* palette_entries = renderer_bss_pointer(0x004b9548U, 0x400);
  void* palette = allocate_system_palette(
      0, 0x100, palette_entries);
  write_renderer_u32(
      0x004b8bdcU,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(palette)));
  auto* native_entries = renderer_bss_pointer(0x004b9e10U, 0x400);
  get_palette_entries(palette, 0, 0x100, native_entries);
  for (std::uint32_t offset = 0; offset < 0x400; offset += 4) {
    write_renderer_u8(0x004b9548U + offset,
                      read_renderer_u8(0x004b9e12U + offset));
    write_renderer_u8(0x004b954aU + offset,
                      read_renderer_u8(0x004b9e10U + offset));
    write_renderer_u8(0x004b9549U + offset,
                      read_renderer_u8(0x004b9e11U + offset));
    write_renderer_u8(0x004b954bU + offset, 0);
  }
  write_renderer_u32(0x004b9ad8U, 0x100U);
  write_renderer_u32(0x004b8bd8U, 0U);
}

void refresh_surface_rectangle() noexcept {
  const std::uint32_t index = selected_surface_index();
  const std::uint32_t width =
      read_renderer_u32(advance_address(0x004b9220U, index));
  const std::uint32_t height =
      read_renderer_u32(advance_address(0x004b9ae0U, index));
  const std::uint32_t fill_height = height + 0x10U;
  const std::uint32_t draw_base = read_renderer_u32(0x004ba21cU);
  const std::uint32_t mode =
      read_renderer_u32(advance_address(0x004b88b8U, index));
  fill_image(
      std::bit_cast<std::int32_t>(width),
      std::bit_cast<std::int32_t>(fill_height),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(draw_base)),
      std::bit_cast<std::int32_t>(mode));
  add_surface_dirty_rectangle(
      0, 0, std::bit_cast<std::int32_t>(width),
      std::bit_cast<std::int32_t>(height));
}

void query_work_area(
    std::int32_t& width, std::int32_t& height) noexcept {
  Rect32 work_area{};
  if (system_parameters_info_entry(0x30U, 0U, &work_area, 0U) == 0) {
    width = get_system_metrics_entry(0);
    height = get_system_metrics_entry(1);
  } else {
    width = work_area.right;
    height = work_area.bottom;
  }
  const auto caption = get_system_metrics_entry(0x0f);
  const auto frame = get_system_metrics_entry(4);
  height = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(height) -
      static_cast<std::uint32_t>(caption + frame));
}

void resize_game_window(
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  write_renderer_u32(0x004ba220U, std::bit_cast<std::uint32_t>(height));
  write_renderer_u32(0x004b75b8U, std::bit_cast<std::uint32_t>(width));
  write_renderer_u32(0x004b9e08U, flags);
  if (window_proc_pending_state() != 0U) return;

  Rect32 work_area{};
  std::int32_t screen_width = 0;
  std::int32_t screen_height = 0;
  if (system_parameters_info_entry(0x30U, 0U, &work_area, 0U) == 0) {
    screen_width = get_system_metrics_entry(0);
    screen_height = get_system_metrics_entry(1);
  } else {
    screen_width = work_area.right;
    screen_height = work_area.bottom;
  }

  const auto surface_width = std::bit_cast<std::int32_t>(
      read_renderer_u32(advance_address(0x004b9220U, selected_surface_index())));
  const auto surface_height = std::bit_cast<std::int32_t>(
      read_renderer_u32(advance_address(0x004b9ae0U, selected_surface_index())));
  std::int32_t target_width = width;
  std::int32_t target_height = height;
  if (surface_width < target_width) target_width = surface_width;
  if (surface_height < target_height) target_height = surface_height;

  const auto window = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      read_surface_window(advance_address(0x004bbe80U, selected_surface_index()))));
  std::int32_t previous_client_width = -1;
  std::int32_t previous_client_height = -1;
  Rect32 rectangle{};
  do {
    set_window_position_entry(
        window, nullptr, 0, 0, target_width, target_height, 6U);
    get_client_rectangle_entry(window, &rectangle);
    if (rectangle.right != width || rectangle.bottom != height) {
      if (rectangle.right == previous_client_width &&
          rectangle.bottom == previous_client_height) {
        break;
      }
      previous_client_width = rectangle.right;
      target_width = std::bit_cast<std::int32_t>(
          std::bit_cast<std::uint32_t>(target_width) +
          std::bit_cast<std::uint32_t>(width) -
          std::bit_cast<std::uint32_t>(rectangle.right));
      target_height = std::bit_cast<std::int32_t>(
          std::bit_cast<std::uint32_t>(target_height) +
          std::bit_cast<std::uint32_t>(height) -
          std::bit_cast<std::uint32_t>(rectangle.bottom));
      previous_client_height = rectangle.bottom;
    }
  } while (rectangle.right != width || rectangle.bottom != height);

  get_window_rectangle_entry(window, &rectangle);
  const auto window_width = std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(rectangle.right) -
      static_cast<std::uint32_t>(rectangle.left));
  const auto window_height = std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(rectangle.bottom) -
      static_cast<std::uint32_t>(rectangle.top));
  if ((flags & 1U) == 0U) {
    if ((flags & 0x8000U) != 0U) {
      if (screen_width < rectangle.right) {
        rectangle.left = std::bit_cast<std::int32_t>(
            static_cast<std::uint32_t>(screen_width) -
            static_cast<std::uint32_t>(window_width));
      }
      if (screen_height < rectangle.bottom) {
        rectangle.top = std::bit_cast<std::int32_t>(
            static_cast<std::uint32_t>(screen_height) -
            static_cast<std::uint32_t>(window_height));
      }
    }
  } else {
    rectangle.left = (screen_width - window_width) / 2;
    rectangle.top = (screen_height - window_height) / 2;
  }
  move_window_entry(window, rectangle.left, rectangle.top, window_width,
                    window_height, 1);
}

WindowGeometrySnapshot window_geometry_snapshot() noexcept {
  return {
      read_renderer_u32(0x004b75b8U),
      read_renderer_u32(0x004ba220U),
      read_renderer_u32(0x004b9e08U),
  };
}

void release_surface(std::uint32_t surface_index) noexcept {
  const auto surface = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      read_renderer_u32(advance_address(0x004b9948U, surface_index))));
  const auto retained = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      read_renderer_u32(advance_address(0x004b78f8U, surface_index))));
  if (surface == nullptr || retained == nullptr) return;
  select_object(surface, retained);
  delete_object(reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      read_renderer_u32(advance_address(0x004b7750U, surface_index)))));
  delete_device_context(surface);
}

void destroy_renderer_surfaces() noexcept {
  if (read_renderer_u32(0x004b9948U) != 0U) {
    if (std::bit_cast<std::int32_t>(renderer_surface_count()) > 0) {
      for (std::uint32_t index = 0; index < renderer_surface_count(); ++index) {
        release_surface(index);
        write_renderer_u32(advance_address(0x004b9948U, index), 0U);
      }
    }
    const auto main_dc = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        read_renderer_u32(0x004b78e0U)));
    set_map_mode(main_dc, std::bit_cast<std::int32_t>(
                              read_renderer_u32(0x004ba3bcU)));
    select_object(main_dc, reinterpret_cast<void*>(static_cast<std::uintptr_t>(
                               read_renderer_u32(0x004ba218U))));
    select_object(main_dc, reinterpret_cast<void*>(static_cast<std::uintptr_t>(
                               read_renderer_u32(0x004b7a88U))));
    delete_object(reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        read_renderer_u32(0x004b9e00U))));
    delete_device_context(main_dc);
    delete_object(reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        read_renderer_u32(0x004b9e04U))));
  }

  const auto palette = read_renderer_u32(0x004b8bdcU);
  if (palette != 0U) {
    delete_object(reinterpret_cast<void*>(static_cast<std::uintptr_t>(palette)));
    write_renderer_u32(0x004b8bdcU, 0U);
  }
}

void terminate_renderer(std::uint32_t exit_code) noexcept {
  if (renderer_termination_state() != 0) return;
  window_procedure_storage() = 0;
  renderer_termination_state() = 1;
  write_renderer_u32(0x004b93b4U, exit_code);
  destroy_window(reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      read_surface_window(0x004bbe80U))));
  exit_process(exit_code);
}

std::uintptr_t window_proc_game_window_proc(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  const auto callback = window_procedure_storage();
  if (message < 6U) {
    if (message == 5U) {
      if (wparam == 1U) {
        window_proc_pending_state() = 1;
      } else if (wparam == 0U && window_proc_pending_state() != 0U) {
        window_proc_pending_state() = 0;
        resize_game_window(
            std::bit_cast<std::int32_t>(read_renderer_u32(0x004b75b8U)),
            std::bit_cast<std::int32_t>(read_renderer_u32(0x004ba220U)),
            read_renderer_u32(0x004b9e08U));
      }
    } else if (message == 2U) {
      destroy_renderer_surfaces();
      post_quit_message(std::bit_cast<std::int32_t>(
          read_renderer_u32(0x004b93b4U)));
      return 0;
    }
    return def_window_proc(window, message, wparam, lparam);
  }

  if (message < 0x10U) {
    if (message == 0xfU) {
      std::array<std::uint8_t, 0x40> paint{};
      auto* paint_dc = begin_paint(window, paint.data());
      const auto palette_value = read_renderer_u32(0x004b8bdcU);
      if (palette_value != 0U) {
        auto* palette = reinterpret_cast<void*>(
            static_cast<std::uintptr_t>(palette_value));
        select_palette(paint_dc, palette, 0);
        realize_palette(paint_dc);
      }
      std::uint32_t index = 0;
      const auto surface_count = renderer_surface_count();
      if (std::bit_cast<std::int32_t>(surface_count) > 0) {
        do {
          const auto surface_window = reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(read_surface_window(
                  0x004bbe80U + index * sizeof(std::uint32_t))));
          if (surface_window == window) break;
          ++index;
        } while (index < surface_count);
      }
      blend_surface_rectangle(
          static_cast<std::int32_t>(index), 0, 0,
          std::bit_cast<std::int32_t>(read_renderer_u32(
              advance_address(0x004b9220U, index))),
          std::bit_cast<std::int32_t>(read_renderer_u32(
              advance_address(0x004b9ae0U, index))));
      end_paint(window, paint.data());
      return 0;
    }
    if (message == 6U) {
      const auto activate_callback = window_callback_storage();
      if (activate_callback != 0U) {
        reinterpret_cast<void(__cdecl*)(std::int32_t)>(
            static_cast<std::uintptr_t>(activate_callback))(wparam != 0U ? 1 : 0);
      }
    } else if (message == 7U) {
      invalidate_rect(window, nullptr, 1);
      return 0;
    }
    return def_window_proc(window, message, wparam, lparam);
  }

  if (message < 0x15U) {
    window_procedure_storage() = callback;
    if (message != 0x14U) {
      if (message != 0x10U) {
        return def_window_proc(window, message, wparam, lparam);
      }
      if (window_procedure_storage() != 0U) {
        window_procedure_storage() = 0;
        reinterpret_cast<void(__cdecl*)()>(
            static_cast<std::uintptr_t>(callback))();
        window_procedure_storage() = callback;
      }
    }
    return 0;
  }

  if (message < 0x101U) {
    if (message != 0x100U) {
      if (message == 0x7eU) {
        rebuild_surface_palette(
            std::bit_cast<std::int32_t>(read_renderer_u32(0x004b8bd8U)),
            std::bit_cast<std::int32_t>(read_renderer_u32(0x004b9ad8U)));
      }
      return def_window_proc(window, message, wparam, lparam);
    }
    translate_key_to_input(static_cast<std::uint16_t>(wparam));
    return 0;
  }

  if (message == 0x102U) {
    enqueue_input_byte(static_cast<std::uint8_t>(wparam));
    return 0;
  }
  auto input_state = renderer_input_state();
  if (message == 0x201U) {
    input_state |= 1U;
  } else if (message == 0x202U) {
    input_state &= 0xfffffffeU;
  } else if (message == 0x204U) {
    input_state |= 2U;
  } else if (message == 0x205U) {
    input_state &= 0xfffffffdU;
  } else if (message == 0x30fU ||
             (message == 0x311U && wparam !=
                  reinterpret_cast<std::uintptr_t>(window))) {
    const auto legacy = read_renderer_u32(0x004b7db0U);
    const auto surface_count = renderer_surface_count();
    if (legacy != 0U && std::bit_cast<std::int32_t>(surface_count) > 0) {
      std::uint32_t surface = 0;
      do {
        const auto dc = reinterpret_cast<void*>(
            static_cast<std::uintptr_t>(read_renderer_u32(
                advance_address(0x004b9948U, surface))));
        set_dib_color_table(
            dc, 0, 256, renderer_bss_pointer(0x004b9548U, 0x400));
        ++surface;
      } while (surface < surface_count);
    }
    auto* dc = get_device_context(window);
    const auto palette_value = read_renderer_u32(0x004b8bdcU);
    auto* palette = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(palette_value));
    if (palette_value != 0U) {
      select_palette(dc, palette, 0);
    }
    const auto realized = realize_palette(dc);
    release_device_context(window, dc);
    if (realized != 0U) {
      invalidate_rect(window, nullptr, 1);
      return realized;
    }
    return 0;
  } else {
    return def_window_proc(window, message, wparam, lparam);
  }
  set_renderer_input_state(input_state);
  return def_window_proc(window, message, wparam, lparam);
}

void initialize_renderer_surfaces() noexcept {
  const std::uint32_t original_index = selected_surface_index();
  const std::uint32_t count = renderer_surface_count();
  const std::uint32_t fill_count = count & 0x3fffffffU;
  if (std::bit_cast<std::int32_t>(count) > 0) {
    for (std::uint32_t index = 0; index < fill_count; ++index) {
      write_renderer_u32(advance_address(0x004b8278U, index), 0x0fU);
      write_renderer_u32(advance_address(0x004b8408U, index), 0x10U);
      write_renderer_u32(advance_address(0x004b80e8U, index), 0x1fU);
      write_renderer_u32(advance_address(0x004b93b8U, index), 0x10U);
      write_renderer_u32(advance_address(0x004b9c70U, index), 0x1fU);
      write_renderer_u32(advance_address(0x004b75c0U, index), 0U);
      write_renderer_u32(advance_address(0x004ba3e0U, index), 0U);
      write_renderer_u32(advance_address(0x004ba228U, index), 4U);
      write_renderer_u32(advance_address(0x004b88b8U, index), 3U);
      write_renderer_u32(advance_address(0x004b7a90U, index), 0U);
      write_renderer_u32(advance_address(0x004b7c20U, index), 0U);
    }

    for (std::uint32_t index = 0; index < fill_count; ++index) {
      const std::uint32_t width =
          read_renderer_u32(advance_address(0x004b9220U, index));
      const std::uint32_t height =
          read_renderer_u32(advance_address(0x004b9ae0U, index));
      const std::uint32_t right = width - 1U;
      const std::uint32_t bottom = height - 1U;
      write_renderer_u32(advance_address(0x004b8be0U, index * 4U), 0U);
      write_renderer_u32(advance_address(0x004b8be4U, index * 4U), 0U);
      write_renderer_u32(advance_address(0x004b8be8U, index * 4U), right);
      write_renderer_u32(advance_address(0x004b8becU, index * 4U), bottom);
      write_clip_u32(advance_address(0x004bd120U, index * 4U), 0U);
      write_clip_u32(advance_address(0x004bd124U, index * 4U), 0U);
      write_clip_u32(advance_address(0x004bd128U, index * 4U), right);
      write_clip_u32(advance_address(0x004bd12cU, index * 4U), bottom);
      write_renderer_u32(advance_address(0x004b7dc8U, index), width);
      write_renderer_u32(advance_address(0x004b7f58U, index), height);
      write_renderer_u32(advance_address(0x004b8598U, index * 2U), 0U);
      write_renderer_u32(advance_address(0x004b859cU, index * 2U), 0U);
    }
  }

  set_renderer_input_state(0U);
  write_renderer_u32(0x004ba210U, 0U);
  clear_input_queue();

  if (std::bit_cast<std::int32_t>(count) > 0) {
    for (std::uint32_t index = 0;
         index < renderer_surface_count(); ++index) {
      select_surface_draw_base(
          std::bit_cast<std::int32_t>(index));
      refresh_surface_rectangle();
    }
  }
  select_surface_draw_base(
      std::bit_cast<std::int32_t>(original_index));
  show_window(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          read_surface_window(0x004bbe80U))),
      5);
}

bool update_surface_frame_counter(
    std::int32_t operation) noexcept {
  const auto read_counter = []() noexcept {
    return std::bit_cast<std::int32_t>(surface_frame_counter());
  };
  if (operation == 1) {
    if (read_counter() <= 0) return false;
    surface_frame_counter() =
        static_cast<std::uint32_t>(read_counter() - 1);
    if (surface_frame_counter() != 0U) return true;

    const auto index = selected_surface_index();
    const auto word_offset =
        index * static_cast<std::uint32_t>(sizeof(std::uint32_t));
    blend_surface_rectangle(
        static_cast<std::int32_t>(index),
        std::bit_cast<std::int32_t>(read_renderer_u32(
            0x004b7dc8U + word_offset)),
        std::bit_cast<std::int32_t>(read_renderer_u32(
            0x004b7f58U + word_offset)),
        std::bit_cast<std::int32_t>(read_renderer_u32(
            0x004b7a90U + word_offset)),
        std::bit_cast<std::int32_t>(read_renderer_u32(
            0x004b7c20U + word_offset)));
    const auto surface_width = read_renderer_u32(
        advance_address(0x004b9220U, index));
    const auto surface_height = read_renderer_u32(
        advance_address(0x004b9ae0U, index));
    write_renderer_u32(0x004b7c20U + word_offset, 0U);
    write_renderer_u32(0x004b7a90U + word_offset, 0U);
    write_renderer_u32(0x004b7dc8U + word_offset, surface_width);
    write_renderer_u32(0x004b7f58U + word_offset, surface_height);
  } else {
    surface_frame_counter() = static_cast<std::uint32_t>(read_counter() + 1);
  }
  return read_counter() > 0;
}

namespace {

std::int32_t add_wrapped(std::int32_t left, std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

std::int32_t subtract_wrapped(std::int32_t left,
                              std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) - static_cast<std::uint32_t>(right));
}

}  // namespace

void add_surface_dirty_rectangle(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height) noexcept {
  if (width == 0 || height == 0) return;
  if (surface_frame_counter() == 0) {
    blend_surface_rectangle(
        static_cast<std::int32_t>(selected_surface_index()), x, y, width, height);
    return;
  }

  const std::uint32_t offset = selected_surface_index() * sizeof(std::uint32_t);
  const std::uint32_t width_address = 0x004b7a90U + offset;
  const std::uint32_t x_address = 0x004b7dc8U + offset;
  std::int32_t current_width =
      std::bit_cast<std::int32_t>(read_renderer_u32(width_address));
  std::int32_t current_x =
      std::bit_cast<std::int32_t>(read_renderer_u32(x_address));
  if (current_width == 0) {
    write_renderer_u32(width_address, std::bit_cast<std::uint32_t>(width));
    write_renderer_u32(x_address, std::bit_cast<std::uint32_t>(x));
  } else {
    const std::int32_t current_right = add_wrapped(current_x, current_width);
    const std::int32_t incoming_right = add_wrapped(x, width);
    if (incoming_right > current_right) {
      current_width = subtract_wrapped(incoming_right, current_x);
      write_renderer_u32(width_address,
                         std::bit_cast<std::uint32_t>(current_width));
    }
    if (x < current_x) {
      current_width = add_wrapped(current_width,
                                  subtract_wrapped(current_x, x));
      write_renderer_u32(x_address, std::bit_cast<std::uint32_t>(x));
      write_renderer_u32(width_address,
                         std::bit_cast<std::uint32_t>(current_width));
    }
  }

  const std::uint32_t height_address = 0x004b7c20U + offset;
  const std::uint32_t y_address = 0x004b7f58U + offset;
  std::int32_t current_height =
      std::bit_cast<std::int32_t>(read_renderer_u32(height_address));
  std::int32_t current_y =
      std::bit_cast<std::int32_t>(read_renderer_u32(y_address));
  if (current_height == 0) {
    write_renderer_u32(height_address,
                       std::bit_cast<std::uint32_t>(height));
    write_renderer_u32(y_address, std::bit_cast<std::uint32_t>(y));
  } else {
    const std::int32_t current_bottom = add_wrapped(current_y, current_height);
    const std::int32_t incoming_bottom = add_wrapped(y, height);
    if (incoming_bottom > current_bottom) {
      current_height = subtract_wrapped(incoming_bottom, current_y);
      write_renderer_u32(height_address,
                         std::bit_cast<std::uint32_t>(current_height));
    }
    if (y < current_y) {
      current_height = add_wrapped(current_height,
                                   subtract_wrapped(current_y, y));
      write_renderer_u32(y_address, std::bit_cast<std::uint32_t>(y));
      write_renderer_u32(height_address,
                         std::bit_cast<std::uint32_t>(current_height));
    }
  }
}

void select_surface_draw_base(std::int32_t surface_index) noexcept {
  if (surface_index >= std::bit_cast<std::int32_t>(renderer_surface_count())) return;
  selected_surface_index() = static_cast<std::uint32_t>(surface_index);
  const std::uint32_t object_value = read_renderer_u32(
      0x004b7750U + static_cast<std::uint32_t>(surface_index) *
                        sizeof(std::uint32_t));
  std::array<std::uint8_t, 24> bitmap{};
  const auto bits = get_object_bits(reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(object_value)), bitmap.data());
  write_renderer_u32(
      0x004ba21cU,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(bits)));
}

void refresh_selected_surface() noexcept {
  select_surface_draw_base(0);
  refresh_surface_rectangle();
}

SurfaceUpdateSnapshot surface_update_snapshot() noexcept {
  const std::uint32_t index = selected_surface_index();
  const std::uint32_t offset = index * sizeof(std::uint32_t);
  return {
      index,
      surface_frame_counter(),
      window_proc_pending_state(),
      read_renderer_u32(0x004b7db0U),
      read_renderer_u32(0x004b9948U + offset),
      read_surface_window(0x004bbe80U + offset),
      read_renderer_u32(0x004b8bdcU),
      std::bit_cast<std::int32_t>(read_renderer_u32(0x004b7dc8U + offset)),
      std::bit_cast<std::int32_t>(read_renderer_u32(0x004b7f58U + offset)),
      std::bit_cast<std::int32_t>(read_renderer_u32(0x004b7a90U + offset)),
      std::bit_cast<std::int32_t>(read_renderer_u32(0x004b7c20U + offset)),
      read_renderer_u32(0x004ba21cU)};
}

SurfaceInitializationSnapshot surface_initialization_snapshot() noexcept {
  SurfaceInitializationSnapshot snapshot{};
  snapshot.selected_index = selected_surface_index();
  snapshot.surface_count = renderer_surface_count();
  snapshot.draw_base = read_renderer_u32(0x004ba21cU);
  snapshot.state_surface_initialization_snapshot_slot_1 = renderer_input_state();
  snapshot.state_surface_initialization_snapshot_slot_2 = read_renderer_u32(0x004ba210U);
  for (std::size_t index = 0; index < kSurfaceSnapshotCapacity; ++index) {
    const auto word = static_cast<std::uint32_t>(index);
    snapshot.widths[index] =
        read_renderer_u32(advance_address(0x004b9220U, word));
    snapshot.heights[index] =
        read_renderer_u32(advance_address(0x004b9ae0U, word));
    snapshot.modes[index] =
        read_renderer_u32(advance_address(0x004b88b8U, word));
    snapshot.masks[index] =
        read_renderer_u32(advance_address(0x004b8278U, word));
    snapshot.primary_states[index] =
        read_renderer_u32(advance_address(0x004ba3e0U, word));
    snapshot.secondary_states[index] =
        read_renderer_u32(advance_address(0x004b75c0U, word));
    snapshot.primary_colors[index] =
        read_renderer_u32(advance_address(0x004b9c70U, word));
    snapshot.primary_tails[index] =
        read_renderer_u32(advance_address(0x004b93b8U, word));
    snapshot.secondary_colors[index] =
        read_renderer_u32(advance_address(0x004b80e8U, word));
    snapshot.secondary_tails[index] =
        read_renderer_u32(advance_address(0x004b8408U, word));
    snapshot.dirty_x[index] =
        read_renderer_u32(advance_address(0x004b7dc8U, word));
    snapshot.dirty_y[index] =
        read_renderer_u32(advance_address(0x004b7f58U, word));
    snapshot.dirty_width[index] =
        read_renderer_u32(advance_address(0x004b7a90U, word));
    snapshot.dirty_height[index] =
        read_renderer_u32(advance_address(0x004b7c20U, word));
    snapshot.objects_surface_initialization_snapshot[index] =
        read_renderer_u32(advance_address(0x004b7750U, word));
    snapshot.surfaces[index] =
        read_renderer_u32(advance_address(0x004b9948U, word));
    snapshot.windows[index] =
        read_surface_window(advance_address(0x004bbe80U, word));
    snapshot.offsets_x[index] =
        read_renderer_u32(advance_address(0x004b8598U, word * 2U));
    snapshot.offsets_y[index] =
        read_renderer_u32(advance_address(0x004b859cU, word * 2U));
    snapshot.clip_left[index] =
        read_clip_u32(advance_address(0x004bd120U, word * 4U));
    snapshot.clip_top[index] =
        read_clip_u32(advance_address(0x004bd124U, word * 4U));
    snapshot.clip_right[index] =
        read_clip_u32(advance_address(0x004bd128U, word * 4U));
    snapshot.clip_bottom[index] =
        read_clip_u32(advance_address(0x004bd12cU, word * 4U));
    snapshot.rect_x[index] =
        read_renderer_u32(advance_address(0x004b8be0U, word * 4U));
    snapshot.rect_y[index] =
        read_renderer_u32(advance_address(0x004b8be4U, word * 4U));
    snapshot.rect_width[index] =
        read_renderer_u32(advance_address(0x004b8be8U, word * 4U));
    snapshot.rect_height[index] =
        read_renderer_u32(advance_address(0x004b8becU, word * 4U));
    snapshot.values[index] =
        read_renderer_u32(advance_address(0x004ba228U, word));
    snapshot.retained_objects[index] =
        read_renderer_u32(advance_address(0x004b78f8U, word));
    snapshot.vertical_orientations[index] =
        read_renderer_u32(advance_address(0x004b8a48U, word));
    snapshot.height_deltas[index] =
        read_renderer_u32(advance_address(0x004ba570U, word));
  }
  snapshot.main_device_context = read_renderer_u32(0x004b78e0U);
  snapshot.main_map_mode = read_renderer_u32(0x004ba3bcU);
  snapshot.main_selected_0 = read_renderer_u32(0x004ba218U);
  snapshot.main_selected_1 = read_renderer_u32(0x004b7a88U);
  snapshot.main_object_0 = read_renderer_u32(0x004b9e00U);
  snapshot.main_object_1 = read_renderer_u32(0x004b9e04U);
  snapshot.palette_palette_snapshot = read_renderer_u32(0x004b8bdcU);
  const auto input_queue = input_queue_state_snapshot();
  snapshot.input_queue_count = input_queue.count;
  snapshot.input_queue_write = input_queue.write_index;
  snapshot.input_queue_read = input_queue.read_index;
  snapshot.input_queue_values = input_queue.values;
  return snapshot;
}

RendererSetupSnapshot renderer_setup_snapshot() noexcept {
  RendererSetupSnapshot snapshot{};
  snapshot.selected_index = selected_surface_index();
  snapshot.surface_count = renderer_surface_count();
  snapshot.draw_base = read_renderer_u32(0x004ba21cU);
  snapshot.main_device_context = read_renderer_u32(0x004b78e0U);
  snapshot.main_map_mode = read_renderer_u32(0x004ba3bcU);
  snapshot.main_selected_0 = read_renderer_u32(0x004ba218U);
  snapshot.main_selected_1 = read_renderer_u32(0x004b7a88U);
  snapshot.main_object_0 = read_renderer_u32(0x004b9e00U);
  snapshot.main_object_1 = read_renderer_u32(0x004b9e04U);
  snapshot.palette_palette_snapshot = read_renderer_u32(0x004b8bdcU);
  snapshot.legacy_palette_mode = read_renderer_u32(0x004b7db0U);
  for (std::size_t index = 0; index < kSurfaceSnapshotCapacity; ++index) {
    const auto word = static_cast<std::uint32_t>(index);
    snapshot.objects_surface_initialization_snapshot[index] =
        read_renderer_u32(advance_address(0x004b7750U, word));
    snapshot.retained[index] =
        read_renderer_u32(advance_address(0x004b78f8U, word));
    snapshot.surfaces[index] =
        read_renderer_u32(advance_address(0x004b9948U, word));
  }
  std::memcpy(snapshot.pre_renderer_state.data(),
              pre_renderer_state_data(), pre_renderer_state.size());
  std::memcpy(snapshot.text_metrics.data(), text_metrics_data(),
              snapshot.text_metrics.size());
  return snapshot;
}

std::uint8_t* pre_renderer_state_address(
    std::uint32_t address, std::size_t size) noexcept {
  return pre_renderer_state_pointer(address, size);
}

PaletteSnapshot palette_snapshot() noexcept {
  PaletteSnapshot snapshot{};
  snapshot.palette_palette_snapshot = read_renderer_u32(0x004b8bdcU);
  snapshot.range_first = read_renderer_u32(0x004b8bd8U);
  snapshot.range_count = read_renderer_u32(0x004b9ad8U);
  snapshot.legacy_palette_mode =
      read_renderer_u32(0x004b7db0U);
  snapshot.surface_count = renderer_surface_count();
  for (std::size_t index = 0; index < snapshot.palette_block.size();
       ++index) {
    snapshot.palette_block[index] = read_renderer_u8(
        0x004b9548U + static_cast<std::uint32_t>(index));
    snapshot.native_entries[index] = read_renderer_u8(
        0x004b9e10U + static_cast<std::uint32_t>(index));
  }
  return snapshot;
}

void expand_draw_palette(
    std::uint32_t ignored, std::int32_t count,
    const std::uint8_t* source) noexcept {
  (void)ignored;
  draw_palette_count_storage() = std::bit_cast<std::uint32_t>(count);
  if (read_renderer_u32(advance_address(0x004b88b8U, selected_surface_index())) != 7U) {
    std::uint32_t remaining =
        static_cast<std::uint32_t>(count) << 2U;
    std::size_t source_offset = 0;
    std::size_t destination_offset = 0;
    while (remaining != 0) {
      const std::uint8_t packed = source[source_offset++];
      draw_palette_data()[destination_offset++] =
          static_cast<std::uint8_t>((packed >> 4U) + 0x10U);
      draw_palette_data()[destination_offset++] =
          static_cast<std::uint8_t>((packed & 0x0fU) + 0x10U);
      --remaining;
    }
    return;
  }
  const std::uint32_t byte_count =
      static_cast<std::uint32_t>(count) << 3U;
  if (byte_count != 0) {
    move_bytes_notice_record_text_dependencies(
        draw_palette_data(), source, byte_count);
  }
}

void expand_palette_bitmask(std::uint32_t bits) noexcept {
  const std::uint32_t index = selected_surface_index();
  const std::uint32_t mode =
      read_renderer_u32(advance_address(0x004ba3e0U, index));
  const std::uint32_t primary =
      read_renderer_u32(advance_address(0x004b9c70U, index));
  const std::uint32_t tail =
      read_renderer_u32(advance_address(0x004b93b8U, index));
  const std::uint32_t set_value = mode == 5U ? tail : primary;
  const std::uint32_t clear_value = mode == 5U
      ? primary
      : (mode == 4U ? 0U : tail);
  for (std::uint32_t bit = 0; bit < 16U; ++bit) {
    const auto address = 0x004b78e8U + bit;
    const auto offset =
        static_cast<std::size_t>(address - kRendererBssBase);
    renderer_bss_data()[offset] = static_cast<std::uint8_t>(
        (bits & 0x8000U) != 0U ? set_value : clear_value);
    bits <<= 1U;
  }
}

void reset_differential_draw_palette_state() noexcept {
  std::memset(draw_palette_data(), 0, draw_palette_block.size());
  draw_palette_count_storage() = 0;
}

void clear_text_conversion_state() noexcept {
  std::memset(text_conversion_data(), 0, text_conversion_block.size());
  code_page_storage() = 0;
  wide_encoding_storage() = 0;
  locale_storage() = 0;
  lead_byte_one_storage() = 0;
  lead_byte_two_storage() = 0;
  lead_byte_three_storage() = 0;
}

std::uint8_t text_conversion_byte(std::size_t index) noexcept {
  return index < text_conversion_block.size() ? text_conversion_data()[index]
                                               : 0;
}

std::uint8_t text_case_mapping_byte(std::size_t index) noexcept {
  return index < text_case_mapping.size() ? text_case_mapping_data()[index]
                                           : 0;
}

std::uint32_t text_conversion_api_mode() noexcept {
  return text_string_type_api_storage();
}

void set_text_conversion_api_mode(std::uint32_t value) noexcept {
  text_string_type_api_storage() = value;
}

std::uint32_t text_case_api_mode() noexcept {
  return text_mapping_api_storage();
}

void set_text_case_api_mode(std::uint32_t value) noexcept {
  text_mapping_api_storage() = value;
}

std::uint32_t text_conversion_code_page() noexcept {
  return map_code_page_storage();
}

void set_text_conversion_code_page(std::uint32_t value) noexcept {
  map_code_page_storage() = value;
}

void set_differential_global_value(std::uint32_t address,
                                   std::uint32_t value) noexcept {
  constexpr std::uint32_t action_record_base = 0x004a1b68U;
  constexpr std::size_t action_record_bytes = 0x200U * 0x48U;
  auto& object_storage = object_table_storage();
  if (address >= action_record_base &&
      address - action_record_base <= action_record_bytes - sizeof(value)) {
    if (native_image_is_mapped()) {
      std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
      return;
    }
    const auto offset = static_cast<std::size_t>(
        (action_record_base - kObjectTableStorageBase) +
        (address - action_record_base));
    std::memcpy(object_storage.data() + offset, &value, sizeof(value));
    return;
  }
  if (address >= kUnitRecordBase &&
      address - kUnitRecordBase <=
          kUnitRecordStride * kUnitRecordCount - sizeof(value)) {
    if (native_image_is_mapped()) {
      std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
      return;
    }
    const auto offset = static_cast<std::size_t>(
        address - kUnitRecordBase);
    std::memcpy(unit_records.data() + offset, &value, sizeof(value));
    return;
  }
  if (address >= 0x004b0770U &&
      address - 0x004b0770U <=
          configuration_storage().size() - sizeof(value)) {
    if (address == 0x004b0770U || address == 0x004b0772U) {
      const auto word = static_cast<std::uint16_t>(value);
      std::memcpy(configuration_storage().data() +
                      (address - 0x004b0770U),
                  &word, sizeof(word));
      return;
    }
    std::memcpy(configuration_storage().data() +
                    (address - 0x004b0770U),
                &value, sizeof(value));
    return;
  }
  if (address >= 0x004b3d08U &&
      address - 0x004b3d08U <= 0x12U - sizeof(value)) {
    set_differential_fixed_condition_value(address, value);
    return;
  }
  if (address == 0x0048baecU) {
    map_resource_selection_storage() = value;
    return;
  }
  if (address == 0x00497738U) {
    state_flag_storage() = value;
    return;
  }
  if (address == 0x0049ceb4U) {
    map_origin_x_storage() = static_cast<std::uint16_t>(value);
    return;
  }
  if (address == 0x0049ceb6U) {
    map_origin_y_storage() = static_cast<std::uint16_t>(value);
    return;
  }
  if (address == 0x004b68c8U) {
    set_differential_native_object_value(address, value);
    return;
  }
  if (address == 0x004ba3b8U) {
    set_renderer_input_state(value);
    return;
  }
  if (address == 0x00498074U) {
    selected_status_object_count_storage() =
        static_cast<std::uint16_t>(value);
    return;
  }
  if ((address >= 0x00498060U && address < 0x0049806fU) ||
      (address >= 0x0049cf68U && address < 0x0049ef68U) ||
      address == 0x0049cee4U) {
    set_differential_game_status_value(address, value);
    return;
  }
  if ((address >= 0x0049efb0U && address < 0x0049efbfU) ||
      (address >= 0x0049159aU && address < 0x0049179aU) ||
      (address >= 0x004b6cf0U && address < 0x004b74f0U)) {
    set_differential_game_lookup_value(address, value);
    return;
  }
  if (address >= 0x004b6930U && address < 0x004b69a9U) {
    set_differential_fixed_six_stride_value(address, value);
    return;
  }
  if (address >= 0x00492f38U && address < 0x00492f82U) {
    set_differential_fixed_text_layout_value(address, value);
    return;
  }
  if (address >= 0x004ba3c0U && address < 0x004ba3e0U) {
    set_differential_input_queue_value(address, value);
    return;
  }
  if (renderer_bss_contains(address, sizeof(value))) {
    write_renderer_u32(address, value);
    return;
  }
  if (surface_window_contains(address, sizeof(value))) {
    write_surface_window(address, value);
    return;
  }
  if (clip_bss_contains(address, sizeof(value))) {
    write_clip_u32(address, value);
    return;
  }
  if (address >= kTextConversionBlockBase &&
      address - kTextConversionBlockBase <=
          kTextConversionBlockSize - sizeof(value)) {
    const auto offset = static_cast<std::size_t>(
        address - kTextConversionBlockBase);
    std::memcpy(text_conversion_data() + offset, &value, sizeof(value));
    return;
  }
  if (address >= kTextCaseMappingBase &&
      address - kTextCaseMappingBase <=
          text_case_mapping.size() - sizeof(value)) {
    const auto offset = static_cast<std::size_t>(
        address - kTextCaseMappingBase);
    std::memcpy(text_case_mapping_data() + offset, &value, sizeof(value));
    return;
  }
  if (pre_renderer_state_contains(address, sizeof(value))) {
    const auto offset = static_cast<std::size_t>(
        address - kPreRendererStateBase);
    std::memcpy(pre_renderer_state_data() + offset, &value, sizeof(value));
    return;
  }
  if (address >= kTextMetricsBase &&
      address - kTextMetricsBase <= kTextMetricsSize - sizeof(value)) {
    const auto offset = static_cast<std::size_t>(address - kTextMetricsBase);
    std::memcpy(text_metrics_data() + offset, &value, sizeof(value));
    return;
  }
  if (draw_palette_contains(address, sizeof(value))) {
    write_draw_palette_u32(address, value);
    return;
  }
  switch (address) {
    case 0x0048ecd4U: random_state_storage() = value; break;
    case 0x004abf9cU: transition_state_storage() = value; break;
    case 0x004ae4c0U: consumed_state_storage() = value; break;
    case 0x00497ae0U: avi_mci_device_storage() = static_cast<std::uint16_t>(value); break;
    case 0x00498070U: action_slot_mask_storage() = value; break;
    case 0x004b0770U:
      write_global_set_status_flag_write_and_restore(static_cast<std::uint16_t>(value));
      break;
    case 0x004b0772U:
      write_global_word(static_cast<std::uint16_t>(value));
      break;
    case 0x004b422cU:
      coordinate_width_storage() = static_cast<std::uint8_t>(value);
      coordinate_height_storage() = static_cast<std::uint8_t>(value >> 8U);
      break;
    case 0x004b422dU: coordinate_height_storage() = static_cast<std::uint8_t>(value); break;
    case 0x004b2c28U: default_byte_storage() = static_cast<std::uint8_t>(value); break;
    case 0x004b4230U: global_flags_storage() = static_cast<std::uint8_t>(value); break;
    case 0x004ac63cU:
      write_global_byte_set_startup_mode_slot_1(
          static_cast<std::uint8_t>(value));
      break;
    case 0x004bcc3cU: palette_stretch_storage() = static_cast<std::uint8_t>(value); break;
    case 0x004bccd0U: map_code_page_storage() = value; break;
    case 0x004bd004U: resolve_code_page_storage() = value; break;
    case 0x004bd044U: selected_surface_index() = value; break;
    case 0x004b3d10U: set_flag_word(value); break;
    case 0x004bc010U: window_callback_storage() = static_cast<std::uintptr_t>(value); break;
    case 0x004bc014U: window_procedure_storage() = static_cast<std::uintptr_t>(value); break;
    case 0x004bc018U: surface_frame_counter() = value; break;
    case 0x004bc028U: renderer_surface_count() = value; break;
    case 0x004bc02cU: window_proc_pending_state() = value; break;
    case 0x004bc030U: renderer_termination_state() = value; break;
    case 0x004bcff0U: code_page_storage() = value; break;
    case 0x004bd884U: wide_encoding_storage() = value; break;
    case 0x004bcff4U: locale_storage() = value; break;
    case 0x004bcff8U: lead_byte_one_storage() = value; break;
    case 0x004bcffcU: lead_byte_two_storage() = value; break;
    case 0x004bd000U: lead_byte_three_storage() = value; break;
    case 0x004bd018U: text_mapping_api_storage() = value; break;
    case 0x004bd020U: text_string_type_api_storage() = value; break;
    case 0x004bc01cU:
    case 0x004bc020U:
    case 0x004bc024U:
      set_differential_input_queue_value(address, value);
      break;
    default: break;
  }
}

std::uint8_t global_byte_default_result() noexcept {
  return default_byte_storage();
}

void set_global_byte_default_store_selected(std::uint8_t value) noexcept {
  default_byte_storage() = value;
}

std::uint8_t global_byte_default_global_flags() noexcept {
  return global_flags_storage();
}

void set_global_byte_run(std::uint8_t value) noexcept {
  global_flags_storage() = value;
}

void set_map_view_origin(std::uint16_t x,
                                       std::uint16_t y) noexcept {
  map_origin_x_storage() = x;
  map_origin_y_storage() = y;
}

std::array<std::uint32_t, 3> menu_reset_values() noexcept {
  return menu_reset_values_storage_ref();
}

void set_menu_reset_values(
    std::uint32_t value_set_menu_reset_values_slot_1, std::uint32_t value_set_menu_reset_values_slot_2,
    std::uint32_t value_set_menu_reset_values_slot_3) noexcept {
  menu_reset_values_storage_ref() = {
      value_set_menu_reset_values_slot_1, value_set_menu_reset_values_slot_2, value_set_menu_reset_values_slot_3};
}

std::uint8_t* differential_unit_record(
    std::uint32_t index) noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(kUnitRecordBase) +
        static_cast<std::size_t>(index) * kUnitRecordStride);
  }
  if (index == kUnitRecordCount) {
    return boundary_unit_record.data();
  }
  const auto offset = static_cast<std::size_t>(
      index * kUnitRecordStride);
  return offset < unit_records.size()
      ? unit_records.data() + offset
      : nullptr;
}

std::uint8_t* differential_action_record(
    std::uint32_t index) noexcept {
  constexpr std::uint32_t action_record_base = 0x004a1b68U;
  constexpr std::uint64_t action_record_stride = 0x48U;
  constexpr std::uint64_t action_record_count = 0x200U;
  if (static_cast<std::uint64_t>(index) >= action_record_count) {
    return nullptr;
  }
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(action_record_base) +
        static_cast<std::uint64_t>(index) * action_record_stride);
  }
  const auto offset = static_cast<std::uint64_t>(
      action_record_base - kObjectTableStorageBase) +
      static_cast<std::uint64_t>(index) * action_record_stride;
  auto& storage = object_table_storage();
  return offset + action_record_stride <= storage.size()
      ? storage.data() + offset : nullptr;
}

const std::uint8_t* differential_unit_records(
    std::size_t& byte_count) noexcept {
  byte_count = kUnitRecordStride * kUnitRecordCount;
  return native_image_is_mapped()
      ? reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(kUnitRecordBase))
      : unit_records.data();
}

void seed_differential_unit_records(std::uint8_t value) noexcept {
  if (native_image_is_mapped()) {
    std::memset(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(kUnitRecordBase)),
        value, kUnitRecordStride * kUnitRecordCount);
    return;
  }
  unit_records.fill(value);
  boundary_unit_record.fill(value);
}

std::uint8_t* differential_global_object_default_camera(
    std::size_t& byte_count) noexcept {
  byte_count = global_object_differential_global_object_slot_1.size();
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(0x004B4250U));
  }
  return global_object_differential_global_object_slot_1.data();
}

std::uint8_t* differential_global_object_default_refresh_fixed_object(
    std::size_t& byte_count) noexcept {
  byte_count = global_object_differential_global_object_slot_2.size();
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(0x004B6C78U));
  }
  return global_object_differential_global_object_slot_2.data();
}

std::uint8_t* differential_global_object_dispatch_action_command(
    std::size_t& byte_count) noexcept {
  byte_count = global_object_differential_global_object_slot_3.size();
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(0x004B5DF0U));
  }
  return global_object_differential_global_object_slot_3.data();
}

GlobalStateSnapshot global_state_snapshot() noexcept {
  return {static_cast<std::uint32_t>(window_procedure_storage()), clear_global_storage(), random_state_storage(), exchange_global_storage(),
          clear_initialization_one_storage(), transition_state_storage(), clear_initialization_two_storage(), selected_status_object_count_storage(), consumed_state_storage(),
          avi_mci_device_storage(), resource_mode_storage(), palette_holder_storage(), *fixed_owned_handle(),
          fixed_sound_storage()[0], fixed_sound_storage()[1],
          read_global_pulse_status_mask(),
          read_global_word(),
          fixed_container_state(kNativeMapContainer,
                                global_global_state_snapshot_slot_1),
          fixed_container_state(kNativeUnitSpriteContainer,
                                global_global_state_snapshot_slot_2),
          scene_status_mode_storage(),
          fixed_container_state(kNativeUnitTileContainer,
                                global_global_state_snapshot_slot_3),
          fixed_container_state(kNativeActionBlockContainer,
                                global_global_state_snapshot_slot_4),
          fixed_container_state(kNativeGridContainer,
                                global_global_state_snapshot_slot_5),
          fixed_container_state(kNativeImageContainer,
                                global_global_state_snapshot_slot_6),
          fixed_container_state(kNativeStreamContainer,
                                global_global_state_snapshot_slot_7),
          fixed_container_state(kNativeTextureContainer,
                                global_global_state_snapshot_slot_8),
          fixed_container_state(kNativePrimaryBuffer,
                                global_global_state_snapshot_slot_9),
          fixed_container_state(kNativePanelBuffer,
                                global_global_state_snapshot_slot_10),
          action_slot_mask_storage(), coordinate_width_storage(),
          coordinate_height_storage(), read_global_byte_render_status_in_mode_two(),
          palette_stretch_storage(), map_code_page_storage(),
          resolve_code_page_storage(),
          read_renderer_u32(0x004b93b4U), renderer_termination_state(),
          renderer_surface_count(), window_proc_pending_state(),
          map_origin_x_storage(), map_origin_y_storage(),
          map_resource_selection_storage(), state_flag_storage(),
          fixed_six_stride_state_snapshot(),
          fixed_text_layout_state_snapshot()};
}

std::uint32_t map_resource_selection() noexcept {
  return map_resource_selection_storage();
}

void set_map_resource_selection(std::uint32_t value) noexcept {
  map_resource_selection_storage() = value;
}

std::uint32_t state_flag() noexcept {
  return state_flag_storage();
}

void set_state_flag(std::uint32_t value) noexcept {
  state_flag_storage() = value;
}

std::uint8_t action_route_activity() noexcept {
  return action_route_activity_storage();
}

void set_action_route_activity(std::uint8_t value) noexcept {
  action_route_activity_storage() = value;
}

std::uint32_t flag_word() noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, fixed_condition_state() + 0x08U,
              sizeof(value));
  return value;
}

void set_flag_word(std::uint32_t value) noexcept {
  std::memcpy(fixed_condition_state() + 0x08U, &value,
              sizeof(value));
}

RendererGlobalSnapshot renderer_global_state_snapshot() noexcept {
  const std::uint32_t index = selected_surface_index();
  std::array<std::uint8_t, 0xC0> palette_values{};
  std::array<std::uint8_t, 0x101> conversion_values{};
  std::array<std::uint8_t, 0x100> case_values{};
  std::memcpy(palette_values.data(), draw_palette_data(),
              palette_values.size());
  std::memcpy(conversion_values.data(), text_conversion_data(),
              conversion_values.size());
  std::memcpy(case_values.data(), text_case_mapping_data(),
              case_values.size());
  return {index,
          read_renderer_u32(advance_address(0x004b9220U, index)),
          read_renderer_u32(advance_address(0x004b9ae0U, index)),
          read_renderer_u32(advance_address(0x004b88b8U, index)),
          read_renderer_u32(advance_address(0x004b8278U, index)),
          read_renderer_u32(advance_address(0x004ba3e0U, index)),
          read_renderer_u32(advance_address(0x004b75c0U, index)),
          read_renderer_u32(advance_address(0x004b9c70U, index)),
          read_renderer_u32(advance_address(0x004b93b8U, index)),
          read_renderer_u32(advance_address(0x004b80e8U, index)),
          read_renderer_u32(advance_address(0x004b8408U, index)),
          read_clip_u32(advance_address(0x004bd120U, index * 4U)),
          read_clip_u32(advance_address(0x004bd124U, index * 4U)),
          read_clip_u32(advance_address(0x004bd128U, index * 4U)),
          read_clip_u32(advance_address(0x004bd12cU, index * 4U)),
          read_renderer_u32(advance_address(0x004b8a48U, index)),
          read_renderer_u32(0x004ba21cU),
          palette_values,
          draw_palette_count_storage(),
          conversion_values,
          code_page_storage(),
          wide_encoding_storage(),
          locale_storage(),
          lead_byte_one_storage(),
          lead_byte_two_storage(),
          lead_byte_three_storage(),
          case_values,
          text_mapping_api_storage(),
          text_string_type_api_storage(),
          palette_bitmask_snapshot()};
}

std::uint32_t renderer_handoff_value() noexcept {
  return native_image_is_mapped()
      ? *reinterpret_cast<const std::uint32_t*>(kNativeRendererHandoff)
      : renderer_handoff_state;
}

std::uint8_t renderer_finalization_flags() noexcept {
  return native_image_is_mapped()
      ? *reinterpret_cast<const std::uint8_t*>(
            kNativeRendererFinalizationFlags)
      : renderer_finalization_flag_state;
}

void set_renderer_handoff_value(std::uint32_t value) noexcept {
  fixed_global_storage(kNativeRendererHandoff, renderer_handoff_state) = value;
}

void set_renderer_finalization_flags(std::uint8_t value) noexcept {
  fixed_global_storage(kNativeRendererFinalizationFlags,
                       renderer_finalization_flag_state) = value;
}

}  // namespace caocao::native
