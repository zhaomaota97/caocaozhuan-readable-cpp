#include <caocao/native/win32_image_wrappers.hpp>

#include <caocao/native/audio_output.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commctrl.h>

#include <array>
#include <cstdio>
#include <cstring>

namespace caocao::native {

namespace {

void trace_holder_word(std::uint32_t value) noexcept {
  constexpr char digits[] = {'0', '1', '2', '3', '4', '5', '6', '7',
                             '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};
  for (int shift = 28; shift >= 0; shift -= 4) {
    std::fputc(digits[(value >> shift) & 0x0FU], stderr);
  }
}

void trace_memory_holder(const void* holder, char phase) noexcept {
  if (!readable_runtime_trace_enabled()) return;
  const auto* fields = static_cast<const std::uint8_t*>(holder);
  std::uint32_t size = 0;
  std::uint32_t handle_value = 0;
  std::uint32_t locked_value = 0;
  std::memcpy(&size, fields + 4, sizeof(size));
  std::memcpy(&handle_value, fields + 8, sizeof(handle_value));
  std::memcpy(&locked_value, fields + 0x0C, sizeof(locked_value));
  std::fputc('|', stderr);
  std::fputc('H', stderr);
  std::fputc(phase, stderr);
  std::fputc(':', stderr);
  trace_holder_word(size);
  std::fputc(':', stderr);
  trace_holder_word(handle_value);
  std::fputc(':', stderr);
  trace_holder_word(locked_value);
  std::fputc(':', stderr);
  trace_holder_word(fields[0x10]);
  std::fputc('|', stderr);
  std::fflush(stderr);
}

void trace_holder_address(const void* holder) noexcept {
  if (!readable_runtime_trace_enabled()) return;
  MEMORY_BASIC_INFORMATION information{};
  const auto address = reinterpret_cast<std::uintptr_t>(holder);
  const auto queried = ::VirtualQuery(
      holder, &information, sizeof(information));
  std::fputc('|', stderr);
  std::fputc('Q', stderr);
  std::fputc(':', stderr);
  trace_holder_word(static_cast<std::uint32_t>(address));
  std::fputc(':', stderr);
  trace_holder_word(static_cast<std::uint32_t>(queried));
  if (queried != 0U) {
    std::fputc(':', stderr);
    trace_holder_word(static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(information.BaseAddress)));
    std::fputc(':', stderr);
    trace_holder_word(information.State);
    std::fputc(':', stderr);
    trace_holder_word(information.Protect);
  }
  std::fputc('|', stderr);
  std::fflush(stderr);
}

bool trace_canary_enabled() noexcept {
  char option[2]{};
  return readable_runtime_trace_enabled() &&
      ::GetEnvironmentVariableA(
          "CAOCAO_TRACE_CANARY", option, sizeof(option)) != 0U;
}

void trace_canary(const void* holder) noexcept {
  if (!trace_canary_enabled()) return;
  const auto* fields = static_cast<const std::uint8_t*>(holder);
  std::uint32_t size = 0;
  std::uint32_t locked_value = 0;
  std::memcpy(&size, fields + 4, sizeof(size));
  std::memcpy(&locked_value, fields + 0x0C, sizeof(locked_value));
  const auto* bytes = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(locked_value));
  std::uint32_t changed = 0;
  std::uint32_t first_changed = 0xFFFFFFFFU;
  std::uint32_t last_changed = 0;
  for (std::uint32_t index = 0; index < 0x10000U; ++index) {
    if (bytes[size + index] != 0xA5U) {
      if (first_changed == 0xFFFFFFFFU) first_changed = index;
      last_changed = index;
      ++changed;
    }
  }
  std::fputc('|', stderr);
  std::fputc('G', stderr);
  trace_holder_word(changed);
  std::fputc(':', stderr);
  trace_holder_word(first_changed);
  std::fputc(':', stderr);
  trace_holder_word(last_changed);
  std::fputc('|', stderr);
  std::fflush(stderr);
}

std::uint32_t __stdcall system_set_dib_color_table(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* colors) noexcept {
  return ::SetDIBColorTable(
      static_cast<HDC>(device_context), first, count,
      static_cast<RGBQUAD*>(colors));
}

void* __stdcall system_create_dib_section(
    void* device_context, const void* bitmap_info, std::uint32_t usage,
    void** bits, void* section, std::uint32_t offset) noexcept {
  return ::CreateDIBSection(
      static_cast<HDC>(device_context),
      static_cast<const BITMAPINFO*>(bitmap_info), usage, bits,
      static_cast<HANDLE>(section), offset);
}

std::int32_t __stdcall system_get_object(
    void* object, std::int32_t size, void* output) noexcept {
  return ::GetObjectA(static_cast<HANDLE>(object), size, output);
}

std::int32_t __stdcall system_bitblt(
    void* destination, std::int32_t destination_x, std::int32_t destination_y,
    std::int32_t width, std::int32_t height, void* source,
    std::int32_t source_x, std::int32_t source_y,
    std::uint32_t operation) noexcept {
  return ::BitBlt(static_cast<HDC>(destination), destination_x, destination_y,
                  width, height, static_cast<HDC>(source), source_x, source_y,
                  operation);
}

std::uint32_t __stdcall system_get_palette_entries(
    void* palette, std::uint32_t first, std::uint32_t count,
    void* entries) noexcept {
  return ::GetPaletteEntries(static_cast<HPALETTE>(palette), first, count,
                             static_cast<PALETTEENTRY*>(entries));
}

void* __stdcall system_get_device_context(void* window) noexcept {
  return ::GetDC(static_cast<HWND>(window));
}

std::int32_t __stdcall system_release_device_context(
    void* window, void* device_context) noexcept {
  return ::ReleaseDC(static_cast<HWND>(window), static_cast<HDC>(device_context));
}

void* __stdcall system_select_palette(
    void* device_context, void* palette, std::int32_t background) noexcept {
  return ::SelectPalette(static_cast<HDC>(device_context),
                         static_cast<HPALETTE>(palette), background);
}

std::uint32_t __stdcall system_realize_palette(void* device_context) noexcept {
  return ::RealizePalette(static_cast<HDC>(device_context));
}

std::uint32_t __stdcall system_animate_palette(
    void* palette, std::uint32_t first, std::uint32_t count,
    void* entries) noexcept {
  return ::AnimatePalette(static_cast<HPALETTE>(palette), first, count,
                          static_cast<const PALETTEENTRY*>(entries));
}

void* __stdcall system_create_palette(const void* palette) noexcept {
  return ::CreatePalette(static_cast<const LOGPALETTE*>(palette));
}

std::uint32_t __stdcall system_get_system_palette_entries(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* entries) noexcept {
  return ::GetSystemPaletteEntries(
      static_cast<HDC>(device_context), first, count,
      static_cast<PALETTEENTRY*>(entries));
}

std::int32_t __stdcall system_get_device_caps(
    void* device_context, std::int32_t index) noexcept {
  return ::GetDeviceCaps(static_cast<HDC>(device_context), index);
}

std::int32_t __stdcall system_invalidate_rect(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  return ::InvalidateRect(static_cast<HWND>(window),
                          static_cast<const RECT*>(rectangle), erase);
}

std::int32_t __stdcall system_update_window(void* window) noexcept {
  return ::UpdateWindow(static_cast<HWND>(window));
}

std::int32_t __stdcall system_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void* __stdcall system_begin_paint(void* window, void* paint) noexcept {
  return ::BeginPaint(static_cast<HWND>(window),
                      static_cast<PAINTSTRUCT*>(paint));
}

std::int32_t __stdcall system_end_paint(
    void* window, const void* paint) noexcept {
  return ::EndPaint(static_cast<HWND>(window),
                    static_cast<const PAINTSTRUCT*>(paint));
}

std::uintptr_t __stdcall system_def_window_proc(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::DefWindowProcA(static_cast<HWND>(window), message, wparam, lparam);
}

void* __stdcall system_load_cursor(
    void* instance, const void* cursor_name) noexcept {
  return ::LoadCursorA(static_cast<HINSTANCE>(instance),
                       static_cast<LPCSTR>(cursor_name));
}

void* __stdcall system_load_icon(
    void* instance, const void* icon_name) noexcept {
  return ::LoadIconA(static_cast<HINSTANCE>(instance),
                     static_cast<LPCSTR>(icon_name));
}

std::uint32_t __stdcall system_register_class(
    const void* window_class) noexcept {
  return ::RegisterClassA(static_cast<const WNDCLASSA*>(window_class));
}

void __stdcall system_post_quit_message(std::int32_t exit_code) noexcept {
  ::PostQuitMessage(exit_code);
}

std::int32_t __stdcall system_destroy_window(void* window) noexcept {
  return ::DestroyWindow(static_cast<HWND>(window));
}

void __stdcall system_exit_process(std::uint32_t exit_code) noexcept {
  ::ExitProcess(exit_code);
}

std::int32_t __stdcall system_image_list_destroy(void* image_list) noexcept {
  return ::ImageList_Destroy(static_cast<HIMAGELIST>(image_list));
}

void* __stdcall system_image_list_get_icon(
    void* image_list, std::int32_t index, std::uint32_t flags) noexcept {
  return ::ImageList_GetIcon(static_cast<HIMAGELIST>(image_list), index, flags);
}

std::int32_t __stdcall system_image_list_draw(
    void* image_list, std::int32_t index, void* device_context,
    std::int32_t x, std::int32_t y, std::uint32_t flags) noexcept {
  return ::ImageList_Draw(static_cast<HIMAGELIST>(image_list), index,
                          static_cast<HDC>(device_context), x, y, flags);
}

std::int32_t __stdcall system_image_list_get_icon_size(
    void* image_list, std::int32_t* width, std::int32_t* height) noexcept {
  return ::ImageList_GetIconSize(static_cast<HIMAGELIST>(image_list), width,
                                 height);
}

std::int32_t __stdcall system_delete_object(void* object) noexcept {
  return ::DeleteObject(static_cast<HGDIOBJ>(object));
}

std::int32_t __stdcall system_set_map_mode(
    void* device_context, std::int32_t mode) noexcept {
  return ::SetMapMode(static_cast<HDC>(device_context), mode);
}

void* __stdcall system_select_object(
    void* device_context, void* object) noexcept {
  return ::SelectObject(static_cast<HDC>(device_context),
                        static_cast<HGDIOBJ>(object));
}

std::int32_t __stdcall system_delete_device_context(void* device_context) noexcept {
  return ::DeleteDC(static_cast<HDC>(device_context));
}

void* __stdcall system_create_compatible_device_context(
    void* device_context) noexcept {
  return ::CreateCompatibleDC(static_cast<HDC>(device_context));
}

std::int32_t __stdcall system_set_stretch_blt_mode(
    void* device_context, std::int32_t mode) noexcept {
  return ::SetStretchBltMode(static_cast<HDC>(device_context), mode);
}

void* __stdcall system_global_alloc(
    std::uint32_t flags, std::uintptr_t size) noexcept {
  return ::GlobalAlloc(flags, size);
}

void* __stdcall system_global_lock(void* memory) noexcept {
  return ::GlobalLock(static_cast<HGLOBAL>(memory));
}

std::int32_t __stdcall system_global_unlock(void* memory) noexcept {
  return ::GlobalUnlock(static_cast<HGLOBAL>(memory));
}

void* __stdcall system_global_free(void* memory) noexcept {
  return ::GlobalFree(static_cast<HGLOBAL>(memory));
}

std::int32_t __stdcall system_is_bad_read_ptr(
    const void* pointer, std::uintptr_t size) noexcept {
  return ::IsBadReadPtr(pointer, size);
}

std::int32_t __stdcall system_is_bad_write_ptr(
    const void* pointer, std::uintptr_t size) noexcept {
  return ::IsBadWritePtr(const_cast<void*>(pointer), size);
}

std::int32_t __stdcall system_is_bad_code_ptr(const void* pointer) noexcept {
  return ::IsBadCodePtr(reinterpret_cast<FARPROC>(const_cast<void*>(pointer)));
}

CDAudioEntry resolve_cd_audio(const char* name) noexcept {
  HMODULE module = ::GetModuleHandleA("koeicda.dll");
  if (module == nullptr) return nullptr;
  return reinterpret_cast<CDAudioEntry>(::GetProcAddress(module, name));
}

std::uint32_t call_cd_audio(const char* name, void* device) noexcept {
  record_audio_request({AudioRequestKind::cd_audio,
                        AudioRequestAction::other, name, 0, 0, 0});
  if (is_audio_output_muted()) return 1U;
  CDAudioEntry entry = resolve_cd_audio(name);
  return entry == nullptr ? 0U : entry(device);
}

std::uint32_t __cdecl system_cd_audio_pause(void* device) noexcept {
  return call_cd_audio("CDAudioPause", device);
}

std::uint32_t __cdecl system_cd_audio_resume(void* device) noexcept {
  return call_cd_audio("CDAudioResume", device);
}

std::uint32_t __cdecl system_cd_audio_is_playing(void* device) noexcept {
  return call_cd_audio("CDAudioIsPlaying", device);
}

std::uint32_t __cdecl system_cd_audio_get_num_tracks(void* device) noexcept {
  return call_cd_audio("CDAudioGetNumTracks", device);
}

void* __stdcall system_create_font(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept {
  return ::CreateFontA(height, width, escapement, orientation, weight,
                       italic, underline, strike_out, character_set,
                       output_precision, clip_precision, quality,
                       pitch_and_family, face_name);
}

void* __stdcall system_create_dib_bitmap(
    void* device_context, const void* bitmap_info_header,
    std::uint32_t init, const void* bits, const void* bitmap_info,
    std::uint32_t usage) noexcept {
  return ::CreateDIBitmap(
      static_cast<HDC>(device_context),
      static_cast<const BITMAPINFOHEADER*>(bitmap_info_header), init,
      const_cast<void*>(bits), static_cast<const BITMAPINFO*>(bitmap_info),
      usage);
}

std::int32_t __stdcall system_get_text_metrics(
    void* device_context, void* metrics) noexcept {
  static_assert(sizeof(TEXTMETRICA) == 0x38,
                "native x86 TEXTMETRICA layout changed");
  return ::GetTextMetricsA(static_cast<HDC>(device_context),
                           static_cast<TEXTMETRICA*>(metrics));
}

std::int32_t __stdcall system_get_version_ex(void* version_info) noexcept {
#pragma warning(push)
#pragma warning(disable : 4996)
  return ::GetVersionExA(static_cast<OSVERSIONINFOA*>(version_info));
#pragma warning(pop)
}

SetDibColorTableEntry set_dib_color_table_entry =
    &system_set_dib_color_table;
CreateDibSectionEntry create_dib_section_entry =
    &system_create_dib_section;
GetObjectEntry get_object_entry = &system_get_object;
BitBltEntry bitblt_entry = &system_bitblt;
GetPaletteEntriesEntry get_palette_entries_entry =
    &system_get_palette_entries;
GetDeviceContextEntry get_device_context_entry = &system_get_device_context;
ReleaseDeviceContextEntry release_device_context_entry =
    &system_release_device_context;
SelectPaletteEntry select_palette_entry = &system_select_palette;
RealizePaletteEntry realize_palette_entry = &system_realize_palette;
AnimatePaletteEntry animate_palette_entry = &system_animate_palette;
CreatePaletteEntry create_palette_entry = &system_create_palette;
GetSystemPaletteEntriesEntry get_system_palette_entries_entry =
    &system_get_system_palette_entries;
GetDeviceCapsEntry get_device_caps_entry = &system_get_device_caps;
InvalidateRectEntry invalidate_rect_entry = &system_invalidate_rect;
UpdateWindowEntry update_window_entry = &system_update_window;
ShowWindowEntry show_window_entry = &system_show_window;
BeginPaintEntry begin_paint_entry = &system_begin_paint;
EndPaintEntry end_paint_entry = &system_end_paint;
DefWindowProcEntry def_window_proc_entry = &system_def_window_proc;
LoadCursorEntry load_cursor_entry = &system_load_cursor;
LoadIconEntry load_icon_entry = &system_load_icon;
RegisterClassEntry register_class_entry = &system_register_class;
PostQuitMessageEntry post_quit_message_entry = &system_post_quit_message;
DestroyWindowEntry destroy_window_entry = &system_destroy_window;
ExitProcessEntry exit_process_entry = &system_exit_process;
ImageListDestroyEntry image_list_destroy_entry = &system_image_list_destroy;
ImageListGetIconEntry image_list_get_icon_entry = &system_image_list_get_icon;
ImageListDrawEntry image_list_draw_entry = &system_image_list_draw;
ImageListGetIconSizeEntry image_list_get_icon_size_entry =
    &system_image_list_get_icon_size;
DeleteObjectEntry delete_object_entry = &system_delete_object;
SetMapModeEntry set_map_mode_entry = &system_set_map_mode;
SelectObjectEntry select_object_entry = &system_select_object;
DeleteDeviceContextEntry delete_device_context_entry =
    &system_delete_device_context;
CreateCompatibleDeviceContextEntry create_compatible_device_context_entry =
    &system_create_compatible_device_context;
SetStretchBltModeEntry set_stretch_blt_mode_entry =
    &system_set_stretch_blt_mode;
GlobalAllocEntry global_alloc_entry = &system_global_alloc;
GlobalLockEntry global_lock_entry = &system_global_lock;
GlobalUnlockEntry global_unlock_entry = &system_global_unlock;
GlobalFreeEntry global_free_entry = &system_global_free;
PointerCheckEntry is_bad_read_ptr_entry = &system_is_bad_read_ptr;
PointerCheckEntry is_bad_write_ptr_entry = &system_is_bad_write_ptr;
CodePointerCheckEntry is_bad_code_ptr_entry = &system_is_bad_code_ptr;
CDAudioEntry cd_audio_pause_entry = &system_cd_audio_pause;
CDAudioEntry cd_audio_resume_entry = &system_cd_audio_resume;
CDAudioEntry cd_audio_is_playing_entry = &system_cd_audio_is_playing;
CDAudioEntry cd_audio_get_num_tracks_entry = &system_cd_audio_get_num_tracks;
CreateFontEntry create_font_entry = &system_create_font;
CreateDibBitmapEntry create_dib_bitmap_entry = &system_create_dib_bitmap;
GetTextMetricsEntry get_text_metrics_entry = &system_get_text_metrics;
GetVersionExEntry get_version_ex_entry = &system_get_version_ex;

}  // namespace

void set_set_dib_color_table_entry(SetDibColorTableEntry entry) noexcept {
  set_dib_color_table_entry = entry;
}

SetDibColorTableEntry get_set_dib_color_table_entry() noexcept {
  return set_dib_color_table_entry;
}

void set_create_dib_section_entry(CreateDibSectionEntry entry) noexcept {
  create_dib_section_entry = entry;
}

CreateDibSectionEntry get_create_dib_section_entry() noexcept {
  return create_dib_section_entry;
}

void set_get_object_entry(GetObjectEntry entry) noexcept {
  get_object_entry = entry;
}

GetObjectEntry get_get_object_entry() noexcept {
  return get_object_entry;
}

void set_bitblt_entry(BitBltEntry entry) noexcept {
  bitblt_entry = entry;
}

BitBltEntry get_bitblt_entry() noexcept {
  return bitblt_entry;
}

void set_get_palette_entries_entry(GetPaletteEntriesEntry entry) noexcept {
  get_palette_entries_entry = entry;
}

GetPaletteEntriesEntry get_get_palette_entries_entry() noexcept {
  return get_palette_entries_entry;
}

void set_get_device_context_entry(GetDeviceContextEntry entry) noexcept {
  get_device_context_entry = entry;
}

GetDeviceContextEntry get_get_device_context_entry() noexcept {
  return get_device_context_entry;
}

void set_release_device_context_entry(ReleaseDeviceContextEntry entry) noexcept {
  release_device_context_entry = entry;
}

ReleaseDeviceContextEntry get_release_device_context_entry() noexcept {
  return release_device_context_entry;
}

void set_select_palette_entry(SelectPaletteEntry entry) noexcept {
  select_palette_entry = entry;
}

SelectPaletteEntry get_select_palette_entry() noexcept {
  return select_palette_entry;
}

void set_realize_palette_entry(RealizePaletteEntry entry) noexcept {
  realize_palette_entry = entry;
}

RealizePaletteEntry get_realize_palette_entry() noexcept {
  return realize_palette_entry;
}

void set_animate_palette_entry(AnimatePaletteEntry entry) noexcept {
  animate_palette_entry = entry;
}

AnimatePaletteEntry get_animate_palette_entry() noexcept {
  return animate_palette_entry;
}

void set_create_palette_entry(CreatePaletteEntry entry) noexcept {
  create_palette_entry = entry;
}

CreatePaletteEntry get_create_palette_entry() noexcept {
  return create_palette_entry;
}

void set_get_system_palette_entries_entry(
    GetSystemPaletteEntriesEntry entry) noexcept {
  get_system_palette_entries_entry = entry;
}

GetSystemPaletteEntriesEntry get_get_system_palette_entries_entry() noexcept {
  return get_system_palette_entries_entry;
}

void set_get_device_caps_entry(GetDeviceCapsEntry entry) noexcept {
  get_device_caps_entry = entry;
}

GetDeviceCapsEntry get_get_device_caps_entry() noexcept {
  return get_device_caps_entry;
}

void set_invalidate_rect_entry(InvalidateRectEntry entry) noexcept {
  invalidate_rect_entry = entry;
}

InvalidateRectEntry get_invalidate_rect_entry() noexcept {
  return invalidate_rect_entry;
}

void set_update_window_entry(UpdateWindowEntry entry) noexcept {
  update_window_entry = entry;
}

UpdateWindowEntry get_update_window_entry() noexcept {
  return update_window_entry;
}

void set_show_window_entry(ShowWindowEntry entry) noexcept {
  show_window_entry = entry;
}

ShowWindowEntry get_show_window_entry() noexcept {
  return show_window_entry;
}

void set_begin_paint_entry(BeginPaintEntry entry) noexcept {
  begin_paint_entry = entry;
}

BeginPaintEntry get_begin_paint_entry() noexcept {
  return begin_paint_entry;
}

void set_end_paint_entry(EndPaintEntry entry) noexcept {
  end_paint_entry = entry;
}

EndPaintEntry get_end_paint_entry() noexcept {
  return end_paint_entry;
}

void set_def_window_proc_entry(DefWindowProcEntry entry) noexcept {
  def_window_proc_entry = entry;
}

DefWindowProcEntry get_def_window_proc_entry() noexcept {
  return def_window_proc_entry;
}

void set_load_cursor_entry(LoadCursorEntry entry) noexcept {
  load_cursor_entry = entry;
}

LoadCursorEntry get_load_cursor_entry() noexcept {
  return load_cursor_entry;
}

void set_load_icon_entry(LoadIconEntry entry) noexcept {
  load_icon_entry = entry;
}

LoadIconEntry get_load_icon_entry() noexcept {
  return load_icon_entry;
}

void set_register_class_entry(RegisterClassEntry entry) noexcept {
  register_class_entry = entry;
}

RegisterClassEntry get_register_class_entry() noexcept {
  return register_class_entry;
}

void set_post_quit_message_entry(PostQuitMessageEntry entry) noexcept {
  post_quit_message_entry = entry;
}

PostQuitMessageEntry get_post_quit_message_entry() noexcept {
  return post_quit_message_entry;
}

void set_destroy_window_entry(DestroyWindowEntry entry) noexcept {
  destroy_window_entry = entry;
}

DestroyWindowEntry get_destroy_window_entry() noexcept {
  return destroy_window_entry;
}

void set_exit_process_entry(ExitProcessEntry entry) noexcept {
  exit_process_entry = entry;
}

ExitProcessEntry get_exit_process_entry() noexcept {
  return exit_process_entry;
}

void set_image_list_destroy_entry(ImageListDestroyEntry entry) noexcept {
  image_list_destroy_entry = entry;
}

ImageListDestroyEntry get_image_list_destroy_entry() noexcept {
  return image_list_destroy_entry;
}

void set_image_list_get_icon_entry(ImageListGetIconEntry entry) noexcept {
  image_list_get_icon_entry = entry;
}

ImageListGetIconEntry get_image_list_get_icon_entry() noexcept {
  return image_list_get_icon_entry;
}

void set_image_list_draw_entry(ImageListDrawEntry entry) noexcept {
  image_list_draw_entry = entry;
}

ImageListDrawEntry get_image_list_draw_entry() noexcept {
  return image_list_draw_entry;
}

void set_image_list_get_icon_size_entry(
    ImageListGetIconSizeEntry entry) noexcept {
  image_list_get_icon_size_entry = entry;
}

ImageListGetIconSizeEntry get_image_list_get_icon_size_entry() noexcept {
  return image_list_get_icon_size_entry;
}

void set_delete_object_entry(DeleteObjectEntry entry) noexcept {
  delete_object_entry = entry;
}

DeleteObjectEntry get_delete_object_entry() noexcept {
  return delete_object_entry;
}

void set_set_map_mode_entry(SetMapModeEntry entry) noexcept {
  set_map_mode_entry = entry;
}

SetMapModeEntry get_set_map_mode_entry() noexcept {
  return set_map_mode_entry;
}

void set_select_object_entry(SelectObjectEntry entry) noexcept {
  select_object_entry = entry;
}

SelectObjectEntry get_select_object_entry() noexcept {
  return select_object_entry;
}

void set_delete_device_context_entry(DeleteDeviceContextEntry entry) noexcept {
  delete_device_context_entry = entry;
}

DeleteDeviceContextEntry get_delete_device_context_entry() noexcept {
  return delete_device_context_entry;
}

void set_create_compatible_device_context_entry(
    CreateCompatibleDeviceContextEntry entry) noexcept {
  create_compatible_device_context_entry = entry;
}

CreateCompatibleDeviceContextEntry
get_create_compatible_device_context_entry() noexcept {
  return create_compatible_device_context_entry;
}

void set_set_stretch_blt_mode_entry(SetStretchBltModeEntry entry) noexcept {
  set_stretch_blt_mode_entry = entry;
}

SetStretchBltModeEntry get_set_stretch_blt_mode_entry() noexcept {
  return set_stretch_blt_mode_entry;
}

void set_global_alloc_entry(GlobalAllocEntry entry) noexcept {
  global_alloc_entry = entry;
}

GlobalAllocEntry get_global_alloc_entry() noexcept {
  return global_alloc_entry;
}

void set_global_lock_entry(GlobalLockEntry entry) noexcept {
  global_lock_entry = entry;
}

GlobalLockEntry get_global_lock_entry() noexcept {
  return global_lock_entry;
}

void set_global_unlock_entry(GlobalUnlockEntry entry) noexcept {
  global_unlock_entry = entry;
}

GlobalUnlockEntry get_global_unlock_entry() noexcept {
  return global_unlock_entry;
}

void set_global_free_entry(GlobalFreeEntry entry) noexcept {
  global_free_entry = entry;
}

GlobalFreeEntry get_global_free_entry() noexcept {
  return global_free_entry;
}

void set_is_bad_read_ptr_entry(PointerCheckEntry entry) noexcept {
  is_bad_read_ptr_entry = entry;
}

PointerCheckEntry get_is_bad_read_ptr_entry() noexcept {
  return is_bad_read_ptr_entry;
}

void set_is_bad_write_ptr_entry(PointerCheckEntry entry) noexcept {
  is_bad_write_ptr_entry = entry;
}

PointerCheckEntry get_is_bad_write_ptr_entry() noexcept {
  return is_bad_write_ptr_entry;
}

void set_is_bad_code_ptr_entry(CodePointerCheckEntry entry) noexcept {
  is_bad_code_ptr_entry = entry;
}

CodePointerCheckEntry get_is_bad_code_ptr_entry() noexcept {
  return is_bad_code_ptr_entry;
}

void set_cd_audio_pause_entry(CDAudioEntry entry) noexcept {
  cd_audio_pause_entry = entry;
}

CDAudioEntry get_cd_audio_pause_entry() noexcept {
  return cd_audio_pause_entry;
}

void set_cd_audio_resume_entry(CDAudioEntry entry) noexcept {
  cd_audio_resume_entry = entry;
}

CDAudioEntry get_cd_audio_resume_entry() noexcept {
  return cd_audio_resume_entry;
}

void set_cd_audio_is_playing_entry(CDAudioEntry entry) noexcept {
  cd_audio_is_playing_entry = entry;
}

CDAudioEntry get_cd_audio_is_playing_entry() noexcept {
  return cd_audio_is_playing_entry;
}

void set_cd_audio_get_num_tracks_entry(CDAudioEntry entry) noexcept {
  cd_audio_get_num_tracks_entry = entry;
}

CDAudioEntry get_cd_audio_get_num_tracks_entry() noexcept {
  return cd_audio_get_num_tracks_entry;
}

void set_create_font_entry(CreateFontEntry entry) noexcept {
  create_font_entry = entry;
}

CreateFontEntry get_create_font_entry() noexcept {
  return create_font_entry;
}

void set_create_dib_bitmap_entry(CreateDibBitmapEntry entry) noexcept {
  create_dib_bitmap_entry = entry;
}

CreateDibBitmapEntry get_create_dib_bitmap_entry() noexcept {
  return create_dib_bitmap_entry;
}

void set_get_text_metrics_entry(GetTextMetricsEntry entry) noexcept {
  get_text_metrics_entry = entry;
}

GetTextMetricsEntry get_get_text_metrics_entry() noexcept {
  return get_text_metrics_entry;
}

void set_get_version_ex_entry(GetVersionExEntry entry) noexcept {
  get_version_ex_entry = entry;
}

GetVersionExEntry get_get_version_ex_entry() noexcept {
  return get_version_ex_entry;
}

std::uint32_t __stdcall set_dib_color_table(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* colors) noexcept {
  return set_dib_color_table_entry(device_context, first, count, colors);
}

void* __stdcall create_dib_section(
    void* device_context, const void* bitmap_info, void** bits) noexcept {
  return create_dib_section_entry(
      device_context, bitmap_info, 0U, bits, nullptr, 0U);
}

void* __stdcall get_object_bits(
    void* object, void* bitmap_output) noexcept {
  // Recovery from the native `ret 8` and its caller proves this is a two
  // argument function: the caller supplies the 24-byte BITMAP buffer.
  get_object_entry(object, 24, bitmap_output);
  std::uint32_t bits = 0;
  std::memcpy(&bits, static_cast<std::uint8_t*>(bitmap_output) + 20,
              sizeof(bits));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(bits));
}

