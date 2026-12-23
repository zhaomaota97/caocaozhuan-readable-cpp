#pragma once

#include <cstdint>

namespace caocao::native {

using DisplayCapabilityQueryEntry = std::uint32_t(__cdecl*)() noexcept;
using DisplayCapabilityInitializeEntry = void(__cdecl*)() noexcept;
using DisplayCapabilityFormatEntry = std::uint32_t(__cdecl*)(
    std::uint32_t format) noexcept;
using DisplayCapabilitySelectionEntry = std::uint32_t(__cdecl*)() noexcept;
using DisplayCapabilityCallbackEntry = std::uint32_t(__cdecl*)(
    std::uint32_t callback_address) noexcept;
using DisplayCapabilityLoadU32Entry = std::uint32_t(__cdecl*)(
    std::uintptr_t address) noexcept;
using DisplayCapabilityStoreU32Entry = void(__cdecl*)(
    std::uintptr_t address, std::uint32_t value) noexcept;
using DisplayCapabilityLoadU8Entry = std::uint8_t(__cdecl*)(
    std::uintptr_t address) noexcept;
using DisplayCapabilityStoreU8Entry = void(__cdecl*)(
    std::uintptr_t address, std::uint8_t value) noexcept;

struct DisplayCapabilityStateDependencies {
  DisplayCapabilityQueryEntry rebuild_surfaces;
  DisplayCapabilityInitializeEntry initialize_format_state;
  DisplayCapabilityQueryEntry query_secondary_support;
  DisplayCapabilityQueryEntry query_tertiary_support;
  DisplayCapabilityFormatEntry query_format;
  DisplayCapabilitySelectionEntry select_default_format;
  DisplayCapabilityCallbackEntry install_callback;
  DisplayCapabilityCallbackEntry finalize_callback;
  DisplayCapabilityLoadU32Entry load_u32;
  DisplayCapabilityStoreU32Entry store_u32;
  DisplayCapabilityLoadU8Entry load_u8;
  DisplayCapabilityStoreU8Entry store_u8;
};

DisplayCapabilityStateDependencies&
display_capability_state_dependencies() noexcept;
void reset_display_capability_state_dependencies() noexcept;

// Initialize the native display capability word, probe every supported format
// slot, select the first zero-valued result, publish the selected format byte,
// install both callbacks and return whether the three primary support bits are
// all present.
int __cdecl initialize_display_capabilities() noexcept;

}  // namespace caocao::native
