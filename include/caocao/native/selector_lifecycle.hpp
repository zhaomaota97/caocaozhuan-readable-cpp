#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

struct SelectorLifecycleSnapshot {
  std::array<std::uint8_t, 0x70> entries;
  std::array<std::uint8_t, 0x40> object_selector_lifecycle_snapshot;
};

void initialize_selector_entries() noexcept;
void destroy_selector_entries() noexcept;
void initialize_selector_entries_and_register_exit() noexcept;
void initialize_default_selector() noexcept;
void destroy_default_selector() noexcept;
void initialize_default_selector_and_register_exit() noexcept;

SelectorLifecycleSnapshot selector_lifecycle_snapshot() noexcept;
std::uint8_t* selector_entries() noexcept;
void seed_differential_selector_lifecycle_state(
    std::uint32_t variant) noexcept;

}  // namespace caocao::native