std::int32_t __stdcall bitblt_copy(
    void* destination, std::int32_t destination_x, std::int32_t destination_y,
    std::int32_t width, std::int32_t height, void* source,
    std::int32_t source_x, std::int32_t source_y) noexcept {
  return bitblt_entry(destination, destination_x, destination_y, width, height,
                      source, source_x, source_y, 0x00CC0020U);
}

std::uint32_t get_palette_entries(
    void* palette, std::uint32_t first, std::uint32_t count,
    void* entries) noexcept {
  return get_palette_entries_entry(palette, first, count, entries);
}

void* get_device_context(void* window) noexcept {
  return get_device_context_entry(window);
}

std::int32_t release_device_context(
    void* window, void* device_context) noexcept {
  return release_device_context_entry(window, device_context);
}

void* select_palette(
    void* device_context, void* palette, std::int32_t background) noexcept {
  return select_palette_entry(device_context, palette, background);
}

std::uint32_t realize_palette(void* device_context) noexcept {
  return realize_palette_entry(device_context);
}

std::uint32_t animate_palette(
    void* palette, std::uint32_t first, std::uint32_t count,
    void* entries) noexcept {
  return animate_palette_entry(palette, first, count, entries);
}

void* create_palette(const void* palette) noexcept {
  return create_palette_entry(palette);
}

