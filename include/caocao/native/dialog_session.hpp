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
using DialogSessionByteComparatorEntry = int (__cdecl*)(
    std::uint32_t left, std::uint32_t right,
    std::uint32_t context) noexcept;
using DialogSessionSortEntry = void (__cdecl*)(
    void* bytes, std::uint32_t count,
    DialogSessionByteComparatorEntry compare, std::uint32_t direction,
    std::uint32_t context) noexcept;
using DialogSessionActionStatEntry = std::uint32_t (__fastcall*)(
    const void* record, void*) noexcept;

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

struct DialogSessionOrderDependencies {
  DialogSessionSortEntry sort_bytes;
  DialogSessionActionStatEntry action_stat_mode3;
  DialogSessionActionStatEntry action_stat_mode4;
  DialogSessionActionStatEntry action_stat_mode5;
};

struct DialogSessionOrderState {
  std::uint32_t active_mode = 1;
  std::uint32_t applied_mode = 2;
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
DialogSessionOrderDependencies& dialog_session_order_dependencies() noexcept;
void reset_dialog_session_order_dependencies() noexcept;
DialogSessionOrderState& dialog_session_order_state() noexcept;
void reset_dialog_session_order_state() noexcept;

void* __fastcall initialize_render_block_4613f3(
    void* block, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third,
    std::uint32_t count) noexcept;

void* __fastcall construct_game_session_45be6d(void* object) noexcept;
void __fastcall clear_command_images_45c01b(void* object) noexcept;
void* __fastcall destroy_game_session_45f680(
    void* object, void*, std::uint32_t flags) noexcept;
void __cdecl sort_session_bytes_45bdc3(
    void* bytes, std::uint32_t count,
    DialogSessionByteComparatorEntry compare, std::uint32_t direction,
    std::uint32_t context) noexcept;
std::uint32_t __fastcall action_rank_407872(
    const void* record, void*) noexcept;
int __cdecl compare_session_mode0_45dcee(
    std::uint32_t left, std::uint32_t right,
    std::uint32_t context) noexcept;
int __cdecl compare_session_mode1_45dd32(
    std::uint32_t left, std::uint32_t right,
    std::uint32_t context) noexcept;
int __cdecl compare_session_mode2_45dd81(
    std::uint32_t left, std::uint32_t right,
    std::uint32_t context) noexcept;
int __cdecl compare_session_mode3_45ddd0(
    std::uint32_t left, std::uint32_t right,
    std::uint32_t context) noexcept;
int __cdecl compare_session_mode4_45de14(
    std::uint32_t left, std::uint32_t right,
    std::uint32_t context) noexcept;
int __cdecl compare_session_mode5_45de58(
    std::uint32_t left, std::uint32_t right,
    std::uint32_t context) noexcept;
void __fastcall order_session_45de9c(
    void* object, void*, std::uint32_t mode) noexcept;
void __fastcall refresh_session_order_45f7d0(void* object) noexcept;

void* __cdecl run_game_session_dialog_45e6b3(
    void* units, std::uint32_t active_count, std::int32_t limit) noexcept;

}  // namespace caocao::native
