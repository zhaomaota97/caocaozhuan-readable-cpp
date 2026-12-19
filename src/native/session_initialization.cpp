#include <caocao/native/session_initialization.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <caocao/native/game_record.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecordBase = 0x004a1b68U;
constexpr std::uintptr_t kActionRecordStride = 0x48U;

const void* __cdecl default_select_action_record(
    std::uint32_t index) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kActionRecordBase + static_cast<std::uintptr_t>(index) *
                             kActionRecordStride));
}

int __stdcall default_close_handle(void* handle) noexcept {
  return CloseHandle(static_cast<HANDLE>(handle));
}

constexpr SessionInitializationDependencies kDefaultDependencies = {
    &default_select_action_record,
    &default_close_handle,
};

SessionInitializationDependencies current_dependencies =
    kDefaultDependencies;

}  // namespace

SessionInitializationDependencies&
session_initialization_dependencies() noexcept {
  return current_dependencies;
}

void reset_session_initialization_dependencies() noexcept {
  current_dependencies = kDefaultDependencies;
}

std::int8_t __cdecl action_icon_code_406a75(
    std::uint32_t action_index) noexcept {
  if (action_index >= 0x200U) return static_cast<std::int8_t>(-1);

  const auto* const record = static_cast<const std::uint8_t*>(
      current_dependencies.select_action_record(action_index));
  const auto value = static_cast<std::uint32_t>(record_byte_2b(record));
  const auto remainder = value % 3U;
  std::int8_t result = static_cast<std::int8_t>(-1);
  switch (action_index) {
    case 0x00U: result = static_cast<std::int8_t>(remainder + 0x28U); break;
    case 0x01U: result = static_cast<std::int8_t>(remainder + 0x2bU); break;
    case 0x02U: result = static_cast<std::int8_t>(remainder + 0x2eU); break;
    case 0x03U:
      result = static_cast<std::int8_t>(0x39U + (remainder != 0U ? 0x14U : 0U));
      break;
    case 0x0fU: result = static_cast<std::int8_t>(remainder + 0x49U); break;
    case 0x10U: result = static_cast<std::int8_t>(remainder + 0x46U); break;
    case 0x11U: result = static_cast<std::int8_t>(remainder + 0x31U); break;
    case 0x13U: result = static_cast<std::int8_t>(remainder + 0x34U); break;
    case 0x20U:
      result = static_cast<std::int8_t>(0x4cU + (remainder != 0U ? 0xebU : 0U));
      break;
    case 0x21U:
      result = static_cast<std::int8_t>(0x3aU + (remainder != 0U ? 0x14U : 0U));
      break;
    case 0x22U: result = 0x3b; break;
    case 0x23U:
    case 0xaaU:
    case 0xabU:
    case 0xacU:
    case 0xadU: result = 0x38; break;
    case 0x48U: result = 0x4f; break;
    case 0x4cU: result = 0x3c; break;
    case 0x4dU: result = 0x3f; break;
    case 0x51U: result = 0x41; break;
    case 99U: result = 0x3c; break;
    case 100U: result = 0x3c; break;
    case 0x65U: result = 0x43; break;
    case 0x77U: result = 0x42; break;
    case 0x95U: result = 0x44; break;
    case 0xa2U:
    case 0xa9U: result = 0x52; break;
    case 0xa3U: result = 0x50; break;
    case 0xa4U: result = 0x51; break;
    case 0xa5U: result = 0x40; break;
    case 0xa6U:
    case 0xa7U:
    case 0xa8U: result = 0x3d; break;
    default: break;
  }
  return result;
}

std::uint32_t __fastcall destroy_action_record_4032d0(
    std::uint32_t* handle) noexcept {
  return release_owned_handle_418f49(handle);
}

std::uint32_t __fastcall release_owned_handle_418f49(
    std::uint32_t* handle) noexcept {
  return close_owned_handle_4192c5(handle);
}

std::uint32_t __fastcall close_owned_handle_4192c5(
    std::uint32_t* handle) noexcept {
  if (*handle == 0U) return 1U;
  const auto result = current_dependencies.close_handle(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(*handle)));
  if (result == 0) return 0U;
  *handle = 0U;
  return 1U;
}

}  // namespace caocao::native
