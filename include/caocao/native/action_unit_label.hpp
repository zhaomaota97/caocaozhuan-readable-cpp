#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitLabelActiveEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitLabelFormatEntry = void(__cdecl*)(
    char* output, std::int32_t unit) noexcept;

struct ActionUnitLabelDependencies {
  ActionUnitLabelActiveEntry active_40c76e;
  ActionUnitLabelFormatEntry format_label_461ef3;
};

ActionUnitLabelDependencies& action_unit_label_dependencies() noexcept;
void reset_action_unit_label_dependencies() noexcept;

// Native function 0x00462174. Format the active unit label or clear the caller
// buffer through the native empty wsprintfA fallback.
void __cdecl format_action_unit_label_462174(
    char* output, std::int32_t unit) noexcept;

}  // namespace caocao::native
