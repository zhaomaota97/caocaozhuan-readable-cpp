#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDeltaCopyEntry = char*(__cdecl*)(
    char* output, const char* source) noexcept;
using ActionDeltaFormatEntry = std::int32_t(__cdecl*)(
    char* output, const char* format, std::int32_t difference) noexcept;

struct ActionDeltaFormatDependencies {
  ActionDeltaCopyEntry copy_action_delta_format_dependencies;
  ActionDeltaFormatEntry format;
};

ActionDeltaFormatDependencies& action_delta_format_dependencies() noexcept;
void reset_action_delta_format_dependencies() noexcept;

// Native function 0x004693CD. Format a signed panel difference as empty text,
// `+%d` for positive values or `%d` for negative values and return the caller's
// buffer. The native this pointer is preserved but is not used by the format.
char* __fastcall format_action_delta(
    const void* receiver, void* unused_edx, char* output,
    std::int32_t difference) noexcept;

}  // namespace caocao::native
