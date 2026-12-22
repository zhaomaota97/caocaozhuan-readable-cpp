#pragma once

#include <cstdint>

namespace caocao::native {

using DialogPauseRevealLookupEntry = std::uintptr_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using DialogPauseRevealMagnifyEntry = void(__cdecl*)(
    const std::uint8_t* pixels, std::uint8_t* output,
    std::uint32_t width, std::uint32_t height) noexcept;
using DialogPauseRevealConfigureEntry = void(__cdecl*)(
    std::uint32_t surface, std::uint32_t color,
    std::uint32_t mode) noexcept;
using DialogPauseRevealCopyEntry = void(__cdecl*)(
    const void* source, void* destination, std::uint32_t bytes) noexcept;
using DialogPauseRevealTintEntry = void(__cdecl*)(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height,
    std::uint8_t shade) noexcept;
using DialogPauseRevealBlitEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint32_t width, std::int32_t height,
    const std::uint8_t* pixels, void* bitmap_header) noexcept;
using DialogPauseRevealDeadlineEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using DialogPauseRevealWaitEntry = void(__cdecl*)() noexcept;
using DialogPauseRevealDispatchEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t side,
    std::uint32_t action) noexcept;
using DialogPauseRevealFinishEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t side,
    const std::uint16_t* text, std::uint32_t first) noexcept;

struct DialogPauseRevealDependencies {
  DialogPauseRevealLookupEntry lookup_container;
  DialogPauseRevealMagnifyEntry magnify_bitmap;
  DialogPauseRevealConfigureEntry configure_surface;
  DialogPauseRevealCopyEntry copy_bytes;
  DialogPauseRevealTintEntry tint_bitmap;
  DialogPauseRevealBlitEntry blit_bitmap;
  DialogPauseRevealDeadlineEntry set_deadline;
  DialogPauseRevealWaitEntry wait_for_deadline;
  DialogPauseRevealDispatchEntry dispatch_action;
  DialogPauseRevealFinishEntry finish_transition;
};

DialogPauseRevealDependencies&
dialog_pause_reveal_dependencies() noexcept;
void reset_dialog_pause_reveal_dependencies() noexcept;

// Native function 0x00449480. When the pause receiver is active, select the
// front or back record and its byte-0x0D icon slice, magnify the icon, tint and
// blit sixteen shrinking shades into the record, optionally dispatch the
// selected pause action, and finish the transition.
void __fastcall reveal_dialog_pause_panel(
    void* receiver, void* unused_edx, std::uint32_t side,
    const std::uint16_t* text, std::uint32_t action) noexcept;

}  // namespace caocao::native
