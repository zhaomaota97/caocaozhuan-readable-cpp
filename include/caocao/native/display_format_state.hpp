#pragma once

#include <cstdint>

namespace caocao::native {

using DisplayFormatNoArgEntry = void(__cdecl*)() noexcept;
using DisplayFormatDimensionsEntry = void(__cdecl*)(
    std::uint32_t* width, std::uint32_t* height) noexcept;
using DisplayFormatPairEntry = void*(__fastcall*)(
    std::uint32_t* pair, void* unused_edx, std::uint32_t value) noexcept;
using DisplayFormatModeEntry = void(__cdecl*)(std::uint32_t value) noexcept;
using DisplayFormatStoreEntry = void(__cdecl*)(
    std::uintptr_t address, std::uint32_t value) noexcept;

struct DisplayFormatStateDependencies {
  DisplayFormatNoArgEntry initialize_surfaces;
  DisplayFormatDimensionsEntry read_dimensions;
  DisplayFormatPairEntry initialize_pair;
  DisplayFormatModeEntry set_surface_mode;
  DisplayFormatStoreEntry store_global;
};

DisplayFormatStateDependencies&
display_format_state_dependencies() noexcept;
void reset_display_format_state_dependencies() noexcept;

// Initialize renderer surfaces, resolve the selected surface dimensions,
// publish the paired format state and fixed layout fields, select mode three,
// then clear the remaining format fields in native order.
void __cdecl initialize_display_format_state() noexcept;

}  // namespace caocao::native
