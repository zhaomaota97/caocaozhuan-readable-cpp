#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

struct SelectorLifecycleSnapshot {
  std::array<std::uint8_t, 0x70> entries_49cef8;
  std::array<std::uint8_t, 0x40> object_4a1100;
};

void initialize_selector_entries_42678f() noexcept;
void destroy_selector_entries_4267be() noexcept;
void initialize_selector_entries_and_register_exit_426780() noexcept;
void initialize_default_selector_4267e5() noexcept;
void destroy_default_selector_426806() noexcept;
void initialize_default_selector_and_register_exit_4267d6() noexcept;

SelectorLifecycleSnapshot selector_lifecycle_snapshot() noexcept;
std::uint8_t* selector_entries_49cef8() noexcept;
void seed_differential_selector_lifecycle_state(
    std::uint32_t variant) noexcept;

}  // namespace caocao::native
