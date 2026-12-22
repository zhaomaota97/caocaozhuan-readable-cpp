#pragma once

#include <cstdint>

namespace caocao::native {

using ActionPanelRunEntry = void(__fastcall*)(void* receiver, void* unused_edx) noexcept;
using ActionPanelRunInitializeEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint8_t acting_unit,
    std::uint8_t target_unit) noexcept;
using ActionPanelRunReadyEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;

struct ActionPanelRunDependencies {
  ActionPanelRunInitializeEntry initialize_action_panel_run_dependencies;
  ActionPanelRunEntry update_action_panel_run_dependencies;
  ActionPanelRunEntry render_action_panel_run_dependencies;
  ActionPanelRunEntry secondary;
  ActionPanelRunReadyEntry ready;
  ActionPanelRunEntry finish_action_panel_run_dependencies;
  ActionPanelRunEntry tail;
};

ActionPanelRunDependencies& action_panel_run_dependencies() noexcept;
void reset_action_panel_run_dependencies() noexcept;

// Native function 0x004064F1. Initialize the panel, then run at most two full
// update/render/ready cycles. A zero ready result exits after that cycle. The
// final pair runs after either the ready failure or the two-cycle limit.
void __fastcall run_action_panel(
    void* receiver, void* unused_edx, std::uint8_t acting_unit,
    std::uint8_t target_unit) noexcept;

}  // namespace caocao::native
