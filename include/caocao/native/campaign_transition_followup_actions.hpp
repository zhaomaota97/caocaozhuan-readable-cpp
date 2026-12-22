#pragma once

#include <cstdint>

namespace caocao::native {

using CampaignFollowupRestoreEntry = std::uint32_t(__fastcall*)(void* receiver,
    void* unused_edx, std::uintptr_t text, std::uint32_t mode) noexcept;
using CampaignFollowupEventEntry = void(__fastcall*)(void* receiver,
    void* unused_edx, std::uint32_t action, std::uint32_t value,
    std::uint32_t first, std::uint32_t second) noexcept;
using CampaignFollowupSelectionEntry = void(__fastcall*)(void* receiver,
    void* unused_edx, std::uint32_t action, std::int32_t target,
    std::uint8_t state, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept;
using CampaignFollowupQueryEntry = std::uint32_t(__cdecl*)(const void* text,
    std::int32_t mode) noexcept;
using CampaignFollowupSoundEntry = void(__fastcall*)(void* state,
    void* unused_edx, std::int32_t sound, std::int32_t restart) noexcept;
using CampaignFollowupDeadlineEntry = void(__fastcall*)(void* object,
    void* unused_edx, std::int32_t amount) noexcept;
using CampaignFollowupWaitEntry = void(__cdecl*)() noexcept;
using CampaignFollowupActionGrowthEntry = std::uint8_t(__fastcall*)(
    void* record, void* unused_edx, std::uint8_t amount,
    std::int32_t rebuild) noexcept;
using CampaignFollowupScoreLimitEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CampaignFollowupLimitApplyEntry = void(__fastcall*)(std::uint32_t* object,
    void* unused_edx, std::uint32_t limit) noexcept;
using CampaignFollowupClampedAddEntry = void(__cdecl*)(void* object,
    std::uint32_t amount) noexcept;
using CampaignFollowupTitleActionEntry = std::uint32_t(__cdecl*)(
    std::uint32_t mode, const std::uint32_t* format_arguments) noexcept;
using CampaignFollowupRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CampaignFollowupStateBandEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CampaignFollowupInsertEntry = std::uint8_t(__fastcall*)(void* table,
    void* unused_edx, std::uint8_t index, std::uint8_t value,
    std::uint8_t extra) noexcept;
using CampaignTransitionObjectInitEntry = void*(__fastcall*)(
    void* object) noexcept;
using CampaignTransitionObjectDestroyEntry = void(__fastcall*)(
    void* object) noexcept;
using CampaignTransitionDetailEntry = void(__fastcall*)(void* dialog,
    void* unused_edx, std::uint32_t class_index, std::uint32_t selection_x,
    std::uint32_t selection_y) noexcept;

struct CampaignTransitionRequestDependencies {
  CampaignTransitionObjectInitEntry initialize_object_40e0b0;
  CampaignTransitionObjectDestroyEntry destroy_object_40e120;
  CampaignFollowupTitleActionEntry title_action_42f699;
  CampaignTransitionDetailEntry initialize_detail_46f034;
};

struct CampaignTransitionFollowupDependencies {
  CampaignFollowupRestoreEntry restore_45965d;
  CampaignFollowupEventEntry event_45778f;
  CampaignFollowupSelectionEntry selection_457428;
  CampaignFollowupQueryEntry query_42de12;
  CampaignFollowupSoundEntry sound_47467a;
  CampaignFollowupDeadlineEntry set_deadline_403340;
  CampaignFollowupWaitEntry wait_42c4e0;
  CampaignFollowupActionGrowthEntry grow_action_4073b8;
  CampaignFollowupScoreLimitEntry score_limit_500_40721b;
  CampaignFollowupScoreLimitEntry score_limit_250_40724a;
  CampaignFollowupLimitApplyEntry apply_limit_500_43f6cd;
  CampaignFollowupLimitApplyEntry apply_limit_250_43f70e;
  CampaignFollowupClampedAddEntry add_clamped_40dbed;
  CampaignFollowupTitleActionEntry title_action_42f699;
  CampaignFollowupRecordByteEntry record_byte_18_409600;
  CampaignFollowupStateBandEntry state_band_40c6ea;
  CampaignFollowupInsertEntry insert_40d79c;
  std::uint8_t* flag_4b2c10;
  std::uint32_t* object_4b2c0c;
};

CampaignTransitionFollowupDependencies&
campaign_transition_followup_dependencies() noexcept;
void reset_campaign_transition_followup_dependencies() noexcept;

CampaignTransitionRequestDependencies&
campaign_transition_request_dependencies() noexcept;
void reset_campaign_transition_request_dependencies() noexcept;

// Native function 0x0040D79C. Scan at most 200 three-byte request slots at
// receiver + 0x13. Insert the three bytes at the first 0xFF slot and return its
// index; when no slot is free, present the overflow title and unit-detail dialog
// using the original class and selection bytes. A 0xFF primary selector bypasses
// all writes and dialogs.
std::uint8_t __fastcall insert_campaign_transition_request_40d79c(
    void* receiver, void* unused_edx, std::uint8_t class_index,
    std::uint8_t selection_x, std::uint8_t selection_y) noexcept;

// Native function 0x004347FF. Select one of three transition resource cases,
// run the matching text/event sequence, query the chosen action, and either
// grow the action record while applying both score caps or report the branch
// failure before restoring the common final text.
void __cdecl run_campaign_transition_followup_4347ff() noexcept;

// Native function 0x00434D33. Present the unit-table explanation and, after a
// successful query, insert every active record into the fixed draw table using
// its nested state band before restoring the common completion text.
void __cdecl run_campaign_transition_unit_table_434d33() noexcept;

}  // namespace caocao::native
