#pragma once

#include <cstdint>

namespace caocao::native {

struct StatusListRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

using StatusListAssignLayoutEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint8_t count,
    const std::uint32_t* values) noexcept;
using StatusListClientRectEntry = std::int32_t(__stdcall*)(
    void* window, StatusListRectangle* rectangle) noexcept;
using StatusListSendMessageEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using StatusListFormatResourceNameEntry = void(__cdecl*)(
    char* output, std::uint32_t row, std::int32_t kind) noexcept;
using StatusListOpenFileEntry = std::uint32_t(__fastcall*)(
    void* file, void* unused_edx, const char* path,
    std::uint16_t mode) noexcept;
using StatusListReadFileEntry = std::uint32_t(__fastcall*)(
    void* file, void* unused_edx, void* output,
    std::uint32_t byte_count) noexcept;
using StatusListCloseFileEntry = std::uint32_t(__fastcall*)(
    void* file, void* unused_edx) noexcept;
using StatusListLoadRecordEntry = void(__cdecl*)(
    void* output, std::uint32_t record_index) noexcept;
using StatusListFormatEntry = int(__cdecl*)(
    char* output, const char* format, ...) noexcept;
using StatusListInitializeImageListEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using StatusListNotifyEntry = std::intptr_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using StatusListInsertEntry = bool(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t item,
    std::uintptr_t value) noexcept;
using StatusListCleanupEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;

struct StatusListInitializationDependencies {
  StatusListAssignLayoutEntry assign_layout;
  StatusListClientRectEntry get_client_rect;
  StatusListSendMessageEntry send_message;
  StatusListFormatResourceNameEntry format_resource_name;
  StatusListOpenFileEntry open_file;
  StatusListReadFileEntry read_file;
  StatusListCloseFileEntry close_file;
  StatusListLoadRecordEntry load_record;
  StatusListFormatEntry format;
  StatusListInitializeImageListEntry initialize_image_list;
  StatusListNotifyEntry notify_list_updated;
  StatusListInsertEntry insert_item;
  StatusListCleanupEntry close_scratch_file;
};

StatusListInitializationDependencies&
status_list_initialization_dependencies() noexcept;
void reset_status_list_initialization_dependencies() noexcept;

// Native function 0x0041A518. Replace the three-entry column layout, measure
// the fixed No.99 and Lv.99 columns, initialize ten save-slot rows from
// SV00D.E5S plus each row's E5S counterpart, publish all ten rows, install the
// image list, and submit one value-zero message result per row.
void __fastcall initialize_status_list(void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
