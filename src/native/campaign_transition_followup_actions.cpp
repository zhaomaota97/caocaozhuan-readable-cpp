#include <caocao/native/campaign_transition_followup_actions.hpp>

#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_restore_sequence.hpp>
#include <caocao/native/action_value_display.hpp>
#include <caocao/native/action_unit_facing_update.hpp>
#include <caocao/native/campaign_transition_event.hpp>
#include <caocao/native/campaign_transition_state.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/dialog_action_query.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/unit_detail_dialog.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTransitionReceiver = 0x004B5DF0U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr std::uintptr_t kDrawTable = 0x004B0770U;
constexpr std::uintptr_t kActionRecord = 0x004A1B68U;
constexpr std::uintptr_t kScanRecordBase = 0x004A1140U;
constexpr std::uint32_t kScanRecordStride = 0x19U;
constexpr std::size_t kRequestOffset = 0x13U;
constexpr std::size_t kRequestStride = 3U;
constexpr std::size_t kRequestCapacity = 200U;
constexpr std::size_t kDialogStorageSize = 0x6c0U;

void* __fastcall default_initialize_transition_object(void* object) noexcept {
  return initialize_text_window_object(object);
}

void __fastcall default_destroy_transition_object(void* object) noexcept {
  destroy_text_window_object(object);
}

std::uint32_t __cdecl default_transition_title_action(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept {
  return execute_title_menu_action(mode, arguments);
}

void __fastcall default_transition_detail_dialog(
    void* dialog, void* unused_edx, std::uint32_t class_index,
    std::uint32_t selection_x, std::uint32_t selection_y) noexcept {
  initialize_unit_detail_dialog(
      dialog, unused_edx, class_index, selection_x, selection_y);
}

constexpr CampaignTransitionRequestDependencies kDefaultRequestDependencies = {
    &default_initialize_transition_object,
    &default_destroy_transition_object,
    &default_transition_title_action,
    &default_transition_detail_dialog,
};

CampaignTransitionRequestDependencies request_dependencies =
    kDefaultRequestDependencies;

std::uint32_t __fastcall default_restore(void*, void*,
    std::uintptr_t text, std::uint32_t mode) noexcept {
  apply_restored_unit_action(
      reinterpret_cast<const std::uint8_t*>(text), mode);
  return 0U;
}

void __fastcall default_event(void*, void*, std::uint32_t action,
    std::uint32_t value, std::uint32_t first,
    std::uint32_t second) noexcept {
  play_campaign_transition_action_event(action, value, first, second);
}

void __fastcall default_selection(void* receiver, void*, std::uint32_t action,
    std::int32_t target, std::uint8_t state, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  update_action_unit_facing(
      receiver, nullptr, action, target, state, first, second, third);
}

std::uint32_t __cdecl default_query(const void* text,
    std::int32_t mode) noexcept {
  return query_dialog_action(
      static_cast<const std::uint16_t*>(text), mode);
}

void __fastcall default_sound(void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(state), sound, restart);
}

void __fastcall default_deadline(void* object, void*,
    std::int32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(
      object, nullptr, static_cast<std::uint32_t>(amount));
}

std::uint8_t __fastcall default_grow_action(void* record, void*,
    std::uint8_t amount, std::int32_t rebuild) noexcept {
  return add_action_progress(record, nullptr, amount, rebuild);
}

