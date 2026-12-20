#pragma once

#include <cstdint>

namespace caocao::native {

using SetDibColorTableEntry = std::uint32_t(__stdcall*)(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* colors);
using CreateDibSectionEntry = void*(__stdcall*)(
    void* device_context, const void* bitmap_info, std::uint32_t usage,
    void** bits, void* section, std::uint32_t offset);
using GetObjectEntry = std::int32_t(__stdcall*)(
    void* object, std::int32_t size, void* output);
using BitBltEntry = std::int32_t(__stdcall*)(
    void* destination, std::int32_t destination_x, std::int32_t destination_y,
    std::int32_t width, std::int32_t height, void* source,
    std::int32_t source_x, std::int32_t source_y, std::uint32_t operation);
using GetPaletteEntriesEntry = std::uint32_t(__stdcall*)(
    void* palette, std::uint32_t first, std::uint32_t count, void* entries);
using GetDeviceContextEntry = void*(__stdcall*)(void* window);
using ReleaseDeviceContextEntry = std::int32_t(__stdcall*)(
    void* window, void* device_context);
using SelectPaletteEntry = void*(__stdcall*)(
    void* device_context, void* palette, std::int32_t background);
using RealizePaletteEntry = std::uint32_t(__stdcall*)(void* device_context);
using AnimatePaletteEntry = std::uint32_t(__stdcall*)(
    void* palette, std::uint32_t first, std::uint32_t count, void* entries);
using CreatePaletteEntry = void*(__stdcall*)(const void* palette);
using GetSystemPaletteEntriesEntry = std::uint32_t(__stdcall*)(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* entries);
using GetDeviceCapsEntry = std::int32_t(__stdcall*)(
    void* device_context, std::int32_t index);
using InvalidateRectEntry = std::int32_t(__stdcall*)(
    void* window, const void* rectangle, std::int32_t erase);
using UpdateWindowEntry = std::int32_t(__stdcall*)(void* window);
using ShowWindowEntry = std::int32_t(__stdcall*)(void* window,
                                                 std::int32_t command);
using BeginPaintEntry = void*(__stdcall*)(void* window, void* paint);
using EndPaintEntry = std::int32_t(__stdcall*)(void* window,
                                               const void* paint);
using DefWindowProcEntry = std::uintptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam);
using LoadCursorEntry = void*(__stdcall*)(void* instance,
                                          const void* cursor_name);
using LoadIconEntry = void*(__stdcall*)(void* instance,
                                        const void* icon_name);
using RegisterClassEntry = std::uint32_t(__stdcall*)(
    const void* window_class);
using PostQuitMessageEntry = void(__stdcall*)(std::int32_t exit_code);
using DestroyWindowEntry = std::int32_t(__stdcall*)(void* window);
using ExitProcessEntry = void(__stdcall*)(std::uint32_t exit_code);
using ImageListDestroyEntry = std::int32_t(__stdcall*)(void* image_list);
using ImageListGetIconEntry = void*(__stdcall*)(
    void* image_list, std::int32_t index, std::uint32_t flags);
using ImageListDrawEntry = std::int32_t(__stdcall*)(
    void* image_list, std::int32_t index, void* device_context,
    std::int32_t x, std::int32_t y, std::uint32_t flags);
using ImageListGetIconSizeEntry = std::int32_t(__stdcall*)(
    void* image_list, std::int32_t* width, std::int32_t* height);
using DeleteObjectEntry = std::int32_t(__stdcall*)(void* object);
using SetMapModeEntry = std::int32_t(__stdcall*)(void* device_context,
                                                 std::int32_t mode);
using SelectObjectEntry = void*(__stdcall*)(void* device_context,
                                            void* object);
using DeleteDeviceContextEntry = std::int32_t(__stdcall*)(void* device_context);
using CreateCompatibleDeviceContextEntry = void*(__stdcall*)(
    void* device_context);
using SetStretchBltModeEntry = std::int32_t(__stdcall*)(
    void* device_context, std::int32_t mode);
using GlobalAllocEntry = void*(__stdcall*)(
    std::uint32_t flags, std::uintptr_t size);
using GlobalLockEntry = void*(__stdcall*)(void* memory);
using GlobalUnlockEntry = std::int32_t(__stdcall*)(void* memory);
using GlobalFreeEntry = void*(__stdcall*)(void* memory);
using PointerCheckEntry = std::int32_t(__stdcall*)(
    const void* pointer, std::uintptr_t size);
