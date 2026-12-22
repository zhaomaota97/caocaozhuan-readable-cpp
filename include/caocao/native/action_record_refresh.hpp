#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRecordResetEntry = void(__fastcall*)(void* receiver,
                                                  void* unused_edx) noexcept;
using ActionRecordSelectEntry = void*(__fastcall*)(void* receiver,
                                                    void* unused_edx,
                                                    std::int32_t index) noexcept;
using ActionRecordApplyEntry = void(__fastcall*)(void* receiver,
                                                  void* unused_edx,
                                                  void* record) noexcept;
using ActionRecordFieldReader =
    std::uint32_t (__fastcall*)(const void* object, void* unused_edx) noexcept;
using ActionRecordConditionEvaluator = std::uint32_t (__fastcall*)(
    const void* controller, void* unused_edx, std::uint32_t action) noexcept;
using ActionRecordPanelNotifier =
    void (__fastcall*)(void* receiver, void* unused_edx) noexcept;
using ActionRecordRecordResolver = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;
using ActionRecordEligibilityCheck = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;

struct ActionRecordSelectionRefreshDependencies {
  ActionRecordResetEntry reset_selection_state;
  ActionRecordSelectEntry resolve_selected_record;
  ActionRecordApplyEntry apply_selected_record;
};

struct ActionRecordConditionDependencies {
  ActionRecordFieldReader controller_field_reader;
  ActionRecordConditionEvaluator condition_value_evaluator;
  ActionRecordPanelNotifier panel_change_notifier;
  ActionRecordRecordResolver selected_record_resolver;
  ActionRecordEligibilityCheck selection_eligibility_check;
  ActionRecordFieldReader action_cost_reader;
  ActionRecordFieldReader available_value_reader;
};

ActionRecordSelectionRefreshDependencies&
action_record_refresh_dependencies() noexcept;
void reset_action_record_refresh_dependencies() noexcept;

ActionRecordConditionDependencies&
action_record_condition_dependencies() noexcept;
void reset_action_record_condition_dependencies() noexcept;

// Re-resolve the selected action record and apply its authoritative value.
// Negative indices are ignored without invoking any dependency.
void __fastcall refresh_selected_action_record(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;

// Refresh every available action slot's cached condition value, then notify the
// action panel that its displayed values changed.
void __fastcall refresh_action_record_condition_values(
    void* receiver, void* unused_edx) noexcept;

// Report whether a selectable action row costs no more than the currently
// available action value. Negative and ineligible rows are not affordable.
std::uint32_t __fastcall action_record_is_affordable(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;

}  // namespace caocao::native
