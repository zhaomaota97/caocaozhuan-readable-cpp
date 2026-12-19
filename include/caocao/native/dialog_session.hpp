#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

using DialogSessionExchangeEntry = std::uint32_t (__cdecl*)(
    std::uint32_t value) noexcept;
using DialogSessionAllocateEntry = std::uint32_t (__cdecl*)(
    std::uint32_t size) noexcept;
using DialogSessionConstructEntry = void* (__fastcall*)(void* object) noexcept;
using DialogSessionInitializeEntry = void (__fastcall*)(
    void* object, void*, void* units, std::uint32_t active_count,
    std::int32_t limit) noexcept;
using DialogSessionDestroyEntry = void* (__fastcall*)(
    void* object, void*, std::uint32_t flags) noexcept;
using DialogSessionIndexedByteEntry = std::uint8_t (__fastcall*)(
    const void* object, void*, std::uint32_t index) noexcept;
using DialogSessionIndexedValueEntry = std::uint32_t (__fastcall*)(
    const void* object, void*, std::uint32_t index) noexcept;
using DialogSessionMessageEntry = int (__stdcall*)(
    void* parent, const char* text, const char* caption,
    std::uint32_t type) noexcept;

struct DialogSessionDependencies {
  DialogSessionExchangeEntry exchange_global;
  DialogSessionAllocateEntry allocate;
  DialogSessionConstructEntry construct;
  DialogSessionInitializeEntry initialize;
  DialogSessionIndexedByteEntry read_indexed_byte;
  DialogSessionIndexedValueEntry resolve_indexed_value;
  DialogSessionDestroyEntry destroy;
  DialogSessionMessageEntry message_box;
  void** object_slot;
  std::uint32_t* values;
  std::uint32_t* secondary_state;
};

using DialogSessionObjectInitEntry = void* (__fastcall*)(void* object) noexcept;
using DialogSessionRenderInitEntry = void* (__fastcall*)(
    void* block, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t count) noexcept;
using DialogSessionHolderAllocateEntry = std::uint32_t (__fastcall*)(
    void* holder, void*, std::uint32_t size, std::uint8_t flags) noexcept;
using DialogSessionAllocationErrorEntry = void (__cdecl*)(
    const char* message) noexcept;
using DialogSessionHolderReleaseEntry = void (__fastcall*)(void* holder) noexcept;
using DialogSessionClearImagesEntry = void (__fastcall*)(void* object) noexcept;
using DialogSessionFreeBlockEntry = void (__cdecl*)(std::uint32_t block) noexcept;

struct DialogSessionConstructorDependencies {
  DialogSessionObjectInitEntry initialize_object;
  DialogSessionRenderInitEntry initialize_render_block;
  DialogSessionHolderAllocateEntry allocate_holder;
  DialogSessionAllocationErrorEntry report_allocation_error;
};

struct DialogSessionClearDependencies {
  DialogSessionHolderReleaseEntry release_holder;
};

struct DialogSessionDestroyDependencies {
  DialogSessionClearImagesEntry clear_images;
  DialogSessionFreeBlockEntry free_block;
};

DialogSessionDependencies& dialog_session_dependencies() noexcept;
void reset_dialog_session_dependencies() noexcept;
DialogSessionConstructorDependencies&
dialog_session_constructor_dependencies() noexcept;
void reset_dialog_session_constructor_dependencies() noexcept;
DialogSessionClearDependencies& dialog_session_clear_dependencies() noexcept;
void reset_dialog_session_clear_dependencies() noexcept;
DialogSessionDestroyDependencies& dialog_session_destroy_dependencies() noexcept;
void reset_dialog_session_destroy_dependencies() noexcept;

void* __fastcall initialize_render_block_4613f3(
    void* block, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third,
    std::uint32_t count) noexcept;

void* __fastcall construct_game_session_45be6d(void* object) noexcept;
void __fastcall clear_command_images_45c01b(void* object) noexcept;
void* __fastcall destroy_game_session_45f680(
    void* object, void*, std::uint32_t flags) noexcept;

void* __cdecl run_game_session_dialog_45e6b3(
    void* units, std::uint32_t active_count, std::int32_t limit) noexcept;

}  // namespace caocao::native