std::uint32_t get_system_palette_entries(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* entries) noexcept {
  return get_system_palette_entries_entry(
      device_context, first, count, entries);
}

std::int32_t get_device_caps(
    void* device_context, std::int32_t index) noexcept {
  return get_device_caps_entry(device_context, index);
}

std::int32_t invalidate_rect(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  return invalidate_rect_entry(window, rectangle, erase);
}

std::int32_t update_window(void* window) noexcept {
  return update_window_entry(window);
}

std::int32_t show_window(void* window, std::int32_t command) noexcept {
  return show_window_entry(window, command);
}

void* begin_paint(void* window, void* paint) noexcept {
  return begin_paint_entry(window, paint);
}

std::int32_t end_paint(void* window, const void* paint) noexcept {
  return end_paint_entry(window, paint);
}

std::uintptr_t def_window_proc(void* window, std::uint32_t message,
                               std::uintptr_t wparam,
                               std::intptr_t lparam) noexcept {
  return def_window_proc_entry(window, message, wparam, lparam);
}

void* __stdcall load_cursor(void* instance, const void* cursor_name) noexcept {
  return load_cursor_entry(instance, cursor_name);
}

void* __stdcall load_icon(void* instance, const void* icon_name) noexcept {
  return load_icon_entry(instance, icon_name);
}