using CodePointerCheckEntry = std::int32_t(__stdcall*)(const void* pointer);
using CDAudioEntry = std::uint32_t(__cdecl*)(void* device);
using CreateFontEntry = void*(__stdcall*)(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name);
using CreateDibBitmapEntry = void*(__stdcall*)(
    void* device_context, const void* bitmap_info_header,
    std::uint32_t init, const void* bits, const void* bitmap_info,
    std::uint32_t usage);
using GetTextMetricsEntry = std::int32_t(__stdcall*)(
    void* device_context, void* metrics);
using GetVersionExEntry = std::int32_t(__stdcall*)(void* version_info);

void set_set_dib_color_table_entry(SetDibColorTableEntry entry) noexcept;
SetDibColorTableEntry get_set_dib_color_table_entry() noexcept;
void set_create_dib_section_entry(CreateDibSectionEntry entry) noexcept;
CreateDibSectionEntry get_create_dib_section_entry() noexcept;
void set_get_object_entry(GetObjectEntry entry) noexcept;
GetObjectEntry get_get_object_entry() noexcept;
void set_bitblt_entry(BitBltEntry entry) noexcept;
BitBltEntry get_bitblt_entry() noexcept;
void set_get_palette_entries_entry(GetPaletteEntriesEntry entry) noexcept;
GetPaletteEntriesEntry get_get_palette_entries_entry() noexcept;
void set_get_device_context_entry(GetDeviceContextEntry entry) noexcept;
GetDeviceContextEntry get_get_device_context_entry() noexcept;
void set_release_device_context_entry(ReleaseDeviceContextEntry entry) noexcept;
ReleaseDeviceContextEntry get_release_device_context_entry() noexcept;
void set_select_palette_entry(SelectPaletteEntry entry) noexcept;
SelectPaletteEntry get_select_palette_entry() noexcept;
void set_realize_palette_entry(RealizePaletteEntry entry) noexcept;
RealizePaletteEntry get_realize_palette_entry() noexcept;
void set_animate_palette_entry(AnimatePaletteEntry entry) noexcept;
AnimatePaletteEntry get_animate_palette_entry() noexcept;
void set_create_palette_entry(CreatePaletteEntry entry) noexcept;
CreatePaletteEntry get_create_palette_entry() noexcept;
void set_get_system_palette_entries_entry(
    GetSystemPaletteEntriesEntry entry) noexcept;
GetSystemPaletteEntriesEntry get_get_system_palette_entries_entry() noexcept;
void set_get_device_caps_entry(GetDeviceCapsEntry entry) noexcept;
GetDeviceCapsEntry get_get_device_caps_entry() noexcept;
void set_invalidate_rect_entry(InvalidateRectEntry entry) noexcept;
InvalidateRectEntry get_invalidate_rect_entry() noexcept;
void set_update_window_entry(UpdateWindowEntry entry) noexcept;
UpdateWindowEntry get_update_window_entry() noexcept;
void set_show_window_entry(ShowWindowEntry entry) noexcept;
ShowWindowEntry get_show_window_entry() noexcept;
void set_begin_paint_entry(BeginPaintEntry entry) noexcept;
BeginPaintEntry get_begin_paint_entry() noexcept;
void set_end_paint_entry(EndPaintEntry entry) noexcept;
EndPaintEntry get_end_paint_entry() noexcept;
void set_def_window_proc_entry(DefWindowProcEntry entry) noexcept;
DefWindowProcEntry get_def_window_proc_entry() noexcept;
void set_load_cursor_entry(LoadCursorEntry entry) noexcept;
LoadCursorEntry get_load_cursor_entry() noexcept;
void set_load_icon_entry(LoadIconEntry entry) noexcept;
LoadIconEntry get_load_icon_entry() noexcept;
void set_register_class_entry(RegisterClassEntry entry) noexcept;
RegisterClassEntry get_register_class_entry() noexcept;
void set_post_quit_message_entry(PostQuitMessageEntry entry) noexcept;
PostQuitMessageEntry get_post_quit_message_entry() noexcept;
void set_destroy_window_entry(DestroyWindowEntry entry) noexcept;
DestroyWindowEntry get_destroy_window_entry() noexcept;
void set_exit_process_entry(ExitProcessEntry entry) noexcept;
ExitProcessEntry get_exit_process_entry() noexcept;
void set_image_list_destroy_entry(ImageListDestroyEntry entry) noexcept;
ImageListDestroyEntry get_image_list_destroy_entry() noexcept;
void set_image_list_get_icon_entry(ImageListGetIconEntry entry) noexcept;
ImageListGetIconEntry get_image_list_get_icon_entry() noexcept;
void set_image_list_draw_entry(ImageListDrawEntry entry) noexcept;
ImageListDrawEntry get_image_list_draw_entry() noexcept;
void set_image_list_get_icon_size_entry(ImageListGetIconSizeEntry entry) noexcept;
ImageListGetIconSizeEntry get_image_list_get_icon_size_entry() noexcept;
void set_delete_object_entry(DeleteObjectEntry entry) noexcept;
DeleteObjectEntry get_delete_object_entry() noexcept;
void set_set_map_mode_entry(SetMapModeEntry entry) noexcept;
SetMapModeEntry get_set_map_mode_entry() noexcept;
void set_select_object_entry(SelectObjectEntry entry) noexcept;
SelectObjectEntry get_select_object_entry() noexcept;
void set_delete_device_context_entry(DeleteDeviceContextEntry entry) noexcept;
DeleteDeviceContextEntry get_delete_device_context_entry() noexcept;
void set_create_compatible_device_context_entry(
    CreateCompatibleDeviceContextEntry entry) noexcept;
