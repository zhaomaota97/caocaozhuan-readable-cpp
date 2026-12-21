#pragma once

#include <cstdint>

namespace caocao::native {

using ActionStatusRenderStateEntry = std::uint8_t (__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionStatusRenderMaskEntry = std::uint32_t (__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t mask) noexcept;
using ActionStatusRenderTextSetterEntry = void (__fastcall*)(
    void* surface, void* unused_edx, std::uint32_t value) noexcept;
using ActionStatusRenderCopyEntry = std::uint8_t* (__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionStatusRenderFormattedTextEntry = void (__cdecl*)(
    const void* ignored, const std::uint8_t* format, ...) noexcept;

struct ActionStatusRenderDependencies {
  ActionStatusRenderStateEntry state_43fc1a;
  ActionStatusRenderMaskEntry mask_425af0;
  ActionStatusRenderTextSetterEntry set_surface_state_40ed36;
  ActionStatusRenderTextSetterEntry set_shadow_enabled_40ed0a;
  ActionStatusRenderTextSetterEntry set_color_40ec84;
  ActionStatusRenderTextSetterEntry set_shadow_index_40ecf4;
  ActionStatusRenderCopyEntry copy_selected_record_4430e0;
  ActionStatusRenderFormattedTextEntry draw_formatted_text_40faa0;
};

ActionStatusRenderDependencies& action_status_render_dependencies() noexcept;
void reset_action_status_render_dependencies() noexcept;

// Native function 0x004403AA. Select a color and shadow from the selected
// unit-action record's normalized state byte at +0x05, optionally brighten
// state zero when the highlighted argument is nonzero and record byte +0x0D
// has bit two set, draw the action record name through the fixed text surface
// at 0x00492F38, then restore the native default text attributes.
void __fastcall render_action_status_text_4403aa(
    const void* object, void* unused_edx, std::uint32_t highlighted) noexcept;

}  // namespace caocao::native
