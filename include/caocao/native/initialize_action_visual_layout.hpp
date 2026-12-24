#pragma once

#include <cstdint>

namespace caocao::native {

using ActionVisualActivationEntry = std::uint32_t (__cdecl*)(
    std::uint8_t first, std::uint8_t second, std::uint8_t third,
    std::uint32_t fourth) noexcept;
using ActionVisualMethodEntry = void (__fastcall*)(void*, void*) noexcept;
using ActionVisualQueryEntry = std::uint32_t (__fastcall*)(void*, void*) noexcept;
using ActionVisualPanelEntry = std::uint32_t (__fastcall*)(
    void*, void*, std::uint32_t) noexcept;

struct ActionVisualLayoutDependencies {
  ActionVisualActivationEntry query_activation;
  ActionVisualQueryEntry query_dimension;
  ActionVisualQueryEntry query_selected_unit;
  ActionVisualQueryEntry query_record_metric;
  ActionVisualQueryEntry query_object_metric;
  ActionVisualMethodEntry prepare_visual;
  ActionVisualPanelEntry compute_action_panel;
  ActionVisualQueryEntry compute_action_state;
  ActionVisualMethodEntry finalize_layout;
};

ActionVisualLayoutDependencies& action_visual_layout_dependencies() noexcept;
void reset_action_visual_layout_dependencies() noexcept;

// Copy the active coordinate bytes, validate the selected action, size and
// clamp the visual window, prepare the action image, publish the panel and
// auxiliary state, finalize the layout and mark it initialized.
void __fastcall initialize_action_visual_layout(void* object, void*) noexcept;

}  // namespace caocao::native