std::uint32_t __stdcall register_class(
    const void* window_class) noexcept {
  return register_class_entry(window_class);
}

void post_quit_message(std::int32_t exit_code) noexcept {
  post_quit_message_entry(exit_code);
}

std::int32_t destroy_window(void* window) noexcept {
  return destroy_window_entry(window);
}

void exit_process(std::uint32_t exit_code) noexcept {
  exit_process_entry(exit_code);
}

std::int32_t set_map_mode(void* device_context, std::int32_t mode) noexcept {
  return set_map_mode_entry(device_context, mode);
}

void* select_object(void* device_context, void* object) noexcept {
  return select_object_entry(device_context, object);
}

std::int32_t delete_object(void* object) noexcept {
  return delete_object_entry(object);
}

std::int32_t delete_device_context(void* device_context) noexcept {
  return delete_device_context_entry(device_context);
}

void* create_compatible_device_context() noexcept {
  void* const source = get_device_context(nullptr);
  void* const compatible = create_compatible_device_context_entry(source);
  if (compatible != nullptr) {
    set_stretch_blt_mode_entry(compatible, 3);
  }
  release_device_context(nullptr, source);
  return compatible;
}

std::uint32_t __stdcall initialize_bitmap_info(
    void* bitmap_info) noexcept {
  void* const device_context = get_device_context(nullptr);
  (void)get_device_caps(device_context, 0x0c);
  release_device_context(nullptr, device_context);

  auto* bytes = static_cast<std::uint8_t*>(bitmap_info);
  auto* words = static_cast<std::uint32_t*>(bitmap_info);
  words[4] = 0;
  words[5] = 0;
  words[6] = 0;
  words[7] = 0;
  words[8] = 0;
  words[9] = 0;
  bytes[0x28] = 0;
  bytes[0x2a] = 0;
  bytes[0x29] = 0;
  bytes[0x2b] = 0;
  words[0] = 0x28;
  words[1] = 1;
  words[2] = 1;
  bytes[0x0c] = 1;
  bytes[0x0d] = 0;
  bytes[0x0e] = 8;
  bytes[0x0f] = 0;
  return 1;
}

