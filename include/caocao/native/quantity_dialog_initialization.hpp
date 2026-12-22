#pragma once

#include <cstdint>

namespace caocao::native {

using QuantityDialogInitializeEntry = std::int32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t command, void* window,
    const std::uint16_t* text, std::uint32_t flag) noexcept;

struct QuantityDialogInitializationDependencies {
  QuantityDialogInitializeEntry initialize_46dc1c;
};

QuantityDialogInitializationDependencies&
quantity_dialog_initialization_dependencies() noexcept;
void reset_quantity_dialog_initialization_dependencies() noexcept;

// Native function 0x0046DD57. Store the action, visibility flag and caller
// flag, choose the first decimal multiplier strictly above the low factor byte,
// then initialize the fixed quantity dialog. The native tail call's EAX value
// is the effective function result even though Ghidra labels this function void.
std::int32_t __fastcall initialize_quantity_dialog_46dd57(
    void* object, void* unused_edx, void* window, std::uint32_t action,
    std::uint32_t factor, std::uint32_t flag) noexcept;

}  // namespace caocao::native
