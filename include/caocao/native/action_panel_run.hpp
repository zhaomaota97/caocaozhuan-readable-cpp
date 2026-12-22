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
  ActionPanelRunInitializeEntry initialize_4061fc;
  ActionPanelRunEntry update_405e03;
  ActionPanelRunEntry render_405744;
  ActionPanelRunEntry secondary_405889;
  ActionPanelRunReadyEntry ready_406181;
  ActionPanelRunEntry finish_405c6c;
  ActionPanelRunEntry tail_40639a;
};

ActionPanelRunDependencies& action_panel_run_dependencies() noexcept;
void reset_action_panel_run_dependencies() noexcept;

// Native function 0x004064F1. Initialize the panel, then run at most two full
// update/render/ready cycles. A zero ready result exits after that cycle. The
// final pair runs after either the ready failure or the two-cycle limit.
void __fastcall run_action_panel_4064f1(
    void* receiver, void* unused_edx, std::uint8_t acting_unit,
    std::uint8_t target_unit) noexcept;

}  // namespace caocao::native
