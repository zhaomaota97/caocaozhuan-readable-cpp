#pragma once

#include <cstdint>

namespace caocao::native {

using SessionActionRecordSelectEntry = const void* (__cdecl*)(
    std::uint32_t index) noexcept;
using SessionCloseHandleEntry = int (__stdcall*)(void* handle) noexcept;

struct SessionInitializationDependencies {
  SessionActionRecordSelectEntry select_action_record;
  SessionCloseHandleEntry close_handle;
};

SessionInitializationDependencies&
session_initialization_dependencies() noexcept;
void reset_session_initialization_dependencies() noexcept;

std::int8_t __cdecl action_icon_code_406a75(
    std::uint32_t action_index) noexcept;
std::uint32_t __fastcall destroy_action_record_4032d0(
    std::uint32_t* handle) noexcept;
std::uint32_t __fastcall release_owned_handle_418f49(
    std::uint32_t* handle) noexcept;
std::uint32_t __fastcall close_owned_handle_4192c5(
    std::uint32_t* handle) noexcept;

}  // namespace caocao::native
