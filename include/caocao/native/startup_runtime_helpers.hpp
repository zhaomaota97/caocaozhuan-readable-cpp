#pragma once

#include <cstdint>

namespace caocao::native {

using StartupCurrentDirectoryEntry = std::uint32_t (__stdcall*)(
    std::uint32_t capacity, char* buffer) noexcept;
using StartupMaskedDrawEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* mask) noexcept;
using StartupGlobalU32Entry = std::uint32_t (__cdecl*)(
    const void* address) noexcept;
using StartupAbortEntry = std::uint32_t (__cdecl*)() noexcept;

struct StartupRuntimeHelperDependencies {
  StartupCurrentDirectoryEntry get_current_directory;
  StartupMaskedDrawEntry draw_masked_bitmap;
  StartupGlobalU32Entry read_global_u32;
  StartupAbortEntry abort;
  StartupAbortEntry terminate;
};

StartupRuntimeHelperDependencies& startup_runtime_helper_dependencies() noexcept;
void reset_startup_runtime_helper_dependencies() noexcept;

// Query exactly 0x100 current-directory bytes,
// ignore the Win32 result, lowercase the first byte with OR 0x20 and subtract
// 0x60 without sign extension. The native caller therefore receives A=1..Z=26.
std::uint32_t __cdecl current_drive_from_directory() noexcept;

// When native global dword 0x0048ECF4 is nonzero,
// forward the five drawing arguments to draw_surface_masked_bitmap in unchanged order. The
// stdcall entry always releases the five stack arguments, including the gated
// path where no draw occurs.
void __stdcall guarded_masked_draw(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* mask) noexcept;

// Dereference the supplied exception pointer once, inspect the first dword of
// the resulting record, call the recovered main-runtime termination entry only
// for native C++ exception code 0xE06D7363, then return zero in every case.
std::uint32_t __cdecl dispatch_exception_or_abort(
    const void* const* exception_pointer) noexcept;

// Tail-forward to the recovered run-time termination entry and preserve EAX if
// the native termination path is replaced by a returning test hook.
std::uint32_t __cdecl abort_via_run() noexcept;

}  // namespace caocao::native
