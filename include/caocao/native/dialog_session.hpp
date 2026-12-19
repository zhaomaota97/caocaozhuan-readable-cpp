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

DialogSessionDependencies& dialog_session_dependencies() noexcept;
void reset_dialog_session_dependencies() noexcept;

void* __cdecl run_game_session_dialog_45e6b3(
    void* units, std::uint32_t active_count, std::int32_t limit) noexcept;

}  // namespace caocao::native
