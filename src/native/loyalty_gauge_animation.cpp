#include <caocao/native/loyalty_gauge_animation.hpp>

#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_progress_bar.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_runtime.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::size_t kGaugeOffset = 0x12U;
constexpr std::uint32_t kMaximum = 100U;
constexpr std::uint32_t kStepCount = 5U;
constexpr std::uintptr_t kActionWindow = 0x004B6A98U;

std::uint8_t __cdecl default_subtract(
    std::uint32_t first, std::uint32_t second) noexcept {
  return byte_saturating_subtract(first, second);
}

void __cdecl default_render(std::uint8_t value) noexcept {
  render_alignment_progress_bar(value);
}

void __fastcall default_wait(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(timing, unused_edx, amount);
}

void __fastcall default_window(
    void* window, void* unused_edx, std::int32_t selector,
    std::int32_t mode) noexcept {
  render_action_window(window, unused_edx, selector, mode);
}

void __cdecl default_pump() noexcept {
  wait_for_timing();
}

constexpr LoyaltyGaugeAnimationDependencies kDefaultDependencies = {
    &default_subtract,
    &default_render,
    &default_wait,
    &default_window,
    &default_pump,
};

LoyaltyGaugeAnimationDependencies dependencies = kDefaultDependencies;

}  // namespace

LoyaltyGaugeAnimationDependencies&
loyalty_gauge_animation_dependencies() noexcept {
  return dependencies;
}

void reset_loyalty_gauge_animation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall animate_loyalty_gauge(
    void* object, void*, std::uint8_t delta) noexcept {
  auto& hooks = loyalty_gauge_animation_dependencies();
  auto* const gauge = static_cast<std::uint8_t*>(object) + kGaugeOffset;

  if (static_cast<std::uint32_t>(*gauge) + delta > kMaximum) {
    delta = hooks.saturating_subtract_loyalty_gauge_animation_dependencies(kMaximum, *gauge);
  }

  const auto step = static_cast<std::uint8_t>(delta / kStepCount);
  for (std::uint8_t index = 0; index < kStepCount; ++index) {
    const auto value = static_cast<std::uint8_t>(
        static_cast<std::uint32_t>(*gauge) + index * step);
    hooks.render_bar(value);
    hooks.wait_animate_loyalty_gauge(timing_deadline_object(), nullptr, 3U);
    hooks.render_window(
        reinterpret_cast<void*>(kActionWindow), nullptr, 0,
        static_cast<std::int32_t>((index + 1U) & 1U));
    hooks.pump_messages_animate_loyalty_gauge();
  }

  *gauge = static_cast<std::uint8_t>(*gauge + delta);
  hooks.render_bar(*gauge);
  hooks.render_window(
      reinterpret_cast<void*>(kActionWindow), nullptr, 0, 0);
  hooks.wait_animate_loyalty_gauge(timing_deadline_object(), nullptr, 1U);
  hooks.pump_messages_animate_loyalty_gauge();
}

void __fastcall animate_loyalty_gauge_decrease(
    void* object, void*, std::uint8_t delta) noexcept {
  auto& hooks = loyalty_gauge_animation_dependencies();
  auto* const gauge = static_cast<std::uint8_t*>(object) + kGaugeOffset;

  if (*gauge < delta) delta = *gauge;

  const auto step = static_cast<std::uint8_t>(delta / kStepCount);
  for (std::uint8_t index = 0; index < kStepCount; ++index) {
    const auto value = static_cast<std::uint8_t>(*gauge - index * step);
    hooks.render_bar(value);
    hooks.wait_animate_loyalty_gauge(timing_deadline_object(), nullptr, 3U);
    hooks.render_window(
        reinterpret_cast<void*>(kActionWindow), nullptr, 1,
        static_cast<std::int32_t>((index + 1U) & 1U));
    hooks.pump_messages_animate_loyalty_gauge();
  }

  *gauge = static_cast<std::uint8_t>(*gauge - delta);
  hooks.render_bar(*gauge);
  hooks.render_window(
      reinterpret_cast<void*>(kActionWindow), nullptr, 1, 0);
  hooks.wait_animate_loyalty_gauge(timing_deadline_object(), nullptr, 1U);
  hooks.pump_messages_animate_loyalty_gauge();
}

}  // namespace caocao::native
