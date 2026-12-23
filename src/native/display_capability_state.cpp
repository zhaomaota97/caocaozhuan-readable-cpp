#include <caocao/native/display_capability_state.hpp>

#include <caocao/native/display_format_state.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_runtime_helpers.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kCapabilities = 0x004BCBF8U;
constexpr std::uintptr_t kSelectedCandidate = 0x004BCBC0U;
constexpr std::uintptr_t kFormatResults = 0x004BCBD0U;
constexpr std::uintptr_t kInstalledCallbackResult = 0x004BCBC8U;
constexpr std::uintptr_t kFirstCallbackSlot = 0x004BCBF0U;
constexpr std::uintptr_t kClearStateDword1 = 0x004BCBECU;
constexpr std::uintptr_t kClearStateDword2 = 0x004BCBF4U;
constexpr std::uintptr_t kSecondarySupportState = 0x004BCB88U;
constexpr std::uint32_t kFirstCustomCallback = 0x00480580U;
constexpr std::uint32_t kFinalCallback = 0x00480593U;
constexpr std::uint32_t kFormatCount = 0x1AU;

std::uint32_t __cdecl default_load_u32(std::uintptr_t address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
  return value;
}

void __cdecl default_store_u32(
    std::uintptr_t address, std::uint32_t value) noexcept {
  std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
}

std::uint8_t __cdecl default_load_u8(std::uintptr_t address) noexcept {
  return *reinterpret_cast<const std::uint8_t*>(address);
}

void __cdecl default_store_u8(
    std::uintptr_t address, std::uint8_t value) noexcept {
  *reinterpret_cast<std::uint8_t*>(address) = value;
}

std::uint32_t __cdecl default_rebuild_surfaces() noexcept {
  return rebuild_renderer_surfaces();
}

void __cdecl default_initialize_format_state() noexcept {
  initialize_display_format_state();
}

std::uint32_t __cdecl default_query_secondary_support() noexcept {
  return all_bits();
}

std::uint32_t __cdecl default_query_tertiary_support() noexcept {
  default_store_u32(kSecondarySupportState, 0U);
  return 0U;
}

std::uint32_t __cdecl default_query_format(std::uint32_t) noexcept {
  return constant_invoke_slot_9();
}

std::uint32_t __cdecl default_select_default_format() noexcept {
  return current_drive_from_directory();
}

std::uint32_t __cdecl default_install_callback(
    std::uint32_t callback_address) noexcept {
  return exchange_global(callback_address);
}

std::uint32_t __cdecl default_finalize_callback(
    std::uint32_t callback_address) noexcept {
  (void)callback_address;
  return constant_block_slice_offset();
}

constexpr DisplayCapabilityStateDependencies kDefaultDependencies = {
    &default_rebuild_surfaces,
    &default_initialize_format_state,
    &default_query_secondary_support,
    &default_query_tertiary_support,
    &default_query_format,
    &default_select_default_format,
    &default_install_callback,
    &default_finalize_callback,
    &default_load_u32,
    &default_store_u32,
    &default_load_u8,
    &default_store_u8,
};

DisplayCapabilityStateDependencies dependencies = kDefaultDependencies;

}  // namespace

DisplayCapabilityStateDependencies&
display_capability_state_dependencies() noexcept {
  return dependencies;
}

void reset_display_capability_state_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

int __cdecl initialize_display_capabilities() noexcept {
  auto& hooks = dependencies;
  hooks.store_u32(kCapabilities, 6U);

  if (hooks.rebuild_surfaces() == 0U) {
    hooks.initialize_format_state();
    hooks.store_u32(
        kCapabilities, hooks.load_u32(kCapabilities) | 0x00000800U);
  }

  if (hooks.query_secondary_support() != 0U) {
    hooks.store_u32(
        kCapabilities, hooks.load_u32(kCapabilities) | 0x00000400U);
  }

  if (hooks.rebuild_surfaces() == 0U) {
    hooks.store_u32(
        kCapabilities, hooks.load_u32(kCapabilities) | 0x00000200U);
  }

  if (hooks.query_tertiary_support() != 0U) {
    hooks.store_u32(
        kCapabilities, hooks.load_u32(kCapabilities) | 0x00001000U);
  }

  hooks.store_u32(
      kCapabilities, hooks.load_u32(kCapabilities) | 0x00000010U);
  hooks.store_u32(kSelectedCandidate, 0U);

  for (std::uint32_t index = 1U; index <= kFormatCount; ++index) {
    const auto result = hooks.query_format(index);
    if (hooks.load_u32(kSelectedCandidate) == 0U && result == 0U) {
      hooks.store_u32(kSelectedCandidate, index);
    }
    hooks.store_u8(
        kFormatResults + index, static_cast<std::uint8_t>(result));
  }

  const auto source = hooks.select_default_format();
  hooks.store_u8(
      kFormatResults,
      hooks.load_u8(kFormatResults + static_cast<std::uint32_t>(source)));
  hooks.store_u32(kFirstCallbackSlot, 0U);
  hooks.store_u32(
      kInstalledCallbackResult,
      hooks.install_callback(kFirstCustomCallback));
  hooks.store_u32(kClearStateDword1, 0U);
  hooks.store_u32(kClearStateDword2, 0U);

  if (hooks.finalize_callback(kFinalCallback) != 0U) {
    hooks.store_u32(
        kCapabilities, hooks.load_u32(kCapabilities) | 0x00002000U);
  }

  return (hooks.load_u32(kCapabilities) & 0x00000E00U) == 0x00000E00U
             ? 1
             : 0;
}

}  // namespace caocao::native
