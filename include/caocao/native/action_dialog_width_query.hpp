#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogWidthSendMessageEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::intptr_t lparam) noexcept;

struct ActionDialogWidthQueryDependencies {
  ActionDialogWidthSendMessageEntry send_message;
};

ActionDialogWidthQueryDependencies&
action_dialog_width_query_dependencies() noexcept;
void reset_action_dialog_width_query_dependencies() noexcept;

// Native function 0x0046C4B9. Query the action dialog's measured text width
// and apply the fixed 51/54-pixel clamps, or query the alternate text and add
// ten pixels when mode is nonzero. The native result arithmetic wraps at 32 bits.
std::int32_t __fastcall query_action_dialog_width_46c4b9(
    void* receiver, void* unused_edx, std::int32_t mode) noexcept;

}  // namespace caocao::native
