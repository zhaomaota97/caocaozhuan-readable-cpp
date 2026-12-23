#pragma once
#include <cstdint>
namespace caocao::native {
using ActionEffectContainerEntry = std::uint32_t(__cdecl*)(void* container) noexcept;
using ActionEffectLoadEntry = std::uint32_t(__cdecl*)(
    void* scene, const char* path, std::uint8_t index,
    std::uint32_t output, std::uint32_t limit) noexcept;
using ActionEffectAddEntry = std::uint8_t(__cdecl*)(
    void* scene, std::uint32_t unit_index) noexcept;
using ActionEffectPresentEntry = void(__cdecl*)(
    void* scene, void* receiver, std::uint32_t finalize_presentation) noexcept;
using ActionEffectDestroyEntry = void(__cdecl*)(void* scene) noexcept;
struct ActionEffectSequenceDependencies {
  ActionEffectContainerEntry container;
  ActionEffectLoadEntry load;
  ActionEffectAddEntry add;
  ActionEffectPresentEntry present;
  ActionEffectDestroyEntry destroy;
};
ActionEffectSequenceDependencies& action_effect_sequence_dependencies() noexcept;
void reset_action_effect_sequence_dependencies() noexcept;
// Run the fixed eight MEFF.E5 effect groups, matching each receiver effect
// byte against the current class, presenting once for each group with at least
// one appended unit, then destroying scene members.
void __fastcall play_action_effect_sequence(void* receiver, void*) noexcept;
}  // namespace caocao::native