std::uint32_t __fastcall allocate_memory_holder(
    void* holder, void*, std::uintptr_t size, std::uint8_t flags) noexcept {
  trace_holder_address(holder);
  auto* fields = static_cast<std::uint8_t*>(holder);
  if (fields[0x10] != 0) return 0;
  std::memcpy(fields + 4, &size, sizeof(size));
  if ((flags & 7U) == 0U) return 0;

  const bool add_canary = trace_canary_enabled();
  void* const memory = global_alloc_entry(
      0U, size + (add_canary ? 0x10000U : 0U));
  std::memcpy(fields + 8, &memory, sizeof(memory));
  if (memory == nullptr) return 0;
  void* const locked = global_lock_entry(memory);
  std::memcpy(fields + 0x0c, &locked, sizeof(locked));
  fields[0x10] = 1;
  if (add_canary && locked != nullptr) {
    std::memset(static_cast<std::uint8_t*>(locked) + size, 0xA5, 0x10000U);
  }
  return 1;
}

void __fastcall release_memory_holder(void* holder) noexcept {
  auto* fields = static_cast<std::uint8_t*>(holder);
  trace_canary(holder);
  if (fields[0x10] == 1) {
    void* memory = nullptr;
    std::memcpy(&memory, fields + 8, sizeof(memory));
    (void)global_unlock_entry(memory);
    (void)global_free_entry(memory);
  } else if (fields[0x10] == 2) {
    empty_cdecl_invoke_slot_1();
  }
  fields[0x10] = 0;
}

