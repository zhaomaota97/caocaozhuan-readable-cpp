#pragma once

#include <cstdint>

namespace caocao::native {

using UnitDetailBandEntry = std::uint8_t (__fastcall*)(const void* object) noexcept;
using UnitDetailOpenEntry = std::intptr_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t resource, void* parent) noexcept;

struct UnitDetailDialogDependencies {
  UnitDetailBandEntry read_band;
  UnitDetailOpenEntry open_dialog;
};

UnitDetailDialogDependencies& unit_detail_dialog_dependencies() noexcept;
void reset_unit_detail_dialog_dependencies() noexcept;
std::uint8_t* unit_detail_entry_table_46f034() noexcept;

// Native function 0x0046F034. Store the low class index, conditionally store the
// two optional selection bytes when the class state band is below two, initialize
// the count and mode fields, then open dialog resource 0x149 under the game window.
void __fastcall initialize_unit_detail_dialog_46f034(
    void* receiver, void* unused_edx, std::uint32_t class_index,
    std::uint32_t selection_x, std::uint32_t selection_y) noexcept;

}  // namespace caocao::native