CreateCompatibleDeviceContextEntry
get_create_compatible_device_context_entry() noexcept;
void set_set_stretch_blt_mode_entry(SetStretchBltModeEntry entry) noexcept;
SetStretchBltModeEntry get_set_stretch_blt_mode_entry() noexcept;
void set_global_alloc_entry(GlobalAllocEntry entry) noexcept;
GlobalAllocEntry get_global_alloc_entry() noexcept;
void set_global_lock_entry(GlobalLockEntry entry) noexcept;
GlobalLockEntry get_global_lock_entry() noexcept;
void set_global_unlock_entry(GlobalUnlockEntry entry) noexcept;
GlobalUnlockEntry get_global_unlock_entry() noexcept;
void set_global_free_entry(GlobalFreeEntry entry) noexcept;
GlobalFreeEntry get_global_free_entry() noexcept;
void set_is_bad_read_ptr_entry(PointerCheckEntry entry) noexcept;
PointerCheckEntry get_is_bad_read_ptr_entry() noexcept;
void set_is_bad_write_ptr_entry(PointerCheckEntry entry) noexcept;
PointerCheckEntry get_is_bad_write_ptr_entry() noexcept;
void set_is_bad_code_ptr_entry(CodePointerCheckEntry entry) noexcept;
CodePointerCheckEntry get_is_bad_code_ptr_entry() noexcept;
void set_cd_audio_pause_entry(CDAudioEntry entry) noexcept;
CDAudioEntry get_cd_audio_pause_entry() noexcept;
void set_cd_audio_resume_entry(CDAudioEntry entry) noexcept;
CDAudioEntry get_cd_audio_resume_entry() noexcept;
void set_cd_audio_is_playing_entry(CDAudioEntry entry) noexcept;
CDAudioEntry get_cd_audio_is_playing_entry() noexcept;
void set_cd_audio_get_num_tracks_entry(CDAudioEntry entry) noexcept;
CDAudioEntry get_cd_audio_get_num_tracks_entry() noexcept;
void set_create_font_entry(CreateFontEntry entry) noexcept;
CreateFontEntry get_create_font_entry() noexcept;
void set_create_dib_bitmap_entry(CreateDibBitmapEntry entry) noexcept;
CreateDibBitmapEntry get_create_dib_bitmap_entry() noexcept;
void set_get_text_metrics_entry(GetTextMetricsEntry entry) noexcept;
GetTextMetricsEntry get_get_text_metrics_entry() noexcept;
void set_get_version_ex_entry(GetVersionExEntry entry) noexcept;
GetVersionExEntry get_get_version_ex_entry() noexcept;

std::uint32_t __stdcall set_dib_color_table_47f402(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* colors) noexcept;
void* __stdcall create_dib_section_47f3cc(
    void* device_context, const void* bitmap_info, void** bits) noexcept;
void* __stdcall get_object_bits_47f3e6(
    void* object, void* bitmap_output) noexcept;
