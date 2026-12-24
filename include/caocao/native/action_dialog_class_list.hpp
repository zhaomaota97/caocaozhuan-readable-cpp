#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogClassAssignLayoutEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint8_t count,
    const std::uint32_t* values) noexcept;
using ActionDialogClassWidthEntry = std::int32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t index) noexcept;
using ActionDialogClassFormatEntry = int(__cdecl*)(
    char* output, const char* format, const char* text) noexcept;
using ActionDialogClassSendEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ActionDialogClassCreateImageListEntry = void*(__stdcall*)(
    std::int32_t width, std::int32_t height, std::uint32_t flags,
    std::int32_t initial, std::int32_t grow) noexcept;
using ActionDialogClassBuildPathEntry = const char*(__cdecl*)(
    const char* file_name) noexcept;
using ActionDialogClassLoadLibraryEntry = void*(__stdcall*)(
    const char* file_name) noexcept;
using ActionDialogClassInitializeSurfaceEntry = void*(__fastcall*)(
    void* surface, void* unused_edx) noexcept;
using ActionDialogClassLoadBitmapEntry = bool(__cdecl*)(
    void* surface, void* module, std::uint32_t resource_id) noexcept;
using ActionDialogClassRefreshBitmapEntry = void*(__cdecl*)(void* surface) noexcept;
using ActionDialogClassAddImageEntry = std::int32_t(__stdcall*)(
    void* image_list, void* color_bitmap, void* mask_bitmap) noexcept;
using ActionDialogClassDestroySurfaceEntry = void(__fastcall*)(
    void* surface, void* unused_edx) noexcept;
using ActionDialogClassFreeLibraryEntry = std::int32_t(__stdcall*)(
    void* module) noexcept;
using ActionDialogClassErrorEntry = void(__cdecl*)(const char* text) noexcept;
using ActionDialogClassNotifyEntry = std::intptr_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using ActionDialogClassInsertEntry = bool(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t action,
    std::uintptr_t value) noexcept;
using ActionDialogClassRelayoutEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;

struct ActionDialogClassListDependencies {
  ActionDialogClassAssignLayoutEntry assign_layout;
  ActionDialogClassWidthEntry query_width;
  ActionDialogClassFormatEntry format_text;
  ActionDialogClassSendEntry send_message;
  ActionDialogClassCreateImageListEntry create_image_list;
  ActionDialogClassBuildPathEntry build_module_path;
  ActionDialogClassLoadLibraryEntry load_library;
  ActionDialogClassInitializeSurfaceEntry initialize_surface;
  ActionDialogClassLoadBitmapEntry load_bitmap;
  ActionDialogClassRefreshBitmapEntry refresh_bitmap;
  ActionDialogClassAddImageEntry add_image;
  ActionDialogClassDestroySurfaceEntry destroy_surface;
  ActionDialogClassFreeLibraryEntry free_library;
  ActionDialogClassDestroySurfaceEntry destroy_surface_holder;
  ActionDialogClassErrorEntry show_error;
  ActionDialogClassNotifyEntry notify_item;
  ActionDialogClassInsertEntry insert_item;
  ActionDialogClassRelayoutEntry relayout;
};

ActionDialogClassListDependencies& action_dialog_class_list_dependencies() noexcept;
void reset_action_dialog_class_list_dependencies() noexcept;

std::uint32_t action_dialog_class_image_list() noexcept;
std::uint32_t action_dialog_class_image_list_users() noexcept;
void set_action_dialog_class_image_list(
    std::uint32_t image_list, std::uint32_t users) noexcept;

// Replace the layout with fourteen class labels -1 through 12,
// publish each column, lazily create the shared 48x48 image list from
// MapAtr resources 100 through 127, install it, submit twenty-eight list rows,
// and reconcile the final column widths.
void __fastcall initialize_action_dialog_class_list(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
