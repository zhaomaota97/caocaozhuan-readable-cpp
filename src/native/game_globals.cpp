#include <caocao/native/game_globals.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/image_memory.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/memory_copy.hpp>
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

std::uint32_t __stdcall system_mci_send_command(
    std::uint32_t device, std::uint32_t message, std::uintptr_t flags,
    void* parameters) noexcept {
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

std::uintptr_t global_4bc010 = 0;
std::uintptr_t global_4bc014 = 0;
std::uint32_t global_4bcb88 = 0;
std::uint32_t avi_completion_flag_497a90_value = 0;
std::uint32_t avi_continue_flag_497a94_value = 0;
std::uintptr_t avi_hook_handle_497a98_value = 0;
std::uintptr_t avi_overlay_window_497a9c_value = 0;
std::uint32_t global_48ecd4 = 0;
std::uint32_t global_4bcc48 = 0;
std::uint32_t global_4abf98 = 0x4abf98U;
std::uint32_t global_4abf9c = 0;
std::uint32_t global_4af4bc = 0x4af4bcU;
std::uint16_t global_498074 = 0x8074U;
std::uint32_t global_4ae4c0 = 1U;
std::uint16_t global_497ae0 = 0U;
std::uint32_t global_492e20 = 0x00492e20U;
std::uint32_t global_492e08 = 0x00492e08U;
std::uint32_t global_4ae4bc = 0x004ae4bcU;
alignas(8) std::array<std::uint32_t, 2> fixed_sound_state_4b69b0{
    0x004b69b0U, 0x000069b4U};
alignas(4) std::array<std::uint8_t, 0x30> global_state_4b0770_bytes{
    0, 0, 0x72, 0x07, 0};
std::uint8_t global_4ae4b8 = 0x5aU;
std::uint8_t global_4aab90 = 0x5aU;
std::uint8_t global_4aab94 = 0U;
std::uint8_t global_4aeb48 = 0x5aU;
std::uint8_t global_4aab78 = 0x5aU;
std::uint8_t global_4af4b8 = 0x5aU;
std::uint8_t global_4ae4d8 = 0x5aU;
std::uint8_t global_4af4a0 = 0x5aU;
std::uint8_t global_4aeb60 = 0x5aU;
std::uint8_t global_4af488 = 0x5aU;
std::uint8_t global_4a1120 = 0x5aU;
std::uint32_t global_498070 = 0;
namespace { TriangleTable global_triangle_table_498080{}; }
std::uint8_t global_4b422c = 0;
std::uint8_t global_4b422d = 0;
std::uint8_t global_4b2c28 = 0;
std::uint8_t global_4b4230 = 0;
std::uint8_t global_4ac63c = 0;
std::uint8_t global_4ac63d = 0;
std::uint8_t global_4bcc3c = 0;
std::uint32_t global_4bccc0 = 0;
std::uint32_t global_4bccd0 = 0;
std::uint32_t global_4bd004 = 0;
std::uint32_t global_4bd044 = 0;
std::uint32_t global_4bc018 = 0;
std::uint32_t global_4bc028 = 0;
std::uint32_t global_4bc02c = 0;
std::uint32_t global_4bc030 = 0;
std::uint16_t global_49ceb4 = 0;
std::uint16_t global_49ceb6 = 0;
std::uint32_t global_48baec = 0;
std::uint32_t global_497738 = 0;
std::array<std::uint32_t, 3> menu_reset_values_storage_48bae0{};

constexpr std::uint32_t kUnitRecordBase4b2c50 = 0x004b2c50U;
constexpr std::uint32_t kUnitRecordStride4b2c50 = 0x24U;
constexpr std::size_t kUnitRecordCount4b2c50 = 0x73U;
std::array<std::uint8_t,
           kUnitRecordStride4b2c50 * kUnitRecordCount4b2c50>
    unit_records_4b2c50{};
std::array<std::uint8_t, kUnitRecordStride4b2c50>
    boundary_unit_record_4b3c7c{};

constexpr std::size_t kGlobalObjectSize4b4250 = 0x1b90U;
constexpr std::size_t kGlobalObjectSize4b6c78 = 0x60U;
constexpr std::size_t kGlobalObjectSize4b5df0 = 0x08U;
alignas(4) std::array<std::uint8_t, kGlobalObjectSize4b4250>
    global_object_4b4250{};
alignas(4) std::array<std::uint8_t, kGlobalObjectSize4b6c78>
    global_object_4b6c78{};
alignas(4) std::array<std::uint8_t, kGlobalObjectSize4b5df0>
    global_object_4b5df0{0xff, 0xff, 0xff, 0xff,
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
    &rebuild_renderer_surfaces_47cb16;
CreateRendererSurfaceEntry create_renderer_surface_entry =
    &create_renderer_surface_47ee63;
InitializeSurfacePaletteEntry initialize_surface_palette_entry =
    &initialize_surface_palette_47cd4f;
ResizeSelectedSurfaceEntry resize_selected_surface_entry =
    &resize_selected_surface_47ee0d;
ResizeGameWindowEntry resize_game_window_entry = &resize_game_window_47ec82;
SelectSurfaceDrawBaseEntry select_surface_draw_base_entry =
    &select_surface_draw_base_47cae3;

// The renderer keeps parallel arrays in one zero-initialized native BSS range.
// Preserve that shared address space so indexing one array cannot accidentally
// diverge from the adjacent arrays used by later reconstructed functions.
constexpr std::uint32_t kRendererBssBase = 0x004b75b8U;
constexpr std::size_t kRendererBssSize = 0x3008U;
std::array<std::uint8_t, kRendererBssSize> renderer_bss{};

constexpr std::uint32_t kPreRendererStateBase = 0x004b7580U;
constexpr std::size_t kPreRendererStateSize = 0x38U;
std::array<std::uint8_t, kPreRendererStateSize> pre_renderer_state{};
constexpr std::uint32_t kTextMetricsBase = 0x004bd0e0U;
constexpr std::size_t kTextMetricsSize = 0x38U;
std::array<std::uint8_t, kTextMetricsSize> text_metrics{};

constexpr std::uint32_t kSurfaceWindowBase = 0x004bbe80U;
constexpr std::size_t kSurfaceWindowSize = 0x100U;
std::array<std::uint8_t, kSurfaceWindowSize> surface_windows{};

constexpr std::uint32_t kClipBssBase = 0x004bd120U;
constexpr std::size_t kClipBssSize = 0x640U;
std::array<std::uint8_t, kClipBssSize> clip_bss{};

constexpr std::uint32_t kDrawPaletteBase = 0x004bd060U;
constexpr std::size_t kDrawPaletteSize = 0xC0U;
std::array<std::uint8_t, kDrawPaletteSize> draw_palette_block{};

constexpr std::uint32_t kTextConversionBlockBase = 0x004bcde8U;
constexpr std::size_t kTextConversionBlockSize = 0x101U;
std::array<std::uint8_t, kTextConversionBlockSize> text_conversion_block{};
constexpr std::uint32_t kTextCaseMappingBase = 0x004bcef0U;
std::array<std::uint8_t, 0x100> text_case_mapping{};

std::uint32_t global_4bcff0 = 0;
std::uint32_t global_4bd884 = 0;
std::uint32_t global_4bcff4 = 0;
std::uint32_t global_4bcff8 = 0;
std::uint32_t global_4bcffc = 0;
std::uint32_t global_4bd000 = 0;
std::uint32_t global_4bd018 = 0;
std::uint32_t global_4bd020 = 0;
std::uint32_t global_4bd760 = 0;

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
  return pre_renderer_state.data() + (address - kPreRendererStateBase);
}

void write_pre_renderer_u16(std::uint32_t address,
                            std::uint16_t value) noexcept {
  if (!pre_renderer_state_contains(address, sizeof(value))) return;
  const auto offset = static_cast<std::size_t>(
      address - kPreRendererStateBase);
  std::memcpy(pre_renderer_state.data() + offset, &value, sizeof(value));
}

void write_pre_renderer_u8(std::uint32_t address,
                           std::uint8_t value) noexcept {
  if (!pre_renderer_state_contains(address, sizeof(value))) return;
  pre_renderer_state[static_cast<std::size_t>(
      address - kPreRendererStateBase)] = value;
}

void write_pre_renderer_u32(std::uint32_t address,
                            std::uint32_t value) noexcept {
  if (!pre_renderer_state_contains(address, sizeof(value))) return;
  const auto offset = static_cast<std::size_t>(
      address - kPreRendererStateBase);
  std::memcpy(pre_renderer_state.data() + offset, &value, sizeof(value));
}

std::uint32_t read_renderer_u32(std::uint32_t address) noexcept {
  if (!renderer_bss_contains(address, sizeof(std::uint32_t))) return 0;
  const auto offset = static_cast<std::size_t>(address - kRendererBssBase);
  std::uint32_t value = 0;
  std::memcpy(&value, renderer_bss.data() + offset, sizeof(value));
  return value;
}

std::uint8_t read_renderer_u8(std::uint32_t address) noexcept {
  if (!renderer_bss_contains(address, sizeof(std::uint8_t))) return 0;
  return renderer_bss[static_cast<std::size_t>(address - kRendererBssBase)];
}

void write_renderer_u8(std::uint32_t address, std::uint8_t value) noexcept {
  if (!renderer_bss_contains(address, sizeof(value))) return;
  renderer_bss[static_cast<std::size_t>(address - kRendererBssBase)] = value;
}

std::uint8_t* renderer_bss_pointer(std::uint32_t address,
                                   std::size_t size) noexcept {
  if (!renderer_bss_contains(address, size)) return nullptr;
  return renderer_bss.data() + (address - kRendererBssBase);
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
  std::memcpy(&value, surface_windows.data() + offset, sizeof(value));
  return value;
}

void write_surface_window(std::uint32_t address,
                          std::uint32_t value) noexcept {
  if (!surface_window_contains(address, sizeof(value))) return;
  const auto offset = static_cast<std::size_t>(address - kSurfaceWindowBase);
  std::memcpy(surface_windows.data() + offset, &value, sizeof(value));
}

std::array<std::uint8_t, 0x10>
palette_bitmask_snapshot_4b78e8() noexcept {
  std::array<std::uint8_t, 0x10> snapshot{};
  const auto offset = static_cast<std::size_t>(
      0x004b78e8U - kRendererBssBase);
  std::memcpy(snapshot.data(), renderer_bss.data() + offset,
              snapshot.size());
  return snapshot;
}

void write_renderer_u32(std::uint32_t address,
                        std::uint32_t value) noexcept {
  if (!renderer_bss_contains(address, sizeof(value))) return;
  const auto offset = static_cast<std::size_t>(address - kRendererBssBase);
  std::memcpy(renderer_bss.data() + offset, &value, sizeof(value));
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
  std::memcpy(&value, clip_bss.data() + offset, sizeof(value));
  return value;
}

void write_clip_u32(std::uint32_t address, std::uint32_t value) noexcept {
  if (!clip_bss_contains(address, sizeof(value))) return;
  const auto offset = static_cast<std::size_t>(address - kClipBssBase);
  std::memcpy(clip_bss.data() + offset, &value, sizeof(value));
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
  std::memcpy(draw_palette_block.data() + offset, &value, sizeof(value));
}

void copy_text_metrics_to_draw_palette() noexcept {
  constexpr std::size_t kOffset = 0x80;
  static_assert(kOffset + kTextMetricsSize == 0xB8);
  std::memcpy(draw_palette_block.data() + kOffset, text_metrics.data(),
              text_metrics.size());
}

void copy_draw_palette_to_text_metrics() noexcept {
  constexpr std::size_t kOffset = 0x80;
  std::memcpy(text_metrics.data(), draw_palette_block.data() + kOffset,
              text_metrics.size());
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
  if (global_4bd020 == 0) {
    WORD character_type = 0;
    if (::GetStringTypeW(CT_CTYPE1, wide_probe, 1, &character_type) != 0) {
      global_4bd020 = 1;
    } else if (::GetStringTypeA(0, CT_CTYPE1, ", 1,
                               &character_type) != 0) {
      global_4bd020 = 2;
    }
  }
  if (global_4bd018 == 0) {
    if (::LCMapStringW(0, LCMAP_LOWERCASE, L\0, 1, nullptr, 0) != 0) {
      global_4bd018 = 1;
    } else if (::LCMapStringA(0, LCMAP_LOWERCASE, ", 1,
                             nullptr, 0) != 0) {
      global_4bd018 = 2;
    }
  }
}
*/
void ensure_text_conversion_api_modes() noexcept {
  WCHAR wide_probe[1] = {};
  CHAR narrow_probe[1] = {};
  if (global_4bd020 == 0) {
    WORD character_type = 0;
    if (::GetStringTypeW(CT_CTYPE1, wide_probe, 1,
                         &character_type) != 0) {
      global_4bd020 = 1;
    } else if (::GetStringTypeA(0, CT_CTYPE1, narrow_probe, 1,
                               &character_type) != 0) {
      global_4bd020 = 2;
    }
  }
  if (global_4bd018 == 0) {
    if (::LCMapStringW(0, LCMAP_LOWERCASE, wide_probe, 1,
                       nullptr, 0) != 0) {
      global_4bd018 = 1;
    } else if (::LCMapStringA(0, LCMAP_LOWERCASE, narrow_probe, 1,
                             nullptr, 0) != 0) {
      global_4bd018 = 2;
    }
  }
}

void map_multibyte_case_4837d0(
    UINT code_page, LCID locale, DWORD flags,
    const std::array<char, 0x100>& source, std::size_t source_length,
    std::array<std::uint8_t, 0x100>& destination) noexcept {
  destination.fill(0);
  if (source_length == 0 || source_length > source.size()) return;
  if (global_4bd018 == 2) {
    std::array<char, 0x100> mapped{};
    const int count = ::LCMapStringA(
        locale, flags, source.data(), static_cast<int>(source_length),
        mapped.data(), static_cast<int>(mapped.size()));
    if (count > 0) {
      std::memcpy(destination.data(), mapped.data(),
                  static_cast<std::size_t>(count));
    }
    return;
  }
  if (global_4bd018 != 1) return;

  if (code_page == 0) code_page = global_4bccd0;

  const int wide_count = ::MultiByteToWideChar(
      code_page, 1, source.data(), static_cast<int>(source_length), nullptr,
      0);
  if (wide_count <= 0 || static_cast<std::size_t>(wide_count) > 0x100U) {
    return;
  }
  std::array<wchar_t, 0x100> wide{};
  if (::MultiByteToWideChar(code_page, 1, source.data(),
                            static_cast<int>(source_length), wide.data(),
                            wide_count) != wide_count) {
    return;
  }
  const int mapped_count = ::LCMapStringW(
      locale, flags, wide.data(), wide_count, nullptr, 0);
  if (mapped_count <= 0 || static_cast<std::size_t>(mapped_count) > 0x100U) {
    return;
  }
  std::array<wchar_t, 0x100> mapped{};
  if (::LCMapStringW(locale, flags, wide.data(), wide_count, mapped.data(),
                     mapped_count) != mapped_count) {
    return;
  }
  const int output_count = ::WideCharToMultiByte(
      code_page, 0x220, mapped.data(), mapped_count, nullptr, 0, nullptr,
      nullptr);
  if (output_count <= 0 || static_cast<std::size_t>(output_count) > 0x100U) {
    return;
  }
  std::array<char, 0x100> output{};
  if (::WideCharToMultiByte(code_page, 0x220, mapped.data(), mapped_count,
                            output.data(), output_count, nullptr,
                            nullptr) != output_count) {
    return;
  }
  std::memcpy(destination.data(), output.data(),
              static_cast<std::size_t>(output_count));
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

void set_avi_mci_device_497ae0(std::uint16_t device) noexcept {
  global_497ae0 = device;
}

std::uint16_t avi_mci_device_497ae0() noexcept {
  return global_497ae0;
}

void set_avi_completion_flag_497a90(std::uint32_t value) noexcept {
  avi_completion_flag_497a90_value = value;
}

std::uint32_t avi_completion_flag_497a90() noexcept {
  return avi_completion_flag_497a90_value;
}

void set_avi_continue_flag_497a94(std::uint32_t value) noexcept {
  avi_continue_flag_497a94_value = value;
}

std::uint32_t avi_continue_flag_497a94() noexcept {
  return avi_continue_flag_497a94_value;
}

void set_avi_hook_handle_497a98(std::uintptr_t hook) noexcept {
  avi_hook_handle_497a98_value = hook;
}

std::uintptr_t avi_hook_handle_497a98() noexcept {
  return avi_hook_handle_497a98_value;
}

void set_avi_overlay_window_497a9c(std::uintptr_t window) noexcept {
  avi_overlay_window_497a9c_value = window;
}

std::uintptr_t avi_overlay_window_497a9c() noexcept {
  return avi_overlay_window_497a9c_value;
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

std::uint32_t write_global_4bc014(std::uint32_t value) noexcept {
  global_4bc014 = static_cast<std::uintptr_t>(value);
  return value;
}

void set_window_callback_4bc010(std::uintptr_t callback) noexcept {
  global_4bc010 = callback;
}

std::uintptr_t window_callback_4bc010() noexcept {
  return global_4bc010;
}

void set_window_callback_4bc014(std::uintptr_t callback) noexcept {
  global_4bc014 = callback;
}

std::uintptr_t window_callback_4bc014() noexcept {
  return global_4bc014;
}

std::uint32_t clear_global_4bcb88() noexcept {
  global_4bcb88 = 0;
  return 0;
}

std::uint32_t write_global_48ecd4(std::uint32_t value) noexcept {
  global_48ecd4 = value;
  return value;
}

std::uint32_t exchange_global_4bcc48(std::uint32_t value) noexcept {
  const std::uint32_t previous = global_4bcc48;
  global_4bcc48 = value;
  return previous;
}

std::uint32_t retry_heap_allocation_481000(std::uint32_t size) noexcept {
  if (global_4bcc48 == 0) return 0;
  using Callback = int(__cdecl*)(std::uint32_t);
  const auto callback = reinterpret_cast<Callback>(
      static_cast<std::uintptr_t>(global_4bcc48));
  return callback(size) != 0 ? 1U : 0U;
}

std::uint32_t next_random_47fae7() noexcept {
  global_48ecd4 = global_48ecd4 * 0x41c64e6dU + 0x3039U;
  return (global_48ecd4 & 0x7fff0000U) >> 16U;
}

std::uint32_t random_modulo_47fb13(std::uint32_t limit) noexcept {
  if (limit <= 1U) return 0;
  return next_random_47fae7() % limit;
}

std::uint8_t random_less_than_47fb32(std::uint32_t threshold) noexcept {
  return random_modulo_47fb13(100) < threshold ? 1U : 0U;
}

void clear_initialization_globals_4297a8() noexcept {
  global_4abf98 = 0;
  global_4af4bc = 0;
  global_498074 = 0;
}

std::uint16_t selected_status_object_count_498074() noexcept {
  return global_498074;
}

void set_selected_status_object_count_498074(std::uint16_t count) noexcept {
  global_498074 = count;
}

void set_status_action_mask_498070(std::uint32_t mask) noexcept {
  global_498070 = mask;
}

std::uint8_t scene_status_mode_4aab94() noexcept {
  return global_4aab94;
}

void set_scene_status_mode_4aab94(std::uint8_t value) noexcept {
  global_4aab94 = value;
}

void clear_global_4abf9c_43327a() noexcept { global_4abf9c = 0; }

void clear_global_492e20() noexcept {
  global_492e20 = 0;
}

void clear_global_492e08() noexcept {
  global_492e08 = 0;
}

void clear_global_4ae4bc() noexcept {
  global_4ae4bc = 0;
}

std::uint32_t* fixed_owned_handle_4ae4bc() noexcept {
  return &global_4ae4bc;
}

std::uint16_t read_global_4b0770() noexcept {
  std::uint16_t value = 0;
  std::memcpy(&value, global_state_4b0770_bytes.data(), sizeof(value));
  return value;
}

void write_global_4b0770(std::uint16_t value) noexcept {
  std::memcpy(global_state_4b0770_bytes.data(), &value, sizeof(value));
}

std::uint8_t* global_state_4b0770() noexcept {
  return global_state_4b0770_bytes.data();
}

std::uint16_t read_global_word_4b0772() noexcept {
  std::uint16_t value = 0;
  std::memcpy(&value, global_state_4b0770_bytes.data() + 2,
              sizeof(value));
  return value;
}

void write_global_word_4b0772(std::uint16_t value) noexcept {
  std::memcpy(global_state_4b0770_bytes.data() + 2, &value,
              sizeof(value));
}

void initialize_global_pair_4b69b0() noexcept {
  fixed_sound_state_4b69b0[0] = 0xffffffffU;
  fixed_sound_state_4b69b0[1] = 0;
}

std::uint32_t* fixed_global_sound_state_4b69b0() noexcept {
  return fixed_sound_state_4b69b0.data();
}

void clear_global_byte_4ae4b8_42b302() noexcept { global_4ae4b8 = 0; }
void clear_global_byte_4aab90_42b31b() noexcept { global_4aab90 = 0; }
void clear_global_byte_4aeb48_42b334() noexcept { global_4aeb48 = 0; }
void clear_global_byte_4aab78_42b34d() noexcept { global_4aab78 = 0; }
void clear_global_byte_4af4b8_42b366() noexcept { global_4af4b8 = 0; }
void clear_global_byte_4ae4d8_42b37f() noexcept { global_4ae4d8 = 0; }
void clear_global_byte_4af4a0_42b398() noexcept { global_4af4a0 = 0; }
void clear_global_byte_4aeb60_42b3b1() noexcept { global_4aeb60 = 0; }
void clear_global_byte_4af488_42b3ca() noexcept { global_4af488 = 0; }
void clear_global_byte_4a1120_42b3e3() noexcept { global_4a1120 = 0; }

std::uint32_t consume_global_4ae4c0() noexcept {
  const bool was_set = global_4ae4c0 != 0;
  global_4ae4c0 = 0;
  return was_set ? 1U : 0U;
}

void set_main_window_start_state(std::uint32_t value) noexcept {
  global_4ae4c0 = value;
}

std::uint32_t match_one_and_global_word_41f480(
    void* object, std::uint32_t expected_one,
    std::uint32_t expected_word) noexcept {
  if (expected_word != global_497ae0 || expected_one != 1U) return 0U;
  auto* const field = static_cast<std::uint8_t*>(object) + 0x14;
  field[0] = 0;
  field[1] = 0;
  field[2] = 0;
  field[3] = 0;
  return 1U;
}

std::uint32_t global_497ae0_is_not_ffff() noexcept {
  return global_497ae0 != 0xffffU ? 1U : 0U;
}

void clear_global_bit_498070_42852f(std::uint32_t bit) noexcept {
  const auto word = static_cast<std::uint16_t>(bit);
  if (word < 0x20U) {
    global_498070 &= ~(1U << (word & 0x1fU));
  }
}

std::uint16_t allocate_first_clear_bit_4284c5() noexcept {
  std::uint32_t bit = 1U;
  std::uint32_t index = 0;
  while (index < 32U && (global_498070 & bit) != 0U) {
    ++index;
    bit <<= 1U;
  }
  if (index == 32U) return 0xffffU;
  global_498070 |= bit;
  return static_cast<std::uint16_t>(index);
}

void initialize_triangle_table_427b5c() noexcept {
  std::uint16_t row_start = 0;
  std::uint16_t step = 2;
  std::uint16_t delta = 0;
  for (std::uint32_t row = 0; row < 100U; ++row) {
    auto current = row_start;
    for (std::uint32_t column = 0; column < 100U; ++column) {
      global_triangle_table_498080[row * 100U + column] =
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
  return global_triangle_table_498080;
}

std::uint16_t triangle_table_value_498080(std::size_t index) noexcept {
  return index < global_triangle_table_498080.size()
             ? static_cast<std::uint16_t>(global_triangle_table_498080[index])
             : 0U;
}

void set_triangle_table_value_498080(std::size_t index,
                                     std::uint16_t value) noexcept {
  if (index < global_triangle_table_498080.size()) {
    global_triangle_table_498080[index] = static_cast<std::int16_t>(value);
  }
}

void write_global_byte_4ac63c_40b900(std::uint8_t value) noexcept {
  global_4ac63c = value;
}

std::uint8_t read_global_byte_4ac63c() noexcept {
  return global_4ac63c;
}

void write_global_byte_4ac63d(std::uint8_t value) noexcept {
  global_4ac63d = value;
}

std::uint8_t read_global_byte_4ac63d() noexcept {
  return global_4ac63d;
}

std::uint8_t global_palette_stretch_enabled_4bcc3c() noexcept {
  return global_4bcc3c;
}

std::int32_t resolve_code_page_4836e0(std::int32_t requested) noexcept {
  global_4bd004 = 0;
  if (requested == -2) {
    global_4bd004 = 1;
    return static_cast<std::int32_t>(::GetOEMCP());
  }
  if (requested == -3) {
    global_4bd004 = 1;
    return static_cast<std::int32_t>(::GetACP());
  }
  if (requested == -4) {
    global_4bd004 = 1;
    return static_cast<std::int32_t>(global_4bccd0);
  }
  return requested;
}

std::uint32_t initialize_code_page_4834d0(
    std::int32_t requested) noexcept {
  const std::uint32_t code_page = static_cast<std::uint32_t>(
      resolve_code_page_4836e0(requested));
  if (code_page == global_4bcff0) return 0;
  if (code_page == 0) {
    clear_text_conversion_state_483790();
    rebuild_text_conversion_tables_4837d0();
    return 0;
  }

  if (const BuiltInCodePage* const built_in =
          find_built_in_code_page(code_page);
      built_in != nullptr) {
    clear_text_conversion_state_483790();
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
          text_conversion_block[value + 1U] |= kCategoryBits[group];
        }
      }
    }
    global_4bd884 = 1;
    global_4bcff0 = code_page;
    global_4bcff4 =
        map_code_page_to_windows_codepage_483730(code_page);
    global_4bcff8 = built_in->field_4;
    global_4bcffc = built_in->field_8;
    global_4bd000 = built_in->field_12;
    rebuild_text_conversion_tables_4837d0();
    return 0;
  }

  CPINFO code_page_info{};
  if (::GetCPInfo(code_page, &code_page_info) == 0) {
    if (global_4bd004 == 0) return 0xffffffffU;
    clear_text_conversion_state_483790();
    rebuild_text_conversion_tables_4837d0();
    return 0;
  }

  clear_text_conversion_state_483790();
  global_4bcff4 = 0;
  if (code_page_info.MaxCharSize < 2) {
    global_4bd884 = 0;
    global_4bcff0 = code_page;
  } else {
    global_4bcff0 = code_page;
    for (std::size_t index = 0;
         index + 1 < sizeof(code_page_info.LeadByte) &&
         code_page_info.LeadByte[index] != 0;
         index += 2) {
      const std::uint32_t first = code_page_info.LeadByte[index];
      const std::uint32_t last = code_page_info.LeadByte[index + 1];
      if (last == 0) break;
      for (std::uint32_t value = first; value <= last; ++value) {
        text_conversion_block[value + 1U] |= 4U;
      }
    }
    for (std::uint32_t value = 1; value < 0xffU; ++value) {
      text_conversion_block[value + 1U] |= 8U;
    }
    global_4bcff4 =
        map_code_page_to_windows_codepage_483730(code_page);
    global_4bd884 = 1;
  }
  global_4bcff8 = 0;
  global_4bcffc = 0;
  global_4bd000 = 0;
  rebuild_text_conversion_tables_4837d0();
  return 0;
}

void initialize_default_code_page_4839b0() noexcept {
  initialize_code_page_4834d0(-3);
}

void rebuild_text_conversion_tables_4837d0() noexcept {
  CPINFO code_page_info{};
  if (::GetCPInfo(global_4bcff0, &code_page_info) == 0) {
    for (std::uint32_t value = 0; value < 0x100U; ++value) {
      if (value >= 0x41U && value <= 0x5aU) {
        text_conversion_block[value + 1U] |= 0x10U;
        text_case_mapping[value] = static_cast<std::uint8_t>(value + 0x20U);
      } else if (value >= 0x61U && value <= 0x7aU) {
        text_conversion_block[value + 1U] |= 0x20U;
        text_case_mapping[value] = static_cast<std::uint8_t>(value - 0x20U);
      } else {
        text_case_mapping[value] = 0;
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
  if (global_4bd020 == 2) {
    const LCID locale = global_4bcff4 == 0 ? global_4bccc0
                                           : global_4bcff4;
    if (::GetStringTypeA(locale, CT_CTYPE1, source.data(),
                         static_cast<int>(source.size()),
                         character_types.data()) != 0) {
      character_count = source.size();
    }
  } else if (global_4bd020 == 1) {
    const UINT conversion_code_page = global_4bcff0 == 0
        ? global_4bccd0
        : global_4bcff0;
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
  const LCID locale = static_cast<LCID>(global_4bcff4);
  map_multibyte_case_4837d0(
      global_4bcff0, locale, LCMAP_LOWERCASE, source, source.size(),
      lowercase);
  map_multibyte_case_4837d0(
      global_4bcff0, locale, LCMAP_UPPERCASE, source, source.size(),
      uppercase);

  for (std::size_t value = 0; value < source.size(); ++value) {
    const WORD character_type =
        value < character_count ? character_types[value] : 0;
    if ((character_type & C1_UPPER) != 0) {
      text_conversion_block[value + 1U] |= 0x10U;
      text_case_mapping[value] = lowercase[value];
    } else if ((character_type & C1_LOWER) != 0) {
      text_conversion_block[value + 1U] |= 0x20U;
      text_case_mapping[value] = uppercase[value];
    } else {
      text_case_mapping[value] = 0;
    }
  }
}

bool global_byte_4ac63c_equals_3_40b922() noexcept {
  return global_4ac63c == 3;
}

std::uint32_t coordinate_within_global_limits_435cd1(
    const std::uint8_t* coordinate) noexcept {
  return coordinate[0] < global_4b422c && coordinate[1] < global_4b422d
             ? 1U
             : 0U;
}

void read_selected_surface_dimensions_47d1a5(
    std::uint32_t* width, std::uint32_t* height) noexcept {
  const std::uint32_t width_index = global_4bd044;
  *width = read_renderer_u32(
      advance_address(0x004b9220U, width_index));

  // The native function reloads the index before reading the second parallel
  // array. Keep both loads instead of assuming the global cannot change.
  const std::uint32_t height_index = global_4bd044;
  *height = read_renderer_u32(
      advance_address(0x004b9ae0U, height_index));
}

std::uint32_t register_renderer_surface_47ca88(
    void* window, std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  const std::uint32_t index = global_4bc028;
  global_4bd044 = index;
  write_renderer_u32(advance_address(0x004b9220U, index), 0xffffffffU);
  write_surface_window(
      advance_address(0x004bbe80U, index),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window)));
  resize_selected_surface_entry(width, height);
  resize_game_window_entry(width, height, flags != 0U ? 1U : 0x8000U);
  const std::uint32_t result = global_4bc028;
  ++global_4bc028;
  return result;
}

std::uint32_t rebuild_renderer_surfaces_47cb16() noexcept {
  if (read_renderer_u32(0x004b9948U) != 0U) return 0U;

  const std::uint32_t count = global_4bc028;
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
  const auto bits = get_object_bits_47f3e6(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          read_renderer_u32(0x004b7750U))), bitmap.data());
  write_renderer_u32(
      0x004ba21cU,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(bits)));
  initialize_surface_palette_entry();

  if (std::bit_cast<std::int32_t>(count) > 0) {
    auto* colors = renderer_bss_pointer(0x004b9548U, 0x400);
    for (std::uint32_t index = 0; index < count; ++index) {
      set_dib_color_table_47f402(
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
  get_get_text_metrics_entry()(main_dc, text_metrics.data());
  copy_text_metrics_to_draw_palette();
  release_device_context(window, screen_dc);

  std::array<std::uint8_t, 0x94> version{};
  const std::uint32_t version_size = 0x94U;
  std::memcpy(version.data(), &version_size, sizeof(version_size));
  get_get_version_ex_entry()(version.data());
  std::uint32_t platform = 0;
  std::memcpy(&platform, version.data() + 16U, sizeof(platform));
  write_renderer_u32(0x004b7db0U, platform == 1U ? 1U : 0U);
  global_4bd044 = 0U;
  return 0U;
}

std::uint32_t resize_selected_surface_47ee0d(
    std::int32_t width, std::int32_t height) noexcept {
  // The native function samples the selected index once, then uses that saved
  // index for both dimension writes. It reloads the global only after a
  // successful rebuild before restoring the selected draw base.
  const std::uint32_t saved_index = global_4bd044;
  const std::uint32_t width_address =
      advance_address(0x004b9220U, saved_index);
  const std::uint32_t old_width = read_renderer_u32(width_address);
  write_renderer_u32(width_address, static_cast<std::uint32_t>(width));
  write_renderer_u32(advance_address(0x004b9ae0U, saved_index),
                     static_cast<std::uint32_t>(height));

  if (old_width == 0xffffffffU) return 1U;

  destroy_renderer_surfaces_47d107();
  if (rebuild_renderer_surfaces_entry == nullptr) return 0U;
  if (rebuild_renderer_surfaces_entry() != 0U) return 0U;

  const std::uint32_t selected_index = global_4bd044;
  if (selected_index != 0U) {
    select_surface_draw_base_47cae3(
        std::bit_cast<std::int32_t>(selected_index));
  }
  return 1U;
}

void* create_renderer_surface_47ee63(
    std::uint32_t index, std::int32_t width, std::int32_t height) noexcept {
  alignas(std::uint32_t) std::array<std::uint8_t, 0x430> bitmap_info;
  if (initialize_bitmap_info_47f36e(bitmap_info.data()) == 0U) {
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

  void* const device_context = create_compatible_device_context_47f33e();
  if (device_context == nullptr) return nullptr;

  void* bits = nullptr;
  void* const bitmap = create_dib_section_47f3cc(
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

void set_selected_surface_mode_47d1ca(std::uint32_t value) noexcept {
  const std::uint32_t index = global_4bd044;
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

void configure_selected_primary_surface_47d1f1(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  const std::uint32_t index = global_4bd044;
  write_renderer_u32(advance_address(0x004ba3e0U, index), state);
  if (std::bit_cast<std::int32_t>(
          read_renderer_u32(advance_address(0x004b88b8U, index))) <= 3) {
    color = (color & 0x0fU) + 0x10U;
    tail_color = (tail_color & 0x0fU) + 0x10U;
  }
  write_renderer_u32(advance_address(0x004b9c70U, index), color);
  write_renderer_u32(advance_address(0x004b93b8U, index), tail_color);
}

void configure_selected_secondary_surface_47d239(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  const std::uint32_t index = global_4bd044;
  write_renderer_u32(advance_address(0x004b75c0U, index), state);
  if (std::bit_cast<std::int32_t>(
          read_renderer_u32(advance_address(0x004b88b8U, index))) <= 3) {
    color = (color & 0x0fU) + 0x10U;
    tail_color = (tail_color & 0x0fU) + 0x10U;
  }
  write_renderer_u32(advance_address(0x004b80e8U, index), color);
  write_renderer_u32(advance_address(0x004b8408U, index), tail_color);
}

void calculate_selected_surface_clip_47d281(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height) noexcept {
  const std::uint32_t index = global_4bd044;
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

std::uint32_t selected_surface_pixel_address_47d308(
    std::uint32_t offset, std::uint32_t y) noexcept {
  const std::uint32_t index = global_4bd044;
  if (std::bit_cast<std::int32_t>(
          read_renderer_u32(advance_address(0x004b8a48U, index))) >= 0) {
    y = read_renderer_u32(advance_address(0x004b9ae0U, index)) - y + 15U;
  }
  const std::uint32_t width =
      read_renderer_u32(advance_address(0x004b9220U, index));
  return width * y + offset + read_renderer_u32(0x004ba21cU);
}

void plot_surface_pixel_47d3eb(std::int32_t x, std::int32_t y) noexcept {
  const std::uint32_t index = global_4bd044;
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
      selected_surface_pixel_address_47d308(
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

  add_surface_dirty_rectangle_47c883(pixel_x, pixel_y, 1, 1);
}

void draw_surface_horizontal_line_47d77b(
    std::int32_t x, std::int32_t y, std::int32_t end_x) noexcept {
  const std::uint32_t index = global_4bd044;
  auto* pixel = reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      selected_surface_pixel_address_47d308(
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

void draw_surface_vertical_line_47d89b(
    std::int32_t x, std::int32_t y, std::int32_t end_y) noexcept {
  const std::uint32_t index = global_4bd044;
  auto* pixel = reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      selected_surface_pixel_address_47d308(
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

bool intersect_surface_rectangle_47d689(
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

void plot_surface_pattern_pixel_47db25(
    std::int32_t x, std::int32_t y, std::uint8_t pattern) noexcept {
  const std::uint32_t index = global_4bd044;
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
      selected_surface_pixel_address_47d308(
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

void draw_surface_line_47da09(std::array<std::int32_t, 4>& line) noexcept {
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
    plot_surface_pattern_pixel_47db25(line[0], line[1], read_renderer_u8(0x004b78e8U));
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
      plot_surface_pattern_pixel_47db25(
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
  plot_surface_pattern_pixel_47db25(line[0], line[1], read_renderer_u8(0x004b78e8U));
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
    plot_surface_pattern_pixel_47db25(
        line[0], line[1],
        read_renderer_u8(0x004b78e8U + (pattern_index & 0x0fU)));
    ++pattern_index;
  }
}

void draw_surface_clipped_line_47d4be(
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

  const std::uint32_t index = global_4bd044;
  const std::uint32_t offset = index * 8U;
  const auto surface_x = std::bit_cast<std::int32_t>(
      read_renderer_u32(0x004b8598U + offset));
  const auto surface_y = std::bit_cast<std::int32_t>(
      read_renderer_u32(0x004b859cU + offset));
  const auto local_x1 = add(x1, surface_x);
  const auto local_y1 = add(y1, surface_y);
  const auto local_x2 = add(x2, surface_x);
  const auto local_y2 = add(y2, surface_y);

  expand_palette_bitmask_47d723(pattern_bits);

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
    draw_surface_vertical_line_47d89b(local_x1, top, bottom);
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
    draw_surface_horizontal_line_47d77b(left, local_y1, right);
  } else {
    const auto min_x = local_x1 < local_x2 ? local_x1 : local_x2;
    const auto max_x = local_x1 < local_x2 ? local_x2 : local_x1;
    const auto min_y = local_y1 < local_y2 ? local_y1 : local_y2;
    const auto max_y = local_y1 < local_y2 ? local_y2 : local_y1;
    const std::array<std::int32_t, 4> bounds = {min_x, min_y, max_x, max_y};
    std::array<std::int32_t, 4> clipped = bounds;
    if (!intersect_surface_rectangle_47d689(clipped, bounds, clip)) return;
    std::array<std::int32_t, 4> line = {
        local_x1, local_y1, local_x2, local_y2};
    draw_surface_line_47da09(line);
    rect_x = clipped[0];
    rect_y = clipped[1];
    rect_width = add_one(subtract(clipped[2], clipped[0]));
    rect_height = add_one(subtract(clipped[3], clipped[1]));
  }

  add_surface_dirty_rectangle_47c883(
      rect_x, rect_y, rect_width, rect_height);
}

void fill_surface_solid_rectangle_47dc50(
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

  const std::uint32_t index = global_4bd044;
  const std::uint32_t clip_offset = index * 16U;
  const std::array<std::int32_t, 4> clip = {
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd120U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd124U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd128U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd12cU + clip_offset))};
  std::array<std::int32_t, 4> clipped{};
  if (!intersect_surface_rectangle_47d689(clipped, rectangle, clip)) return;

  const auto left = clipped[0];
  const auto top = clipped[1];
  const auto right = clipped[2];
  const auto bottom = clipped[3];
  const auto width = add(subtract(right, left), 1);
  const auto height = add(subtract(bottom, top), 1);
  auto* pixel = reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      selected_surface_pixel_address_47d308(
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
    fill_rows_47f61d(static_cast<std::size_t>(width), height, stride, color,
                     pixel);
  } else if (state == 0U || state == 4U) {
    fill_rows_47f61d(static_cast<std::size_t>(width), height, stride, color,
                     pixel);
  }

  add_surface_dirty_rectangle_47c883(left, top, width, height);
}

void draw_surface_rectangle_47dbc3(
    std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2,
    std::int32_t mode) noexcept {
  const auto add = [](std::int32_t first, std::int32_t second) noexcept {
    return std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(first) +
        static_cast<std::uint32_t>(second));
  };

  const std::uint32_t offset = global_4bd044 * 8U;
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
    fill_surface_solid_rectangle_47dc50(rectangle);
  } else if (mode == 1) {
    expand_palette_bitmask_47d723(0xffffU);
    draw_surface_rectangle_outline_47df7b(rectangle);
  } else if (mode == 2) {
    fill_surface_pattern_rectangle_47dd8f(rectangle);
  }
}

void draw_surface_bitmap_47e09b(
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

  const std::uint32_t index = global_4bd044;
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
  if (!intersect_surface_rectangle_47d689(clipped, bounds, clip)) return;

  const auto mode = read_renderer_u32(advance_address(0x004b88b8U, index));
  HGLOBAL allocation = nullptr;
  const std::uint8_t* source = bitmap;
  if (mode != 7U) {
    const auto byte_count = static_cast<std::uint32_t>(height) * width;
    allocation = ::GlobalAlloc(0U, byte_count);
    auto* expanded = static_cast<std::uint8_t*>(::GlobalLock(allocation));
    unpack_nibbles_47f905(width, static_cast<std::uint32_t>(height), bitmap,
                          expanded);
    source = expanded;
  }

  auto* destination = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(selected_surface_pixel_address_47d308(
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
    copy_rows_47f649(
        static_cast<std::uint32_t>(clipped_width), clipped_height, stride,
        static_cast<std::int32_t>(width), source, destination);
  } else if (state == 1U) {
    xor_pixels_47f6f7(
        clipped_width, clipped_height, stride,
        static_cast<std::int32_t>(width), source, destination,
        std::bit_cast<std::int32_t>(mode));
  } else if (state == 2U) {
    and_pixels_47f677(
        clipped_width, clipped_height, stride,
        static_cast<std::int32_t>(width), source, destination);
  } else if (state == 3U) {
    or_pixels_47f6b7(
        clipped_width, clipped_height, stride,
        static_cast<std::int32_t>(width), source, destination);
  } else if (state == 4U) {
    copy_nonzero_pixels_47f740(
        clipped_width, clipped_height, stride,
        static_cast<std::int32_t>(width), source, destination,
        std::bit_cast<std::int32_t>(mode));
  }

  if (mode != 7U) {
    ::GlobalUnlock(allocation);
    ::GlobalFree(allocation);
  }
  add_surface_dirty_rectangle_47c883(
      clipped[0], clipped[1], clipped_width, clipped_height);
}

void capture_surface_bitmap_47e251(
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

  const std::uint32_t index = global_4bd044;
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
  if (!intersect_surface_rectangle_47d689(clipped, bounds, clip)) return;

  const auto* source = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(selected_surface_pixel_address_47d308(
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
    copy_rows_swapped_stride_47f794(
        static_cast<std::uint32_t>(clipped_width), clipped_height, stride,
        static_cast<std::int32_t>(width), source, destination);
    pack_nibbles_47f8ac(width, height, temporary, bitmap);
    ::GlobalUnlock(allocation);
    ::GlobalFree(allocation);
  } else {
    auto* destination = bitmap +
        add(static_cast<std::int32_t>(
                static_cast<std::uint32_t>(subtract(clipped[1], top)) *
                width),
            subtract(clipped[0], left));
    copy_rows_swapped_stride_47f794(
        static_cast<std::uint32_t>(clipped_width), clipped_height, stride,
        static_cast<std::int32_t>(width), source, destination);
  }
}

void draw_surface_masked_bitmap_47e382(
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

  const std::uint32_t index = global_4bd044;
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
  if (!intersect_surface_rectangle_47d689(clipped, bounds, clip)) return;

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
      static_cast<std::uintptr_t>(selected_surface_pixel_address_47d308(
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
    expand_bits_pair_47f7c2(
        static_cast<std::uint32_t>(clipped_width), clipped_height, stride,
        static_cast<std::uint8_t>(foreground),
        static_cast<std::uint8_t>(background), bitmap, destination);
  } else if (entire_rectangle && masked_mode == 4) {
    expand_bits_single_47f83b(
        static_cast<std::uint32_t>(clipped_width), clipped_height, stride,
        static_cast<std::uint8_t>(foreground),
        static_cast<std::uint32_t>(background), bitmap, destination);
  } else {
    const auto allocation_size =
        static_cast<std::uint32_t>(add(width, 7U)) *
        static_cast<std::uint32_t>(height);
    HGLOBAL allocation = ::GlobalAlloc(0U, allocation_size);
    auto* expanded = static_cast<std::uint8_t*>(::GlobalLock(allocation));
    expand_bits_47e621(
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
      copy_rows_47f649(
          static_cast<std::uint32_t>(clipped_width), clipped_height, stride,
          static_cast<std::int32_t>(width), source, destination);
    } else if (masked_mode == 1) {
      xor_pixels_47f6f7(
          clipped_width, clipped_height, stride,
          static_cast<std::int32_t>(width), source, destination,
          std::bit_cast<std::int32_t>(read_renderer_u32(
              advance_address(0x004b88b8U, index))));
    } else if (masked_mode == 2) {
      and_pixels_47f677(
          clipped_width, clipped_height, stride,
          static_cast<std::int32_t>(width), source, destination);
    } else if (masked_mode == 3) {
      or_pixels_47f6b7(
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

  add_surface_dirty_rectangle_47c883(
      clipped[0], clipped[1], clipped_width, clipped_height);
}

void update_animated_palette_47e867(
    std::int32_t first, std::uint32_t count,
    const std::uint8_t* source) noexcept {
  const std::uint32_t index = global_4bd044;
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
    const auto surface_count = std::bit_cast<std::int32_t>(global_4bc028);
    for (std::int32_t surface = 0; surface < surface_count; ++surface) {
      const auto device_context_value = read_renderer_u32(
          advance_address(0x004b9948U,
                          static_cast<std::uint32_t>(surface)));
      set_dib_color_table_47f402(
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
      blend_surface_rectangle_47c966(
          static_cast<std::int32_t>(index), 0, 0,
          std::bit_cast<std::int32_t>(read_renderer_u32(
              advance_address(0x004b9220U, index))),
          std::bit_cast<std::int32_t>(read_renderer_u32(
              advance_address(0x004b9ae0U, index))));
    }
    release_device_context(nullptr, screen);
  }
}

void read_palette_rgb_47e9f1(
    std::int32_t first, std::int32_t count,
    std::uint8_t* output) noexcept {
  const auto index = global_4bd044;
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

void fill_surface_pattern_rectangle_47dd8f(
    const std::array<std::int32_t, 4>& rectangle) noexcept {
  const std::uint32_t index = global_4bd044;
  const std::uint32_t clip_offset = index * 16U;
  const std::array<std::int32_t, 4> clip = {
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd120U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd124U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd128U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd12cU + clip_offset))};
  std::array<std::int32_t, 4> clipped{};
  if (!intersect_surface_rectangle_47d689(clipped, rectangle, clip)) return;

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
      selected_surface_pixel_address_47d308(
          std::bit_cast<std::uint32_t>(left),
          std::bit_cast<std::uint32_t>(top))));
  const auto state = read_renderer_u32(
      advance_address(0x004ba3e0U, index));
  const auto mode = read_renderer_u32(
      advance_address(0x004b88b8U, index));
  const auto stride = std::bit_cast<std::int32_t>(read_renderer_u32(
      advance_address(0x004ba570U, index)));
  const auto row_advance = subtract(stride, width);
  const auto pattern_period = global_4bd760;

  for (std::int32_t y = top; y <= bottom; ++y) {
    const std::uint32_t pattern_row = pattern_period == 0U
        ? 0U
        : static_cast<std::uint32_t>(y % pattern_period);
    for (std::int32_t x = left; x <= right; ++x) {
      const auto pattern = draw_palette_block[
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

  add_surface_dirty_rectangle_47c883(left, top, width, height);
}

void draw_surface_rectangle_outline_47df7b(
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

  const std::uint32_t index = global_4bd044;
  const std::uint32_t clip_offset = index * 16U;
  const std::array<std::int32_t, 4> clip = {
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd120U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd124U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd128U + clip_offset)),
      std::bit_cast<std::int32_t>(read_clip_u32(0x004bd12cU + clip_offset))};
  std::array<std::int32_t, 4> clipped{};
  if (!intersect_surface_rectangle_47d689(clipped, rectangle, clip)) return;

  const auto left = clipped[0];
  const auto top = clipped[1];
  const auto right = clipped[2];
  const auto bottom = clipped[3];
  const auto width = add(subtract(right, left), 1);
  const auto height = add(subtract(bottom, top), 1);

  if (rectangle[1] == top && rectangle[0] <= left &&
      rectangle[2] >= right) {
    draw_surface_horizontal_line_47d77b(left, top, right);
    add_surface_dirty_rectangle_47c883(left, top, width, 1);
  }

  if (rectangle[0] == left && rectangle[1] <= top) {
    if (rectangle[3] >= bottom) {
      draw_surface_vertical_line_47d89b(left, top, bottom);
      add_surface_dirty_rectangle_47c883(left, top, 1, height);
    }
  }

  if (rectangle[3] == bottom && rectangle[0] <= left) {
    if (rectangle[2] < right) return;
    draw_surface_horizontal_line_47d77b(left, bottom, right);
    add_surface_dirty_rectangle_47c883(left, bottom, width, 1);
  }

  if (rectangle[2] == right && rectangle[1] <= top &&
      bottom <= rectangle[3]) {
    draw_surface_vertical_line_47d89b(right, top, bottom);
    add_surface_dirty_rectangle_47c883(right, top, 1, height);
  }
}

void blend_surface_rectangle_47c966(
    std::int32_t surface_index, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height) noexcept {
  if (global_4bc02c != 0 || width == 0 || height == 0) return;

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
    set_dib_color_table_47f402(const_cast<void*>(source), 0, 256,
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
  bitblt_copy_47f41b(device_context, x, y, width, height,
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

void* allocate_system_palette_47f445(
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

void rebuild_black_reserved_palette_47f56c() noexcept {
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

void rebuild_surface_palette_47c754(
    std::int32_t first, std::int32_t count) noexcept {
  const std::uint32_t old_palette_value = read_renderer_u32(0x004b8bdcU);
  if (old_palette_value == 0) return;
  get_delete_object_entry()(reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(old_palette_value)));
  rebuild_black_reserved_palette_47f56c();

  auto* palette_entries = renderer_bss_pointer(0x004b9548U, 0x400);
  void* palette = allocate_system_palette_47f445(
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
      std::bit_cast<std::int32_t>(global_4bc028) > 0) {
    for (std::int32_t index = 0; index <
             std::bit_cast<std::int32_t>(global_4bc028); ++index) {
      const std::uint32_t source_value = read_renderer_u32(
          0x004b9948U + static_cast<std::uint32_t>(index) *
                            sizeof(std::uint32_t));
      set_dib_color_table_47f402(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(source_value)),
          0, 256, palette_entries);
    }
  }

  const std::uint32_t window_value = read_surface_window(
      0x004bbe80U + global_4bd044 * sizeof(std::uint32_t));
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

void initialize_surface_palette_47cd4f() noexcept {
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

  rebuild_black_reserved_palette_47f56c();
  auto* palette_entries = renderer_bss_pointer(0x004b9548U, 0x400);
  void* palette = allocate_system_palette_47f445(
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

void refresh_surface_rectangle_47d340() noexcept {
  const std::uint32_t index = global_4bd044;
  const std::uint32_t width =
      read_renderer_u32(advance_address(0x004b9220U, index));
  const std::uint32_t height =
      read_renderer_u32(advance_address(0x004b9ae0U, index));
  const std::uint32_t fill_height = height + 0x10U;
  const std::uint32_t draw_base = read_renderer_u32(0x004ba21cU);
  const std::uint32_t mode =
      read_renderer_u32(advance_address(0x004b88b8U, index));
  fill_image_47f5f9(
      std::bit_cast<std::int32_t>(width),
      std::bit_cast<std::int32_t>(fill_height),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(draw_base)),
      std::bit_cast<std::int32_t>(mode));
  add_surface_dirty_rectangle_47c883(
      0, 0, std::bit_cast<std::int32_t>(width),
      std::bit_cast<std::int32_t>(height));
}

void query_work_area_47ec2b(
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

void resize_game_window_47ec82(
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  write_renderer_u32(0x004ba220U, std::bit_cast<std::uint32_t>(height));
  write_renderer_u32(0x004b75b8U, std::bit_cast<std::uint32_t>(width));
  write_renderer_u32(0x004b9e08U, flags);
  if (global_4bc02c != 0U) return;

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
      read_renderer_u32(advance_address(0x004b9220U, global_4bd044)));
  const auto surface_height = std::bit_cast<std::int32_t>(
      read_renderer_u32(advance_address(0x004b9ae0U, global_4bd044)));
  std::int32_t target_width = width;
  std::int32_t target_height = height;
  if (surface_width < target_width) target_width = surface_width;
  if (surface_height < target_height) target_height = surface_height;

  const auto window = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      read_surface_window(advance_address(0x004bbe80U, global_4bd044))));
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

void release_surface_47ef1f(std::uint32_t surface_index) noexcept {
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

void destroy_renderer_surfaces_47d107() noexcept {
  if (read_renderer_u32(0x004b9948U) != 0U) {
    if (std::bit_cast<std::int32_t>(global_4bc028) > 0) {
      for (std::uint32_t index = 0; index < global_4bc028; ++index) {
        release_surface_47ef1f(index);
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

void terminate_renderer_47f304(std::uint32_t exit_code) noexcept {
  if (global_4bc030 != 0) return;
  global_4bc014 = 0;
  global_4bc030 = 1;
  write_renderer_u32(0x004b93b4U, exit_code);
  destroy_window(reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      read_surface_window(0x004bbe80U))));
  exit_process(exit_code);
}

std::uintptr_t window_proc_47ef5f(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  const auto callback = global_4bc014;
  if (message < 6U) {
    if (message == 5U) {
      if (wparam == 1U) {
        global_4bc02c = 1;
      } else if (wparam == 0U && global_4bc02c != 0U) {
        global_4bc02c = 0;
        resize_game_window_47ec82(
            std::bit_cast<std::int32_t>(read_renderer_u32(0x004b75b8U)),
            std::bit_cast<std::int32_t>(read_renderer_u32(0x004ba220U)),
            read_renderer_u32(0x004b9e08U));
      }
    } else if (message == 2U) {
      destroy_renderer_surfaces_47d107();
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
      const auto surface_count = global_4bc028;
      if (std::bit_cast<std::int32_t>(surface_count) > 0) {
        do {
          const auto surface_window = reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(read_surface_window(
                  0x004bbe80U + index * sizeof(std::uint32_t))));
          if (surface_window == window) break;
          ++index;
        } while (index < surface_count);
      }
      blend_surface_rectangle_47c966(
          static_cast<std::int32_t>(index), 0, 0,
          std::bit_cast<std::int32_t>(read_renderer_u32(
              advance_address(0x004b9220U, index))),
          std::bit_cast<std::int32_t>(read_renderer_u32(
              advance_address(0x004b9ae0U, index))));
      end_paint(window, paint.data());
      return 0;
    }
    if (message == 6U) {
      const auto activate_callback = global_4bc010;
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
    global_4bc014 = callback;
    if (message != 0x14U) {
      if (message != 0x10U) {
        return def_window_proc(window, message, wparam, lparam);
      }
      if (global_4bc014 != 0U) {
        global_4bc014 = 0;
        reinterpret_cast<void(__cdecl*)()>(
            static_cast<std::uintptr_t>(callback))();
        global_4bc014 = callback;
      }
    }
    return 0;
  }

  if (message < 0x101U) {
    if (message != 0x100U) {
      if (message == 0x7eU) {
        rebuild_surface_palette_47c754(
            std::bit_cast<std::int32_t>(read_renderer_u32(0x004b8bd8U)),
            std::bit_cast<std::int32_t>(read_renderer_u32(0x004b9ad8U)));
      }
      return def_window_proc(window, message, wparam, lparam);
    }
    translate_key_to_input_47f24b(static_cast<std::uint16_t>(wparam));
    return 0;
  }

  if (message == 0x102U) {
    enqueue_input_byte_47f210(static_cast<std::uint8_t>(wparam));
    return 0;
  }
  auto input_state = renderer_input_state_47eaf5();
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
    const auto surface_count = global_4bc028;
    if (legacy != 0U && std::bit_cast<std::int32_t>(surface_count) > 0) {
      std::uint32_t surface = 0;
      do {
        const auto dc = reinterpret_cast<void*>(
            static_cast<std::uintptr_t>(read_renderer_u32(
                advance_address(0x004b9948U, surface))));
        set_dib_color_table_47f402(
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
  set_renderer_input_state_47eaf5(input_state);
  return 0;
}

void initialize_renderer_surfaces_47cf49() noexcept {
  const std::uint32_t original_index = global_4bd044;
  const std::uint32_t count = global_4bc028;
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

  set_renderer_input_state_47eaf5(0U);
  write_renderer_u32(0x004ba210U, 0U);
  clear_input_queue_47cf49();

  if (std::bit_cast<std::int32_t>(count) > 0) {
    for (std::uint32_t index = 0;
         index < global_4bc028; ++index) {
      select_surface_draw_base_47cae3(
          std::bit_cast<std::int32_t>(index));
      refresh_surface_rectangle_47d340();
    }
  }
  select_surface_draw_base_47cae3(
      std::bit_cast<std::int32_t>(original_index));
  show_window(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          read_surface_window(0x004bbe80U))),
      5);
}

bool update_surface_frame_counter_47eba5(
    std::int32_t operation) noexcept {
  const auto read_counter = []() noexcept {
    return std::bit_cast<std::int32_t>(global_4bc018);
  };
  if (operation == 1) {
    if (read_counter() <= 0) return false;
    global_4bc018 =
        static_cast<std::uint32_t>(read_counter() - 1);
    if (global_4bc018 != 0U) return true;

    const auto index = global_4bd044;
    const auto word_offset =
        index * static_cast<std::uint32_t>(sizeof(std::uint32_t));
    blend_surface_rectangle_47c966(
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
    global_4bc018 = static_cast<std::uint32_t>(read_counter() + 1);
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

void add_surface_dirty_rectangle_47c883(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height) noexcept {
  if (width == 0 || height == 0) return;
  if (global_4bc018 == 0) {
    blend_surface_rectangle_47c966(
        static_cast<std::int32_t>(global_4bd044), x, y, width, height);
    return;
  }

  const std::uint32_t offset = global_4bd044 * sizeof(std::uint32_t);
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

void select_surface_draw_base_47cae3(std::int32_t surface_index) noexcept {
  if (surface_index >= std::bit_cast<std::int32_t>(global_4bc028)) return;
  global_4bd044 = static_cast<std::uint32_t>(surface_index);
  const std::uint32_t object_value = read_renderer_u32(
      0x004b7750U + static_cast<std::uint32_t>(surface_index) *
                        sizeof(std::uint32_t));
  std::array<std::uint8_t, 24> bitmap{};
  const auto bits = get_object_bits_47f3e6(reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(object_value)), bitmap.data());
  write_renderer_u32(
      0x004ba21cU,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(bits)));
}

void refresh_selected_surface_41e68f() noexcept {
  select_surface_draw_base_47cae3(0);
  refresh_surface_rectangle_47d340();
}

SurfaceUpdateSnapshot surface_update_snapshot() noexcept {
  const std::uint32_t index = global_4bd044;
  const std::uint32_t offset = index * sizeof(std::uint32_t);
  return {
      index,
      global_4bc018,
      global_4bc02c,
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
  snapshot.selected_index_4bd044 = global_4bd044;
  snapshot.surface_count_4bc028 = global_4bc028;
  snapshot.draw_base_4ba21c = read_renderer_u32(0x004ba21cU);
  snapshot.state_4ba3b8 = renderer_input_state_47eaf5();
  snapshot.state_4ba210 = read_renderer_u32(0x004ba210U);
  for (std::size_t index = 0; index < kSurfaceSnapshotCapacity; ++index) {
    const auto word = static_cast<std::uint32_t>(index);
    snapshot.widths_4b9220[index] =
        read_renderer_u32(advance_address(0x004b9220U, word));
    snapshot.heights_4b9ae0[index] =
        read_renderer_u32(advance_address(0x004b9ae0U, word));
    snapshot.modes_4b88b8[index] =
        read_renderer_u32(advance_address(0x004b88b8U, word));
    snapshot.masks_4b8278[index] =
        read_renderer_u32(advance_address(0x004b8278U, word));
    snapshot.primary_states_4ba3e0[index] =
        read_renderer_u32(advance_address(0x004ba3e0U, word));
    snapshot.secondary_states_4b75c0[index] =
        read_renderer_u32(advance_address(0x004b75c0U, word));
    snapshot.primary_colors_4b9c70[index] =
        read_renderer_u32(advance_address(0x004b9c70U, word));
    snapshot.primary_tails_4b93b8[index] =
        read_renderer_u32(advance_address(0x004b93b8U, word));
    snapshot.secondary_colors_4b80e8[index] =
        read_renderer_u32(advance_address(0x004b80e8U, word));
    snapshot.secondary_tails_4b8408[index] =
        read_renderer_u32(advance_address(0x004b8408U, word));
    snapshot.dirty_x_4b7dc8[index] =
        read_renderer_u32(advance_address(0x004b7dc8U, word));
    snapshot.dirty_y_4b7f58[index] =
        read_renderer_u32(advance_address(0x004b7f58U, word));
    snapshot.dirty_width_4b7a90[index] =
        read_renderer_u32(advance_address(0x004b7a90U, word));
    snapshot.dirty_height_4b7c20[index] =
        read_renderer_u32(advance_address(0x004b7c20U, word));
    snapshot.objects_4b7750[index] =
        read_renderer_u32(advance_address(0x004b7750U, word));
    snapshot.surfaces_4b9948[index] =
        read_renderer_u32(advance_address(0x004b9948U, word));
    snapshot.windows_4bbe80[index] =
        read_surface_window(advance_address(0x004bbe80U, word));
    snapshot.offsets_x_4b8598[index] =
        read_renderer_u32(advance_address(0x004b8598U, word * 2U));
    snapshot.offsets_y_4b859c[index] =
        read_renderer_u32(advance_address(0x004b859cU, word * 2U));
    snapshot.clip_left_4bd120[index] =
        read_clip_u32(advance_address(0x004bd120U, word * 4U));
    snapshot.clip_top_4bd124[index] =
        read_clip_u32(advance_address(0x004bd124U, word * 4U));
    snapshot.clip_right_4bd128[index] =
        read_clip_u32(advance_address(0x004bd128U, word * 4U));
    snapshot.clip_bottom_4bd12c[index] =
        read_clip_u32(advance_address(0x004bd12cU, word * 4U));
    snapshot.rect_x_4b8be0[index] =
        read_renderer_u32(advance_address(0x004b8be0U, word * 4U));
    snapshot.rect_y_4b8be4[index] =
        read_renderer_u32(advance_address(0x004b8be4U, word * 4U));
    snapshot.rect_width_4b8be8[index] =
        read_renderer_u32(advance_address(0x004b8be8U, word * 4U));
    snapshot.rect_height_4b8bec[index] =
        read_renderer_u32(advance_address(0x004b8becU, word * 4U));
    snapshot.values_4ba228[index] =
        read_renderer_u32(advance_address(0x004ba228U, word));
    snapshot.retained_objects_4b78f8[index] =
        read_renderer_u32(advance_address(0x004b78f8U, word));
    snapshot.vertical_orientations_4b8a48[index] =
        read_renderer_u32(advance_address(0x004b8a48U, word));
    snapshot.height_deltas_4ba570[index] =
        read_renderer_u32(advance_address(0x004ba570U, word));
  }
  snapshot.main_device_context_4b78e0 = read_renderer_u32(0x004b78e0U);
  snapshot.main_map_mode_4ba3bc = read_renderer_u32(0x004ba3bcU);
  snapshot.main_selected_0_4ba218 = read_renderer_u32(0x004ba218U);
  snapshot.main_selected_1_4b7a88 = read_renderer_u32(0x004b7a88U);
  snapshot.main_object_0_4b9e00 = read_renderer_u32(0x004b9e00U);
  snapshot.main_object_1_4b9e04 = read_renderer_u32(0x004b9e04U);
  snapshot.palette_4b8bdc = read_renderer_u32(0x004b8bdcU);
  const auto input_queue = input_queue_state_snapshot();
  snapshot.input_queue_count_4bc01c = input_queue.count;
  snapshot.input_queue_write_4bc020 = input_queue.write_index;
  snapshot.input_queue_read_4bc024 = input_queue.read_index;
  snapshot.input_queue_values_4ba3c0 = input_queue.values;
  return snapshot;
}

RendererSetupSnapshot renderer_setup_snapshot() noexcept {
  RendererSetupSnapshot snapshot{};
  snapshot.selected_index_4bd044 = global_4bd044;
  snapshot.surface_count_4bc028 = global_4bc028;
  snapshot.draw_base_4ba21c = read_renderer_u32(0x004ba21cU);
  snapshot.main_device_context_4b78e0 = read_renderer_u32(0x004b78e0U);
  snapshot.main_map_mode_4ba3bc = read_renderer_u32(0x004ba3bcU);
  snapshot.main_selected_0_4ba218 = read_renderer_u32(0x004ba218U);
  snapshot.main_selected_1_4b7a88 = read_renderer_u32(0x004b7a88U);
  snapshot.main_object_0_4b9e00 = read_renderer_u32(0x004b9e00U);
  snapshot.main_object_1_4b9e04 = read_renderer_u32(0x004b9e04U);
  snapshot.palette_4b8bdc = read_renderer_u32(0x004b8bdcU);
  snapshot.legacy_palette_mode_4b7db0 = read_renderer_u32(0x004b7db0U);
  for (std::size_t index = 0; index < kSurfaceSnapshotCapacity; ++index) {
    const auto word = static_cast<std::uint32_t>(index);
    snapshot.objects_4b7750[index] =
        read_renderer_u32(advance_address(0x004b7750U, word));
    snapshot.retained_4b78f8[index] =
        read_renderer_u32(advance_address(0x004b78f8U, word));
    snapshot.surfaces_4b9948[index] =
        read_renderer_u32(advance_address(0x004b9948U, word));
  }
  std::memcpy(snapshot.pre_renderer_state_4b7580.data(),
              pre_renderer_state.data(), pre_renderer_state.size());
  std::memcpy(snapshot.text_metrics_4bd0e0.data(), text_metrics.data(),
              text_metrics.size());
  return snapshot;
}

PaletteSnapshot palette_snapshot() noexcept {
  PaletteSnapshot snapshot{};
  snapshot.palette_4b8bdc = read_renderer_u32(0x004b8bdcU);
  snapshot.range_first_4b8bd8 = read_renderer_u32(0x004b8bd8U);
  snapshot.range_count_4b9ad8 = read_renderer_u32(0x004b9ad8U);
  snapshot.legacy_palette_mode_4b7db0 =
      read_renderer_u32(0x004b7db0U);
  snapshot.surface_count_4bc028 = global_4bc028;
  for (std::size_t index = 0; index < snapshot.palette_block_4b9548.size();
       ++index) {
    snapshot.palette_block_4b9548[index] = read_renderer_u8(
        0x004b9548U + static_cast<std::uint32_t>(index));
    snapshot.native_entries_4b9e10[index] = read_renderer_u8(
        0x004b9e10U + static_cast<std::uint32_t>(index));
  }
  return snapshot;
}

void expand_draw_palette_47d38d(
    std::uint32_t ignored, std::int32_t count,
    const std::uint8_t* source) noexcept {
  (void)ignored;
  global_4bd760 = std::bit_cast<std::uint32_t>(count);
  if (read_renderer_u32(advance_address(0x004b88b8U, global_4bd044)) != 7U) {
    std::uint32_t remaining =
        static_cast<std::uint32_t>(count) << 2U;
    std::size_t source_offset = 0;
    std::size_t destination_offset = 0;
    while (remaining != 0) {
      const std::uint8_t packed = source[source_offset++];
      draw_palette_block[destination_offset++] =
          static_cast<std::uint8_t>((packed >> 4U) + 0x10U);
      draw_palette_block[destination_offset++] =
          static_cast<std::uint8_t>((packed & 0x0fU) + 0x10U);
      --remaining;
    }
    copy_draw_palette_to_text_metrics();
    return;
  }
  const std::uint32_t byte_count =
      static_cast<std::uint32_t>(count) << 3U;
  if (byte_count != 0) {
    move_bytes_4807f0(draw_palette_block.data(), source, byte_count);
  }
  copy_draw_palette_to_text_metrics();
}

void expand_palette_bitmask_47d723(std::uint32_t bits) noexcept {
  const std::uint32_t index = global_4bd044;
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
    renderer_bss[offset] = static_cast<std::uint8_t>(
        (bits & 0x8000U) != 0U ? set_value : clear_value);
    bits <<= 1U;
  }
}

void reset_differential_draw_palette_state() noexcept {
  draw_palette_block.fill(0);
  copy_draw_palette_to_text_metrics();
  global_4bd760 = 0;
}

void clear_text_conversion_state_483790() noexcept {
  text_conversion_block.fill(0);
  global_4bcff0 = 0;
  global_4bd884 = 0;
  global_4bcff4 = 0;
  global_4bcff8 = 0;
  global_4bcffc = 0;
  global_4bd000 = 0;
}

std::uint8_t text_conversion_byte_4bcde8(std::size_t index) noexcept {
  return index < text_conversion_block.size() ? text_conversion_block[index] : 0;
}

std::uint8_t text_case_mapping_byte_4bcef0(std::size_t index) noexcept {
  return index < text_case_mapping.size() ? text_case_mapping[index] : 0;
}

void set_differential_global_value(std::uint32_t address,
                                   std::uint32_t value) noexcept {
  constexpr std::uint32_t action_record_base = 0x004a1b68U;
  constexpr std::size_t action_record_bytes = 0x200U * 0x48U;
  auto& object_storage = object_table_storage();
  if (address >= action_record_base &&
      address - action_record_base <= action_record_bytes - sizeof(value)) {
    const auto offset = static_cast<std::size_t>(
        (action_record_base - kObjectTableStorageBase) +
        (address - action_record_base));
    std::memcpy(object_storage.data() + offset, &value, sizeof(value));
    return;
  }
  if (address >= kUnitRecordBase4b2c50 &&
      address - kUnitRecordBase4b2c50 <=
          unit_records_4b2c50.size() - sizeof(value)) {
    const auto offset = static_cast<std::size_t>(
        address - kUnitRecordBase4b2c50);
    std::memcpy(unit_records_4b2c50.data() + offset, &value, sizeof(value));
    return;
  }
  if (address >= 0x004b0770U &&
      address - 0x004b0770U <=
          global_state_4b0770_bytes.size() - sizeof(value)) {
    if (address == 0x004b0770U || address == 0x004b0772U) {
      const auto word = static_cast<std::uint16_t>(value);
      std::memcpy(global_state_4b0770_bytes.data() +
                      (address - 0x004b0770U),
                  &word, sizeof(word));
      return;
    }
    std::memcpy(global_state_4b0770_bytes.data() +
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
    global_48baec = value;
    return;
  }
  if (address == 0x00497738U) {
    global_497738 = value;
    return;
  }
  if (address == 0x0049ceb4U) {
    global_49ceb4 = static_cast<std::uint16_t>(value);
    return;
  }
  if (address == 0x0049ceb6U) {
    global_49ceb6 = static_cast<std::uint16_t>(value);
    return;
  }
  if (address == 0x004b68c8U) {
    set_differential_native_object_value(address, value);
    return;
  }
  if (address == 0x004ba3b8U) {
    set_renderer_input_state_47eaf5(value);
    return;
  }
  if (address == 0x00498074U) {
    global_498074 = static_cast<std::uint16_t>(value);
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
    std::memcpy(text_conversion_block.data() + offset, &value, sizeof(value));
    return;
  }
  if (address >= kTextCaseMappingBase &&
      address - kTextCaseMappingBase <=
          text_case_mapping.size() - sizeof(value)) {
    const auto offset = static_cast<std::size_t>(
        address - kTextCaseMappingBase);
    std::memcpy(text_case_mapping.data() + offset, &value, sizeof(value));
    return;
  }
  if (pre_renderer_state_contains(address, sizeof(value))) {
    const auto offset = static_cast<std::size_t>(
        address - kPreRendererStateBase);
    std::memcpy(pre_renderer_state.data() + offset, &value, sizeof(value));
    return;
  }
  if (address >= kTextMetricsBase &&
      address - kTextMetricsBase <= kTextMetricsSize - sizeof(value)) {
    const auto offset = static_cast<std::size_t>(address - kTextMetricsBase);
    std::memcpy(text_metrics.data() + offset, &value, sizeof(value));
    copy_text_metrics_to_draw_palette();
    return;
  }
  if (draw_palette_contains(address, sizeof(value))) {
    write_draw_palette_u32(address, value);
    copy_draw_palette_to_text_metrics();
    return;
  }
  switch (address) {
    case 0x0048ecd4U: global_48ecd4 = value; break;
    case 0x004abf9cU: global_4abf9c = value; break;
    case 0x004ae4c0U: global_4ae4c0 = value; break;
    case 0x00497ae0U: global_497ae0 = static_cast<std::uint16_t>(value); break;
    case 0x00498070U: global_498070 = value; break;
    case 0x004b0770U:
      write_global_4b0770(static_cast<std::uint16_t>(value));
      break;
    case 0x004b0772U:
      write_global_word_4b0772(static_cast<std::uint16_t>(value));
      break;
    case 0x004b422cU:
      global_4b422c = static_cast<std::uint8_t>(value);
      global_4b422d = static_cast<std::uint8_t>(value >> 8U);
      break;
    case 0x004b422dU: global_4b422d = static_cast<std::uint8_t>(value); break;
    case 0x004b2c28U: global_4b2c28 = static_cast<std::uint8_t>(value); break;
    case 0x004b4230U: global_4b4230 = static_cast<std::uint8_t>(value); break;
    case 0x004ac63cU: global_4ac63c = static_cast<std::uint8_t>(value); break;
    case 0x004bcc3cU: global_4bcc3c = static_cast<std::uint8_t>(value); break;
    case 0x004bccd0U: global_4bccd0 = value; break;
    case 0x004bd004U: global_4bd004 = value; break;
    case 0x004bd044U: global_4bd044 = value; break;
    case 0x004b3d10U: set_flag_word_4b3d10(value); break;
    case 0x004bc010U: global_4bc010 = static_cast<std::uintptr_t>(value); break;
    case 0x004bc014U: global_4bc014 = static_cast<std::uintptr_t>(value); break;
    case 0x004bc018U: global_4bc018 = value; break;
    case 0x004bc028U: global_4bc028 = value; break;
    case 0x004bc02cU: global_4bc02c = value; break;
    case 0x004bc030U: global_4bc030 = value; break;
    case 0x004bcff0U: global_4bcff0 = value; break;
    case 0x004bd884U: global_4bd884 = value; break;
    case 0x004bcff4U: global_4bcff4 = value; break;
    case 0x004bcff8U: global_4bcff8 = value; break;
    case 0x004bcffcU: global_4bcffc = value; break;
    case 0x004bd000U: global_4bd000 = value; break;
    case 0x004bd018U: global_4bd018 = value; break;
    case 0x004bd020U: global_4bd020 = value; break;
    case 0x004bc01cU:
    case 0x004bc020U:
    case 0x004bc024U:
      set_differential_input_queue_value(address, value);
      break;
    default: break;
  }
}

std::uint8_t global_byte_4b2c28() noexcept {
  return global_4b2c28;
}

void set_global_byte_4b2c28(std::uint8_t value) noexcept {
  global_4b2c28 = value;
}

std::uint8_t global_byte_4b4230() noexcept {
  return global_4b4230;
}

void set_global_byte_4b4230(std::uint8_t value) noexcept {
  global_4b4230 = value;
}

void set_map_view_origin_49ceb4_49ceb6(std::uint16_t x,
                                       std::uint16_t y) noexcept {
  global_49ceb4 = x;
  global_49ceb6 = y;
}

std::array<std::uint32_t, 3> menu_reset_values_48bae0() noexcept {
  return menu_reset_values_storage_48bae0;
}

void set_menu_reset_values_48bae0(
    std::uint32_t value_48bae0, std::uint32_t value_48bae4,
    std::uint32_t value_48bae8) noexcept {
  menu_reset_values_storage_48bae0 = {
      value_48bae0, value_48bae4, value_48bae8};
}

std::uint8_t* differential_unit_record_4b2c50(
    std::uint32_t index) noexcept {
  if (index == kUnitRecordCount4b2c50) {
    return boundary_unit_record_4b3c7c.data();
  }
  const auto offset = static_cast<std::size_t>(
      index * kUnitRecordStride4b2c50);
  return offset < unit_records_4b2c50.size()
      ? unit_records_4b2c50.data() + offset
      : nullptr;
}

std::uint8_t* differential_action_record_4a1b68(
    std::uint32_t index) noexcept {
  constexpr std::uint32_t action_record_base = 0x004a1b68U;
  constexpr std::uint64_t action_record_stride = 0x48U;
  const auto offset = static_cast<std::uint64_t>(
      action_record_base - kObjectTableStorageBase) +
      static_cast<std::uint64_t>(index) * action_record_stride;
  auto& storage = object_table_storage();
  return offset + action_record_stride <= storage.size()
      ? storage.data() + offset : nullptr;
}

const std::uint8_t* differential_unit_records_4b2c50(
    std::size_t& byte_count) noexcept {
  byte_count = unit_records_4b2c50.size();
  return unit_records_4b2c50.data();
}

void seed_differential_unit_records_4b2c50(std::uint8_t value) noexcept {
  unit_records_4b2c50.fill(value);
  boundary_unit_record_4b3c7c.fill(value);
}

std::uint8_t* differential_global_object_4b4250(
    std::size_t& byte_count) noexcept {
  byte_count = global_object_4b4250.size();
  return global_object_4b4250.data();
}

std::uint8_t* differential_global_object_4b6c78(
    std::size_t& byte_count) noexcept {
  byte_count = global_object_4b6c78.size();
  return global_object_4b6c78.data();
}

std::uint8_t* differential_global_object_4b5df0(
    std::size_t& byte_count) noexcept {
  byte_count = global_object_4b5df0.size();
  return global_object_4b5df0.data();
}

GlobalStateSnapshot global_state_snapshot() noexcept {
  return {static_cast<std::uint32_t>(global_4bc014), global_4bcb88, global_48ecd4, global_4bcc48,
          global_4abf98, global_4abf9c, global_4af4bc, global_498074, global_4ae4c0,
          global_497ae0, global_492e20, global_492e08, global_4ae4bc,
          fixed_sound_state_4b69b0[0], fixed_sound_state_4b69b0[1],
          read_global_4b0770(),
          read_global_word_4b0772(),
          global_4ae4b8, global_4aab90, global_4aab94, global_4aeb48, global_4aab78,
          global_4af4b8, global_4ae4d8, global_4af4a0, global_4aeb60,
          global_4af488, global_4a1120, global_498070, global_4b422c,
          global_4b422d, global_4ac63c, global_4bcc3c,
          global_4bccd0, global_4bd004,
          read_renderer_u32(0x004b93b4U), global_4bc030,
          global_4bc028, global_4bc02c,
          global_49ceb4, global_49ceb6,
          global_48baec,
          global_497738,
          fixed_six_stride_state_snapshot(),
          fixed_text_layout_state_snapshot()};
}

std::uint32_t map_resource_selection_48baec() noexcept {
  return global_48baec;
}

void set_map_resource_selection_48baec(std::uint32_t value) noexcept {
  global_48baec = value;
}

std::uint32_t state_flag_497738() noexcept {
  return global_497738;
}

void set_state_flag_497738(std::uint32_t value) noexcept {
  global_497738 = value;
}

std::uint32_t flag_word_4b3d10() noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, fixed_condition_state_4b3d08() + 0x08U,
              sizeof(value));
  return value;
}

void set_flag_word_4b3d10(std::uint32_t value) noexcept {
  std::memcpy(fixed_condition_state_4b3d08() + 0x08U, &value,
              sizeof(value));
}

RendererGlobalSnapshot renderer_global_state_snapshot() noexcept {
  const std::uint32_t index = global_4bd044;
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
          draw_palette_block,
          global_4bd760,
          text_conversion_block,
          global_4bcff0,
          global_4bd884,
          global_4bcff4,
          global_4bcff8,
          global_4bcffc,
          global_4bd000,
          text_case_mapping,
          global_4bd018,
          global_4bd020,
          palette_bitmask_snapshot_4b78e8()};
}

}  // namespace caocao::native
