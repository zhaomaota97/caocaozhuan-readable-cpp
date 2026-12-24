#pragma once

#include <cstdint>

namespace caocao::native {

using BattleUnitResourceExtentEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using BattleUnitResourceLoadEntry = std::uint32_t(__cdecl*)(
    const char* path, std::int32_t index, void* output) noexcept;
using BattleUnitSourceLookupEntry = void*(__cdecl*)(
    std::uint32_t index) noexcept;
using BattleUnitRecordInitializeEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t identity,
    std::uint32_t packed_flags, std::uint32_t x,
    std::uint32_t y) noexcept;
using BattleUnitConfigurationEntry = bool(__cdecl*)(
    std::uint32_t identity) noexcept;
using BattleUnitActionLoadEntry = void(__cdecl*)(
    void* source_rows, std::int32_t index,
    std::int32_t variant) noexcept;
using BattleUnitGrowthEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t mode,
    std::uint32_t growth_count) noexcept;
using BattleUnitGrowthRequestEntry = std::uint32_t(__fastcall*)(
    void* controller, void* unused_edx, std::uint32_t selector,
    std::uint32_t index, std::uint32_t requested) noexcept;
using BattleUnitScoreEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using BattleUnitScoreCapEntry = void(__fastcall*)(
    std::uint32_t* record, void* unused_edx,
    std::uint32_t limit) noexcept;
using BattleUnitCommitEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t selector, std::uint32_t configuration_identity,
    std::uint32_t x, std::uint32_t y) noexcept;

struct BattleUnitRecordBuildDependencies {
  BattleUnitResourceExtentEntry resource_extent;
  BattleUnitResourceLoadEntry load_resource;
  BattleUnitSourceLookupEntry lookup_source;
  BattleUnitRecordInitializeEntry initialize_record;
  BattleUnitConfigurationEntry configuration_is_clear;
  BattleUnitActionLoadEntry load_action;
  BattleUnitGrowthEntry update_growth;
  BattleUnitGrowthRequestEntry apply_growth;
  BattleUnitScoreEntry score_limit_500;
  BattleUnitScoreEntry score_limit_250;
  BattleUnitScoreCapEntry apply_score_cap_500;
  BattleUnitScoreCapEntry apply_score_cap_250;
  BattleUnitCommitEntry commit_selection;
};

BattleUnitRecordBuildDependencies&
battle_unit_record_build_dependencies() noexcept;
void reset_battle_unit_record_build_dependencies() noexcept;

// Load the DATA.E5 progress extent, then scan all 0x73 staged unit sources.
// Ordinary units occupy the forward battle slots, friendly flag-two units use
// the 0x0F sequence, and every remaining active unit uses the 0x23 sequence.
// Nonordinary units load their action record before initialization; configured
// friendlies and all remaining units additionally apply growth, three growth
// requests and the class-five/class-six score caps. Every nonordinary unit ends
// through the selection-commit routine before its byte slot is advanced.
void __fastcall build_battle_unit_records(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
