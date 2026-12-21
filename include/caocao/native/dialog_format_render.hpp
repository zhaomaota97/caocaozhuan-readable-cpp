#pragma once

#include <cstdint>

namespace caocao::native {

using DialogFormattedRenderEntry = void (__fastcall*)(
    void* receiver, void*, const std::uint8_t* text) noexcept;

struct DialogFormatRenderDependencies {
  DialogFormattedRenderEntry render;
};

DialogFormatRenderDependencies& dialog_format_render_dependencies() noexcept;
void reset_dialog_format_render_dependencies() noexcept;

// Native function 0x0046DCBB. Clear the first 0x40 bytes of a 0x80-byte local
// buffer, format the supplied native format string and variadic arguments with
// wvsprintfA, then forward the receiver and resulting bytes to 0x0046D43A.
void __cdecl format_dialog_fragment_46dcbb(
    void* receiver, const char* format, ...) noexcept;

}  // namespace caocao::native