std::uintptr_t __fastcall destroy_image_list_default_destroy_image_list(void* holder) noexcept {
  void* image_list = *static_cast<void**>(holder);
  if (image_list == nullptr) {
    return reinterpret_cast<std::uintptr_t>(holder);
  }
  return static_cast<std::uint32_t>(image_list_destroy_entry(image_list));
}

void __fastcall image_list_get_icon(
    void* holder, void*, std::int32_t index, std::uint32_t flags) noexcept {
  image_list_get_icon_entry(*static_cast<void**>(holder), index, flags);
}

void __fastcall delete_palette_object_default_delete_palette_slot_1(void* holder) noexcept {
  auto& object = *static_cast<void**>(holder);
  if (object != nullptr) {
    delete_object_entry(object);
    object = nullptr;
  }
}

void __fastcall image_list_draw(
    void* holder, void*, void* device_context, std::int32_t x,
    std::int32_t y) noexcept {
  auto* fields = static_cast<std::uint8_t*>(holder);
  void* image_list = *reinterpret_cast<void**>(fields);
  std::int32_t index = 0;
  std::memcpy(&index, fields + 4, sizeof(index));
  image_list_draw_entry(image_list, index, device_context, x, y, 0U);
}

namespace {

std::int32_t image_list_dimension(
    void* holder, bool height) noexcept {
  std::int32_t width = 0;
  std::int32_t image_height = 0;
  const std::int32_t success = image_list_get_icon_size_entry(
      *static_cast<void**>(holder), &width, &image_height);
  if (success == 0) return 0;
  return height ? image_height : width;
}

}  // namespace

