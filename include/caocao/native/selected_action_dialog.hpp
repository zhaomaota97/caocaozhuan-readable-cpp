#pragma once

#include <cstdint>

namespace caocao::native {

using SelectedActionConstructEntry = void*(__fastcall*)(void* object, void*) noexcept;
using SelectedActionLookupEntry = std::uint32_t(__fastcall*)(
    void* object, void*, std::int32_t selection) noexcept;
using SelectedActionOpenEntry = std::intptr_t(__fastcall*)(
    void* object, void*, void* parent, std::uint32_t action) noexcept;
using SelectedActionDestroyEntry = void(__fastcall*)(void* object, void*) noexcept;

struct SelectedActionDialogDependencies {
  SelectedActionConstructEntry construct_temporary;
  SelectedActionLookupEntry lookup_action;
  SelectedActionOpenEntry open_dialog;
  SelectedActionDestroyEntry destroy_temporary;
};

SelectedActionDialogDependencies& selected_action_dialog_dependencies() noexcept;
void reset_selected_action_dialog_dependencies() noexcept;

// Reject negative selections. Otherwise construct the native 0x2048-byte
// temporary window object, query the selected action value, open the parent at
// receiver+0x0C as dialog resource 0x11D, and destroy the temporary object.
void __fastcall open_selected_action_dialog(
    void* receiver, void*, std::int32_t selection) noexcept;

}  // namespace caocao::native
