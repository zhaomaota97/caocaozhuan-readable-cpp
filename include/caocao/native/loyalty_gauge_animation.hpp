#pragma once

#include <cstdint>

namespace caocao::native {

using LoyaltyGaugeSubtractEntry = std::uint8_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using LoyaltyGaugeRenderEntry = void(__cdecl*)(std::uint8_t value) noexcept;
using LoyaltyGaugeWaitEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using LoyaltyGaugeWindowEntry = void(__fastcall*)(
    void* window, void* unused_edx, std::int32_t selector,
    std::int32_t mode) noexcept;
using LoyaltyGaugePumpEntry = void(__cdecl*)() noexcept;

struct LoyaltyGaugeAnimationDependencies {
  LoyaltyGaugeSubtractEntry saturating_subtract_loyalty_gauge_animation_dependencies;
  LoyaltyGaugeRenderEntry render_bar;
  LoyaltyGaugeWaitEntry wait_animate_loyalty_gauge;
  LoyaltyGaugeWindowEntry render_window;
  LoyaltyGaugePumpEntry pump_messages_animate_loyalty_gauge;
};

LoyaltyGaugeAnimationDependencies& loyalty_gauge_animation_dependencies() noexcept;
void reset_loyalty_gauge_animation_dependencies() noexcept;

// Native function 0x0040D2A9. Apply an unsigned byte delta to object byte
// +0x12 over five deterministic integer steps, rendering the bar and action
// window for each step, then store the final byte and render one last frame.
void __fastcall animate_loyalty_gauge(
    void* object, void* unused_edx, std::uint8_t delta) noexcept;

// Native function 0x0040D3AE. Apply the decreasing form of the same five-step
// animation, saturating the delta at the current byte instead of at 100 and
// rendering the second action-window selector.
void __fastcall animate_loyalty_gauge_decrease(
    void* object, void* unused_edx, std::uint8_t delta) noexcept;

}  // namespace caocao::native
