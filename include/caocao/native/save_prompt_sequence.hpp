#pragma once

#include <cstdint>

namespace caocao::native {

using SavePromptNoArgEntry = void (__cdecl*)() noexcept;
using SavePromptStoreEntry = void (__cdecl*)(
    void* receiver, std::uint32_t value) noexcept;
using SavePromptTitleEntry = std::uint32_t (__cdecl*)(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept;

struct SavePromptSequenceDependencies {
  SavePromptNoArgEntry refresh_surface_41e68f;
  SavePromptNoArgEntry refresh_palette_41e1e9;
  SavePromptStoreEntry store_mode_40be00;
  SavePromptTitleEntry run_title_action_42f699;
  SavePromptNoArgEntry save_state_41a466;
  SavePromptNoArgEntry initialize_text_41e222;
};

SavePromptSequenceDependencies&
save_prompt_sequence_dependencies() noexcept;
void reset_save_prompt_sequence_dependencies() noexcept;

// Native function 0x0044ED5B. Refresh the selected surface and animated
// palette, store mode byte 4 at fixed receiver 0x004AC63C, run the native
// title-mode save prompt with the fixed 0x0048E210 text, and enter the save
// path only when that prompt returns nonzero. Palette initialization always
// follows the conditional save path.
void __cdecl prompt_and_save_state_44ed5b() noexcept;

}  // namespace caocao::native
