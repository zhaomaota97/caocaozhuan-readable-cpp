#pragma once

#include <cstdint>

namespace caocao::native {

using SessionActionRecordSelectEntry = const void* (__cdecl*)(
    std::uint32_t index) noexcept;
using SessionCloseHandleEntry = int (__stdcall*)(void* handle) noexcept;
using SessionColorSubtractEntry = std::uint8_t (__cdecl*)(
    std::uint32_t value, std::uint32_t amount) noexcept;
using SessionResourceResetEntry = void* (__fastcall*)(void* resource) noexcept;
using SessionResourceOpenEntry = bool (__fastcall*)(
    void* resource, void*, const char* path) noexcept;
using SessionResourceDecodeEntry = std::uint32_t (__fastcall*)(
    void* resource, void*, std::int32_t index, void* output) noexcept;
using SessionContainerEntry = std::uint32_t (__fastcall*)(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using SessionCopyEntry = void (__cdecl*)(
    const void* source, void* destination, std::uint32_t size) noexcept;
using SessionNoArgEntry = void (__cdecl*)() noexcept;
using SessionCloseResourceEntry = std::uint32_t (__fastcall*)(
    std::uint32_t* resource) noexcept;
using SessionClearListEntry = void (__fastcall*)(void* object) noexcept;
using SessionOrderEntry = void (__fastcall*)(
    void* object, void*, std::uint32_t mode) noexcept;
using SessionUnitWordEntry = std::uint16_t (__fastcall*)(
    const void* unit, void*) noexcept;
using SessionUnitIconEntry = std::uint8_t (__fastcall*)(
    const void* unit, void*) noexcept;
using SessionFillImageEntry = void (__cdecl*)(
    std::uint8_t* pixels, int width, int height,
    std::uint8_t shade) noexcept;

struct SessionInitializationDependencies {
  SessionActionRecordSelectEntry select_action_record;
  SessionCloseHandleEntry close_handle;
  const std::uint8_t* color_palette;
  const std::uint8_t* color_mapping;
  SessionColorSubtractEntry subtract_color;
};

struct SessionImageInitializationDependencies {
  SessionResourceResetEntry reset_resource;
  SessionResourceOpenEntry open_resource;
  SessionResourceDecodeEntry decode_resource;
  SessionContainerEntry container;
  SessionCopyEntry copy_bytes;
  SessionNoArgEntry pump_messages;
  SessionCloseResourceEntry close_resource;
  SessionClearListEntry clear_list;
  SessionOrderEntry order_units;
  SessionClearListEntry refresh_order;
  SessionUnitWordEntry unit_word;
  SessionUnitIconEntry unit_icon;
  SessionFillImageEntry fill_image;
  const char* movement_resource;
  void* resource_container;
  std::uint32_t* unit_words;
  std::uint32_t* build_order_mode;
  std::uint32_t* active_order_mode;
};

SessionInitializationDependencies&
session_initialization_dependencies() noexcept;
void reset_session_initialization_dependencies() noexcept;
SessionImageInitializationDependencies&
session_image_initialization_dependencies() noexcept;
void reset_session_image_initialization_dependencies() noexcept;

std::int8_t __cdecl action_icon_code_406a75(
    std::uint32_t action_index) noexcept;
std::uint8_t __fastcall unit_action_icon_406947(
    const void* unit, void*) noexcept;
std::uint8_t __fastcall record_action_icon_43fc48(
    const std::uint32_t* record, void*, std::uint32_t ignored) noexcept;
void __cdecl tint_session_image_430480(
    std::uint8_t* pixels, int width, int height,
    std::uint8_t shade) noexcept;
void __fastcall initialize_session_images_45c119(
    void* object, void*, const void* const* units,
    std::uint32_t drawable_count, std::int32_t unit_limit) noexcept;
std::uint32_t __fastcall destroy_action_record_4032d0(
    std::uint32_t* handle) noexcept;
std::uint32_t __fastcall release_owned_handle_418f49(
    std::uint32_t* handle) noexcept;
std::uint32_t __fastcall close_owned_handle_4192c5(
    std::uint32_t* handle) noexcept;

}  // namespace caocao::native