std::uint8_t __fastcall default_record_byte(const void* record,
    void*) noexcept {
  return record_byte_18(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_state_band(const void* record,
    void*) noexcept {
  return nested_state_band(record);
}

std::uint8_t __fastcall default_insert(void* table, void*,
    std::uint8_t index, std::uint8_t value, std::uint8_t extra) noexcept {
  return insert_campaign_transition_request(
      table, nullptr, index, value, extra);
}

const CampaignTransitionFollowupDependencies kDefaultDependencies = {
    &default_restore,
    &default_event,
    &default_selection,
    &default_query,
    &default_sound,
    &default_deadline,
    &wait_for_timing,
    &default_grow_action,
    &action_score_limit_500,
    &action_score_limit_250,
    &action_record_apply_score_cap_500,
    &action_record_apply_score_cap,
    &add_to_clamped_value,
    &execute_title_menu_action,
    &default_record_byte,
    &default_state_band,
    &default_insert,
    nullptr,
    nullptr,
};

CampaignTransitionFollowupDependencies dependencies = kDefaultDependencies;

void bind_state(CampaignTransitionFollowupDependencies& hooks) noexcept {
  if (hooks.flag_run_campaign_transition_followup == nullptr) {
    hooks.flag_run_campaign_transition_followup = &campaign_transition_flag();
  }
  if (hooks.object_campaign_transition_first_page_dependencies == nullptr) {
    hooks.object_campaign_transition_first_page_dependencies =
        &campaign_transition_object_main_slot_1();
  }
}

void restore(std::uintptr_t text, std::uint32_t mode = 0x9DU) noexcept {
  (void)dependencies.restore(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr, text,
      mode);
}

void show_event(std::uint32_t value) noexcept {
  dependencies.event(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr, 0x9DU,
      value, 1U, 1U);
}

void select(std::uint8_t state) noexcept {
  dependencies.selection_campaign_transition_followup_dependencies(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr, 0x9DU,
      0xFFFF, state, 0U, 1U, 1U);
}

std::uint8_t query(std::uintptr_t text) noexcept {
  return static_cast<std::uint8_t>(dependencies.query_campaign_transition_followup_dependencies(
      reinterpret_cast<const void*>(text), 0));
}

void play_sound(std::int32_t sound) noexcept {
  dependencies.sound_render_campaign_transition_third_page(
      reinterpret_cast<void*>(kSoundState), nullptr, sound, 1);
}

void wait_ticks(std::int32_t ticks) noexcept {
  dependencies.set_deadline(
      reinterpret_cast<void*>(kTimingState), nullptr, ticks);
  dependencies.wait_animate_action_unit_frames();
}

void grow_action(std::uint8_t amount) noexcept {
  (void)dependencies.grow_action(
      reinterpret_cast<void*>(kActionRecord), nullptr, amount, 1);
}

void apply_score_limits() noexcept {
  bind_state(dependencies);
  auto* const object = reinterpret_cast<std::uint32_t*>(
      static_cast<std::uintptr_t>(*dependencies.object_campaign_transition_first_page_dependencies));
  const auto* const record = reinterpret_cast<const void*>(kActionRecord);
  dependencies.apply_limit_500(
      object, nullptr, dependencies.score_limit_500(record, nullptr));
  dependencies.apply_limit_250(
      object, nullptr, dependencies.score_limit_250(record, nullptr));
}

void complete_action(std::uint8_t amount) noexcept {
  grow_action(amount);
  apply_score_limits();
  dependencies.event(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr, 0U, 0U,
      1U, 1U);
}

std::uint32_t invoke_title(
    CampaignFollowupTitleActionEntry action, std::uint32_t mode,
    std::uintptr_t format) noexcept {
  const std::array<std::uint32_t, 1> arguments = {
      static_cast<std::uint32_t>(format),
  };
  return action(mode, arguments.data());
}

void show_failure(std::uintptr_t first, std::uintptr_t second,
    std::int32_t sound, std::uint32_t amount,
    std::uintptr_t title_arguments) noexcept {
  restore(first, 0U);
  restore(second);
  play_sound(sound);
  dependencies.add_clamped(
      reinterpret_cast<void*>(kDrawTable), amount);
  (void)invoke_title(dependencies.title_action, 2U, title_arguments);
}

void run_first_branch() noexcept {
  restore(0x0048D964U);
  show_event(1U);
  restore(0x0048D990U);
  show_event(0U);
  restore(0x0048D9B8U);
  if (query(0x0048D9E0U) != 0U) {
    show_failure(0x0048DA34U, 0x0048DA60U, 10, 2000U, 0x0048DA88U);
    return;
  }
  restore(0x0048DA00U, 0U);
  restore(0x0048DA1CU);
  show_event(5U);
  play_sound(0x27);
  wait_ticks(10);
  show_event(0U);
  complete_action(1U);
}

void run_second_branch() noexcept {
  restore(0x0048DA9CU);
  show_event(1U);
  restore(0x0048DAD4U);
  show_event(0U);
  restore(0x0048DAFCU);
  if (query(0x0048DB24U) != 0U) {
    show_failure(0x0048DB78U, 0x0048DBA4U, 10, 4000U, 0x0048DBCCU);
    return;
  }
  restore(0x0048DB44U, 0U);
  restore(0x0048DB60U);
  show_event(5U);
  play_sound(0x27);
  wait_ticks(10);
  show_event(0U);
  complete_action(2U);
}

void run_third_branch() noexcept {
  restore(0x0048DBE0U);
  show_event(1U);
  restore(0x0048DC1CU);
  show_event(0U);
  restore(0x0048DC40U);
  const auto result = query(0x0048DC74U);
  if (result <= 1U) {
    restore(0x0048DCA4U, 0U);
    restore(0x0048DCC0U);
    show_event(5U);
    play_sound(0x27);
    wait_ticks(10);
    show_event(0U);
    complete_action(static_cast<std::uint8_t>(result == 0U ? 6U : 3U));
  } else if (result == 2U) {
    show_failure(0x0048DCD8U, 0x0048DD04U, 10, 10000U, 0x0048DD2CU);
  }
}

}  // namespace

CampaignTransitionFollowupDependencies&
campaign_transition_followup_dependencies() noexcept {
  return dependencies;
}

CampaignTransitionRequestDependencies&
campaign_transition_request_dependencies() noexcept {
  return request_dependencies;
}

void reset_campaign_transition_followup_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void reset_campaign_transition_request_dependencies() noexcept {
  request_dependencies = kDefaultRequestDependencies;
}

std::uint8_t __fastcall insert_campaign_transition_request(
    void* receiver, void* unused_edx, std::uint8_t class_index,
    std::uint8_t selection_x, std::uint8_t selection_y) noexcept {
  alignas(16) std::array<std::uint8_t, kDialogStorageSize> dialog_storage;
  auto& hooks = request_dependencies;
  (void)hooks.initialize_object_campaign_transition_request_dependencies(dialog_storage.data());

  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  std::uint8_t index = 0U;
  for (;;) {
    if (index >= kRequestCapacity) {
      if (class_index != 0xffU) {
        (void)invoke_title(
            hooks.title_action, 0U, static_cast<std::uintptr_t>(0x0048B288U));
        hooks.initialize_detail(
            dialog_storage.data(), unused_edx, class_index, selection_x,
            selection_y);
      }
      break;
    }

    auto* const slot = bytes + kRequestOffset +
        static_cast<std::size_t>(index) * kRequestStride;
    if (*slot == 0xffU) {
      if (class_index != 0xffU) {
        slot[0] = class_index;
        slot[1] = selection_x;
        slot[2] = selection_y;
      }
      break;
    }
    ++index;
  }

  hooks.destroy_object_campaign_transition_request_dependencies(dialog_storage.data());
  return index;
}

void __cdecl run_campaign_transition_followup() noexcept {
  bind_state(dependencies);
  switch (*dependencies.flag_run_campaign_transition_followup) {
    case 1U: run_first_branch(); break;
    case 2U: run_second_branch(); break;
    default:
      if (*dependencies.flag_run_campaign_transition_followup > 2U) run_third_branch();
      break;
  }
  restore(0x0048DD40U);
}

void __cdecl run_campaign_transition_unit_table() noexcept {
  select(0U);
  restore(0x0048DD74U);
  select(2U);
  restore(0x0048DDACU);
  show_event(2U);
  restore(0x0048DDDCU);
  show_event(1U);
  restore(0x0048DE14U);
  show_event(0U);
  restore(0x0048DE30U);

  if (query(0x0048DE60U) != 0U) {
    show_failure(0x0048DEE0U, 0x0048DF0CU, 10, 30000U, 0x0048DF34U);
    return;
  }

  restore(0x0048DE80U, 0U);
  restore(0x0048DE94U);
  show_event(5U);
  play_sound(0x27);
  wait_ticks(0x14);
  show_event(0U);

  for (std::uint8_t index = 0U; index < 0x68U; ++index) {
    const auto* const record = reinterpret_cast<const void*>(
        kScanRecordBase +
        static_cast<std::uint32_t>(index) * kScanRecordStride);
    if (dependencies.record_byte_18(record, nullptr) == 0U) continue;
    const auto band = dependencies.state_band(record, nullptr);
    (void)dependencies.insert(
        reinterpret_cast<void*>(kDrawTable), nullptr, index,
        static_cast<std::uint8_t>(band == 2U ? 0xFFU : 3U), 0U);
  }

  play_sound(0x0E);
  (void)invoke_title(
      dependencies.title_action, 2U, static_cast<std::uintptr_t>(0x0048DECCU));
}

}  // namespace caocao::native
