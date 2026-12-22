#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRecordCommitValidateEntry =
    std::uint32_t (*)(const void* source, std::uint8_t action) noexcept;
using ActionRecordCommitBandEntry =
    std::uint8_t (*)(const void* table_entry) noexcept;
using ActionRecordCommitRemoveEntry =
    std::uint32_t (*)(void* receiver, std::uint32_t band) noexcept;
using ActionRecordCommitStoreEntry = void (*)(
    void* source, std::uint32_t band, std::uint32_t action,
    std::uint32_t second, std::uint32_t third) noexcept;
using ActionRecordCommitNotifyEntry =
    void (*)(void* receiver, std::uint32_t band) noexcept;
using ActionRecordCommitWordEntry =
    std::uint32_t (*)(const void* source) noexcept;
using ActionRecordCommitToggleEntry =
    void (*)(std::uint32_t value) noexcept;

struct ActionRecordCommitDependencies {
  ActionRecordCommitValidateEntry validate_action_dialog_selection_commit_dependencies;
  ActionRecordCommitBandEntry band;
  ActionRecordCommitRemoveEntry remove;
  ActionRecordCommitStoreEntry store_action_record_commit_dependencies;
  ActionRecordCommitNotifyEntry notify_action_dialog_action_commit_dependencies;
  ActionRecordCommitWordEntry record_word;
  ActionRecordCommitToggleEntry toggle_dispatch_action_sound;
};

ActionRecordCommitDependencies&
action_record_commit_dependencies() noexcept;
void reset_action_record_commit_dependencies() noexcept;

// Native function 0x00468D7E. Validate and remove an action record, store the
// committed triplet, refresh the action dialog, then forward the source record's
// masked word to the secondary-panel toggle.
std::uint32_t __fastcall commit_action_record(
    void* receiver, void*, const std::uint8_t* record) noexcept;

}  // namespace caocao::native