std::int32_t __fastcall image_list_width(void* holder) noexcept {
  return image_list_dimension(holder, false);
}

std::int32_t __fastcall image_list_height(void* holder) noexcept {
  return image_list_dimension(holder, true);
}

void __fastcall image_list_size(
    void* holder, void*, std::int32_t* width,
    std::int32_t* height) noexcept {
  image_list_get_icon_size_entry(*static_cast<void**>(holder), width, height);
}

void* __fastcall image_list_icon(void* holder) noexcept {
  auto* fields = static_cast<std::uint8_t*>(holder);
  void* image_list = *reinterpret_cast<void**>(fields);
  std::int32_t index = 0;
  std::memcpy(&index, fields + 4, sizeof(index));
  return image_list_get_icon_entry(image_list, index, 0U);
}

void __fastcall delete_palette_object_default_delete_palette_slot_2(void* holder) noexcept {
  delete_palette_object_default_delete_palette_slot_1(holder);
}

std::int32_t __cdecl is_readable(
    const void* pointer, std::uintptr_t size) noexcept {
  return is_bad_read_ptr_entry(pointer, size) == 0 ? 1 : 0;
}

std::int32_t __cdecl is_writable(
    const void* pointer, std::uintptr_t size) noexcept {
  return is_bad_write_ptr_entry(pointer, size) == 0 ? 1 : 0;
}

std::int32_t __cdecl is_executable(const void* pointer) noexcept {
  return is_bad_code_ptr_entry(pointer) == 0 ? 1 : 0;
}

namespace {

void* cd_audio_device(void* holder) noexcept {
  void* device = nullptr;
  std::memcpy(&device, static_cast<std::uint8_t*>(holder) + 4,
              sizeof(device));
  return device;
}

}  // namespace

std::uint32_t __fastcall cd_audio_pause(void* holder) noexcept {
  return cd_audio_pause_entry(cd_audio_device(holder));
}

std::uint32_t __fastcall cd_audio_resume(void* holder) noexcept {
  return cd_audio_resume_entry(cd_audio_device(holder));
}

std::uint32_t __fastcall cd_audio_is_playing(void* holder) noexcept {
  return cd_audio_is_playing_entry(cd_audio_device(holder));
}

std::uint32_t __fastcall cd_audio_get_num_tracks(void* holder) noexcept {
  return cd_audio_get_num_tracks_entry(cd_audio_device(holder));
}

}  // namespace caocao::native
