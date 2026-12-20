#pragma once

#include <cstdint>

namespace caocao::native {

using WindowPaletteDeleteEntry = void (*)(void* holder);
using WindowPaletteSwapHeapRetryEntry = std::uint32_t (*)(std::uint32_t value);
using WindowPaletteAllocateEntry = std::uint32_t (*)(std::uint32_t size);
using WindowPaletteFreeEntry = void (*)(std::uint32_t block);
using WindowPaletteDisplayDepthEntry = std::int32_t (*)(void* device_context);
using WindowPaletteCreateEntry = void* (__stdcall*)(const void* log_palette);
using WindowPaletteSelectEntry = void* (__stdcall*)(
    void* device_context, void* palette, std::int32_t foreground);
using WindowPaletteRealizeEntry = std::uint32_t (__stdcall*)(
    void* device_context);
using WindowPalettePrepareEntry = std::uint32_t (*)(void* holder);

struct WindowPaletteDependencies {
  WindowPalettePrepareEntry prepare_palette;
  WindowPaletteDeleteEntry delete_palette;
  WindowPaletteSwapHeapRetryEntry swap_heap_retry;
  WindowPaletteAllocateEntry allocate;
  WindowPaletteFreeEntry free;
  WindowPaletteDisplayDepthEntry display_depth;
  WindowPaletteCreateEntry create_palette;
  WindowPaletteSelectEntry select_palette;
  WindowPaletteRealizeEntry realize_palette;
};

WindowPaletteDependencies& window_palette_dependencies() noexcept;
void reset_window_palette_state() noexcept;

// Native function 0x0040B3AC. Delete an existing palette, allocate and fill a
// 0x404-byte LOGPALETTE using the native eight-bit or fixed-palette branch,
// create the GDI palette, release the temporary block and return the handle.
std::uint32_t __cdecl prepare_palette_40b3ac(void* holder) noexcept;

// Native function 0x0040B540. Ensure the holder owns a palette, then select it
// into the supplied DC with the caller's foreground flag and realize it.
void __cdecl select_palette_40b540(
    void* holder, void* device_context, std::int32_t foreground) noexcept;

}  // namespace caocao::native
