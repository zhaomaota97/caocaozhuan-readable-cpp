#pragma once

#include <cstdint>

namespace caocao::native {

using ActionPanelTextPredicateEntry = std::uint32_t(__cdecl*)(
    std::uint32_t value) noexcept;
using ActionPanelTextStateEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelTextConditionEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelTextLookupEntry = const std::uint8_t*(__cdecl*)(
    std::uint32_t index) noexcept;
using ActionPanelTextLengthEntry = std::uint32_t(__cdecl*)(
    const char* text) noexcept;
using ActionPanelTextMoveEntry = void(__fastcall*)(
    void* surface, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;
using ActionPanelTextSetterEntry = void(__fastcall*)(
    void* surface, void* unused_edx, std::uint32_t value) noexcept;
using ActionPanelTextDrawEntry = void(__cdecl*)(
    const void* ignored, const std::uint8_t* format) noexcept;
using ActionPanelTextDrawValueEntry = void(__cdecl*)(
    const void* ignored, const std::uint8_t* format,
    std::uint32_t value) noexcept;

struct ActionPanelTextRenderDependencies {
  ActionPanelTextPredicateEntry class_is_in_detail_set_449bac;
  ActionPanelTextPredicateEntry class_is_16_449c36;
  ActionPanelTextStateEntry class_state_43e320;
  ActionPanelTextConditionEntry item_condition_409540;
  ActionPanelTextLookupEntry action_name;
  ActionPanelTextLookupEntry weather_name;
  ActionPanelTextLengthEntry string_length_47fc5a;
  ActionPanelTextMoveEntry move_text_40ebd7;
  ActionPanelTextSetterEntry set_color_40ec84;
  ActionPanelTextDrawEntry draw_text_40faa0;
  ActionPanelTextDrawValueEntry draw_value_40faa0;
};

ActionPanelTextRenderDependencies&
action_panel_text_render_dependencies() noexcept;
void reset_action_panel_text_render_dependencies() noexcept;

// Native function 0x00440E89. Render the mode-specific secondary text of the
// selected action panel. Coordinates are advanced exactly as in the native
// stack local, including the different mode-two advances for named and generic
// action classes. Mode four renders weather-specific damage or validity text.
void __cdecl render_action_panel_secondary_text_440e89(
    std::int32_t x, std::int32_t y, std::uint32_t display_value,
    std::uint32_t result_value, std::uint32_t mode,
    std::uint32_t item_or_class) noexcept;

}  // namespace caocao::native