std::int32_t __stdcall bitblt_copy_47f41b(
    void* destination, std::int32_t destination_x, std::int32_t destination_y,
    std::int32_t width, std::int32_t height, void* source,
    std::int32_t source_x, std::int32_t source_y) noexcept;
std::uint32_t get_palette_entries(
    void* palette, std::uint32_t first, std::uint32_t count,
    void* entries) noexcept;
void* get_device_context(void* window) noexcept;
std::int32_t release_device_context(void* window,
                                    void* device_context) noexcept;
void* select_palette(void* device_context, void* palette,
                     std::int32_t background) noexcept;
std::uint32_t realize_palette(void* device_context) noexcept;
std::uint32_t animate_palette(void* palette, std::uint32_t first,
                              std::uint32_t count, void* entries) noexcept;
void* create_palette(const void* palette) noexcept;
std::uint32_t get_system_palette_entries(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* entries) noexcept;
std::int32_t get_device_caps(void* device_context,
                             std::int32_t index) noexcept;
std::int32_t invalidate_rect(void* window, const void* rectangle,
                             std::int32_t erase) noexcept;
std::int32_t update_window(void* window) noexcept;
std::int32_t show_window(void* window, std::int32_t command) noexcept;
void* begin_paint(void* window, void* paint) noexcept;
std::int32_t end_paint(void* window, const void* paint) noexcept;
std::uintptr_t def_window_proc(void* window, std::uint32_t message,
                               std::uintptr_t wparam,
                               std::intptr_t lparam) noexcept;
void* __stdcall load_cursor(void* instance, const void* cursor_name) noexcept;
void* __stdcall load_icon(void* instance, const void* icon_name) noexcept;
std::uint32_t __stdcall register_class(const void* window_class) noexcept;
void post_quit_message(std::int32_t exit_code) noexcept;
std::int32_t destroy_window(void* window) noexcept;
void exit_process(std::uint32_t exit_code) noexcept;
std::int32_t set_map_mode(void* device_context, std::int32_t mode) noexcept;
void* select_object(void* device_context, void* object) noexcept;
std::int32_t delete_object(void* object) noexcept;
std::int32_t delete_device_context(void* device_context) noexcept;
void* create_compatible_device_context_47f33e() noexcept;
std::uint32_t __stdcall initialize_bitmap_info_47f36e(
    void* bitmap_info) noexcept;
std::uint32_t __fastcall allocate_memory_holder_47f975(
    void* holder, void* unused_edx, std::uintptr_t size,
    std::uint8_t flags) noexcept;
void __fastcall release_memory_holder_47f9b6(void* holder) noexcept;
std::uintptr_t __fastcall destroy_image_list_40b17f(void* holder) noexcept;
// The native routines are thiscall members. A free-function __fastcall
// preserves ECX as the object pointer; EDX has no native meaning and is
// deliberately accepted as an unused parameter for ABI fidelity.
void __fastcall image_list_get_icon_40b38b(
    void* holder, void* unused_edx, std::int32_t index,
    std::uint32_t flags) noexcept;
void __fastcall delete_palette_object_40b518(void* holder) noexcept;
void __fastcall image_list_draw_40b75f(
    void* holder, void* unused_edx, void* device_context,
    std::int32_t x, std::int32_t y) noexcept;
std::int32_t __fastcall image_list_width_40b78d(void* holder) noexcept;
std::int32_t __fastcall image_list_height_40b7bc(void* holder) noexcept;
void __fastcall image_list_size_40b7eb(
    void* holder, void* unused_edx, std::int32_t* width,
    std::int32_t* height) noexcept;
void* __fastcall image_list_icon_40b80c(void* holder) noexcept;
void __fastcall delete_palette_object_40b8e0(void* holder) noexcept;
std::int32_t __cdecl is_readable_483e20(
    const void* pointer, std::uintptr_t size) noexcept;
std::int32_t __cdecl is_writable_483e40(
    const void* pointer, std::uintptr_t size) noexcept;
std::int32_t __cdecl is_executable_483e60(const void* pointer) noexcept;
std::uint32_t __fastcall cd_audio_pause_4744fb(void* holder) noexcept;
std::uint32_t __fastcall cd_audio_resume_474516(void* holder) noexcept;
std::uint32_t __fastcall cd_audio_is_playing_474531(void* holder) noexcept;
std::uint32_t __fastcall cd_audio_get_num_tracks_474596(void* holder) noexcept;

}  // namespace caocao::native
