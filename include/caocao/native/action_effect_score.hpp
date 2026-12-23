#pragma once

#include <cstdint>

namespace caocao::native {

using ActionEffectClassEntry = std::uint8_t (__cdecl*)(
    const void* class_record) noexcept;
using ActionEffectRecordByteEntry = std::uint8_t (__cdecl*)(
    const void* record) noexcept;
using ActionEffectRecordIdentityEntry = std::uint32_t (__cdecl*)(
    const void* unit_record) noexcept;
using ActionEffectActionKindEntry = std::uint8_t (__cdecl*)(
    std::uint32_t action_type) noexcept;
using ActionEffectRecordValueEntry = std::uint32_t (__cdecl*)(
    const void* unit_record) noexcept;
using ActionEffectScoreEntry = std::uint8_t (__fastcall*)(
    const void* action_record, void* owner) noexcept;
using ActionEffectStateWordEntry = std::uint16_t (__cdecl*)(
    const void* state) noexcept;
using ActionEffectSaturatingSubtractEntry = std::uint32_t (__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;

struct ActionEffectScoreDependencies {
  ActionEffectClassEntry class_byte;
  ActionEffectRecordByteEntry record_byte;
  ActionEffectRecordIdentityEntry unit_identity;
  ActionEffectActionKindEntry action_kind;
  ActionEffectRecordValueEntry unit_attack;
  ActionEffectScoreEntry action_score;
  ActionEffectStateWordEntry special_state_word;
  ActionEffectSaturatingSubtractEntry saturating_subtract;
};

ActionEffectScoreDependencies& action_effect_score_dependencies() noexcept;
void reset_action_effect_score_dependencies() noexcept;

// Compute the native action-effect score from the selected unit's attack and
// the acting unit's records. Class zero and one use the ordinary difference
// schedule; class zero additionally uses the stronger attack selector path for
// supported actions. The selected-unit identity match doubles that path, and
// the final multiplier is applied to the low byte of the action score.
std::uint32_t __fastcall calculate_action_effect_score(
    const std::uint8_t* object, void* unused_edx,
    std::uint32_t selector) noexcept;

}  // namespace caocao::native
