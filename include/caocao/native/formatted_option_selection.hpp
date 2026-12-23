#pragma once

#include <cstdint>

namespace caocao::native {

using FormattedOptionSelectValueEntry =
    std::uint32_t(__fastcall*)(void* object, void* unused_edx,
                               std::uint32_t selector) noexcept;
using FormattedOptionCopyTextEntry = std::uint8_t*(__fastcall*)(
    void* unused_object, void* unused_edx, std::uint8_t* output,
    const std::uint8_t* source) noexcept;
using FormattedOptionNoArgumentEntry = std::uint32_t(__cdecl*)() noexcept;
using FormattedOptionWindowQueryEntry =
    std::int32_t(__stdcall*)(void* window) noexcept;
using FormattedOptionWindowSetEntry =
    void*(__stdcall*)(void* window) noexcept;
using FormattedOptionShowWindowEntry =
    std::int32_t(__stdcall*)(void* window, std::int32_t command) noexcept;
using FormattedOptionWindowReadEntry = void*(__cdecl*)() noexcept;
using FormattedOptionToggleEntry = void(__cdecl*)() noexcept;
using FormattedOptionQueryEntry = std::uint32_t(__cdecl*)(
    const std::uint16_t* text, std::int32_t action_index) noexcept;
using FormattedOptionStoreEntry = void(__fastcall*)(
    void* object, std::uint32_t value) noexcept;

struct FormattedOptionSelectionDependencies {
  FormattedOptionSelectValueEntry select_value;
  FormattedOptionCopyTextEntry copy_text;
  FormattedOptionNoArgumentEntry configuration_is_three;
  FormattedOptionWindowReadEntry popup_window;
  FormattedOptionWindowReadEntry application_window;
  FormattedOptionWindowQueryEntry is_window_visible;
  FormattedOptionToggleEntry toggle_popup;
  FormattedOptionWindowSetEntry set_active_window;
  FormattedOptionShowWindowEntry show_window;
  FormattedOptionQueryEntry query_action;
  FormattedOptionStoreEntry store_selection;
};

FormattedOptionSelectionDependencies&
formatted_option_selection_dependencies() noexcept;
void reset_formatted_option_selection_dependencies() noexcept;

// Build at most three numbered lines from the fixed relation descriptor,
// preserve and restore the popup visibility in configuration mode three, query
// the selected action with the requested relation word, and store the
// zero-extended result plus one in the receiver.
std::uint32_t __cdecl choose_formatted_option_from_three_lines(
    void* object) noexcept;

}  // namespace caocao::native
