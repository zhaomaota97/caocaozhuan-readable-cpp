#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

inline constexpr std::size_t kUnitClassCount = 0x35U;
inline constexpr std::size_t kUnitClassRecordStride = 0x1BU;
inline constexpr std::size_t kUnitClassAttackRangeOffset = 0x01U;
inline constexpr std::uint8_t kUnitClassMaximumAttackRange = 0x0FU;

// Return the original GBK class label selected by the recovered 53-row table.
const char* unit_class_attack_editor_name(std::uint8_t class_index) noexcept;

// Read or replace the HITAREA.E5 selector stored in the live class record.
// These helpers write the same fixed table consumed by the recovered unit
// information renderer, so edits take effect without a parallel data model.
std::uint8_t unit_class_attack_range(std::uint8_t class_index) noexcept;
bool set_unit_class_attack_range(
    std::uint8_t class_index, std::uint8_t attack_range) noexcept;

// Clear the non-mapped fallback used by isolated tests.
void reset_unit_class_attack_editor_fallback() noexcept;

// Show the modal readable-host editor owned by the native game window.
void show_unit_class_attack_editor(void* owner_window) noexcept;

}  // namespace caocao::native
