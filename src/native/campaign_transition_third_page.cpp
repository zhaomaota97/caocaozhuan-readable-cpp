#include <caocao/native/campaign_transition_third_page.hpp>

#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_restore_sequence.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/action_range_propagation.hpp>
#include <caocao/native/action_unit_facing_update.hpp>
#include <caocao/native/campaign_transition_action_restore.hpp>
#include <caocao/native/campaign_transition_event.hpp>
#include <caocao/native/campaign_transition_tiles.hpp>
#include <caocao/native/campaign_transition_state.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_outline.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/settings_window_position.hpp>
#include <caocao/native/simple_dialog_forwarders.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/timing_wait.hpp>

#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTransitionReceiver = 0x004B5DF0U;
constexpr std::uintptr_t kMapReceiver = 0x004B4250U;
constexpr std::uintptr_t kMapState = 0x004B3D08U;
constexpr std::uintptr_t kDialogReceiver = 0x004B5E98U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;

constexpr std::uintptr_t kTextLine01 = 0x0048D17CU;
constexpr std::uintptr_t kTextLine02 = 0x0048D1CCU;
constexpr std::uintptr_t kTextLine03 = 0x0048D1F8U;
constexpr std::uintptr_t kTextLine04 = 0x0048D210U;
constexpr std::uintptr_t kTextLine05 = 0x0048D258U;
constexpr std::uintptr_t kTextLine06 = 0x0048D298U;
constexpr std::uintptr_t kTextLine07 = 0x0048D2C0U;
constexpr std::uintptr_t kTextLine08 = 0x0048D2E4U;
constexpr std::uintptr_t kTextLine09 = 0x0048D310U;
constexpr std::uintptr_t kTextLine10 = 0x0048D34CU;
constexpr std::uintptr_t kTextLine11 = 0x0048D374U;
constexpr std::uintptr_t kTextLine12 = 0x0048D39CU;
constexpr std::uintptr_t kTextLine13 = 0x0048D3D0U;
constexpr std::uintptr_t kTextLine14 = 0x0048D3F8U;
constexpr std::uintptr_t kTextLine15 = 0x0048D414U;
constexpr std::uintptr_t kTextLine16 = 0x0048D448U;
constexpr std::uintptr_t kTextLine17 = 0x0048D48CU;

std::uintptr_t __fastcall default_initialize_pair(
    void* pair, void*) noexcept {
  return pointer_self(pair);
}

std::uint32_t __fastcall default_restore(
    void*, void*, std::uintptr_t text, std::uint32_t mode) noexcept {
  apply_restored_unit_action(
      reinterpret_cast<const std::uint8_t*>(text), mode);
  return 0U;
}

std::int32_t __fastcall default_action_restore(
    void* receiver, void*, std::uint32_t action, std::uint32_t x,
    std::uint32_t y, std::uint32_t target) noexcept {
  return restore_campaign_transition_action_unit(
      receiver, nullptr, action, x, y, target);
}

void __fastcall default_select(
    void* receiver, void*, std::uint32_t action, std::int32_t target,
    std::uint8_t state, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  update_action_unit_facing(
      receiver, nullptr, action, target, state, first, second, third);
}

void __fastcall default_event(
    void*, void*, std::uint32_t action, std::uint32_t value,
    std::uint32_t first, std::uint32_t second) noexcept {
  play_campaign_transition_action_event(action, value, first, second);
}

void __fastcall default_sound(
    void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(state), sound, restart);
}

std::uint8_t __fastcall default_score(
    const void* record, void*) noexcept {
  return action_record_adjusted_score(
      static_cast<const std::uint32_t*>(record));
}

const std::uint8_t* __fastcall default_coordinates(
    const void* record, void*) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      pointer_offset_default_coordinates(record));
}

void* __fastcall default_copy_coordinates(
    void* pair, void*, const std::uint8_t* source) noexcept {
  return copy_record_prefix(static_cast<std::uint8_t*>(pair), source);
}

std::uint8_t __fastcall default_render(
    void* record, void*, const std::uint8_t* coordinates, std::uint32_t score,
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::int32_t variant) noexcept {
  return propagate_action_range(
      record, nullptr, coordinates, score, first,
      static_cast<std::uint8_t>(second), static_cast<std::uint8_t>(third),
      variant);
}

void __fastcall default_store(
    void* object, void*, std::uint32_t value) noexcept {
  store_u32_default_store_slot_3(object, value);
}

std::uint8_t __fastcall default_variant(
    const void* record, void*) noexcept {
  return action_record_variant(
      static_cast<const std::uint32_t*>(record), nullptr);
}

void __fastcall default_outline(
    void* map, void*, std::uint32_t packed_coordinate,
    std::uint32_t pattern, std::uint32_t include_center) noexcept {
  set_map_outline(
      static_cast<MapOutlineState*>(map), nullptr, packed_coordinate,
      pattern, include_center);
}

void __fastcall default_set_map_mode(
    void* map, void*, std::uint32_t mode) noexcept {
  store_u32_default_set_map_mode(map, mode);
}

void __fastcall default_dispatch_pair(
    void* object, void*, const std::uint8_t* pair,
    std::uint32_t first, std::uint32_t second) noexcept {
  dispatch_byte_pair(object, nullptr, pair, first, second);
}

void __fastcall default_initialize_map(
    void* state, void*) noexcept {
  initialize_map_render(state, nullptr);
}

void __fastcall default_initialize_dialog(
    void* dialog, void*, std::uint32_t x, std::uint32_t y) noexcept {
  reset_settings_mode_controls(dialog, nullptr, x, y);
}

void __fastcall default_store_dialog_38(
    void* dialog, void*, std::uint32_t value) noexcept {
  store_u32_default_store_dialog_38(dialog, value);
}

void __fastcall default_store_dialog_40(
    void* dialog, void*, std::uint32_t value) noexcept {
  store_u32_default_store_dialog_40(dialog, value);
}

std::uint32_t __cdecl default_finalize_dialog() noexcept {
  return open_fixed_dialog();
}

const CampaignTransitionThirdPageDependencies kDefaultDependencies = {
    &default_initialize_pair,
    &default_restore,
    &mark_campaign_transition_tile,
    &clear_campaign_transition_tile,
    &default_action_restore,
    &default_select,
    &set_timing_deadline_default_set_deadline,
    &wait_for_timing,
    &default_event,
    &default_sound,
    &default_score,
    &default_coordinates,
    &default_copy_coordinates,
    &default_render,
    &default_store,
    &default_variant,
    &default_outline,
    &refresh_map_state,
    &refresh_map_region_default_refresh_map,
    &default_set_map_mode,
    &default_dispatch_pair,
    &default_initialize_map,
    &default_initialize_dialog,
    &default_store_dialog_38,
    &default_store_dialog_40,
    &default_finalize_dialog,
    nullptr,
    nullptr,
    nullptr,
};

CampaignTransitionThirdPageDependencies dependencies = kDefaultDependencies;

void bind_state(CampaignTransitionThirdPageDependencies& hooks) noexcept {
  if (hooks.coordinate_render_campaign_transition_fourth_page == nullptr) {
    hooks.coordinate_render_campaign_transition_fourth_page =
        &campaign_transition_coordinate();
  }
  if (hooks.object_campaign_transition_first_page_dependencies == nullptr) {
    hooks.object_campaign_transition_first_page_dependencies =
        &campaign_transition_object_main_slot_1();
  }
  if (hooks.record == nullptr) hooks.record = &campaign_transition_record();
}

void restore(std::uintptr_t text) noexcept {
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "campaign-third restore-begin text=%08lx\n",
                 static_cast<unsigned long>(text));
    std::fflush(stderr);
  }
  (void)dependencies.restore(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      text, 0x9DU);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "campaign-third restore-end text=%08lx\n",
                 static_cast<unsigned long>(text));
    std::fflush(stderr);
  }
}

void select(std::uint32_t state) noexcept {
  dependencies.select_campaign_transition_first_page_dependencies(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      0x9DU, 0xFFFF, static_cast<std::uint8_t>(state), 0U, 1U, 1U);
}

void show_event(std::uint32_t value) noexcept {
  dependencies.event(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      0x9DU, value, 1U, 1U);
}

void trace_stage(const char* stage) noexcept {
  if (!readable_runtime_trace_enabled()) return;
  std::fprintf(stderr, "campaign-third stage=%s\n", stage);
  std::fflush(stderr);
}

std::uint32_t packed_coordinate_at(
    const std::uint8_t* coordinates) noexcept {
  return static_cast<std::uint32_t>(coordinates[0]) |
      (static_cast<std::uint32_t>(coordinates[1]) << 8U);
}

void render_action_record(
    CampaignTransitionThirdPageDependencies& hooks,
    void* object,
    void* map) noexcept {
  const auto score = hooks.score_campaign_transition_second_page_dependencies(object, nullptr);
  const auto* object_coordinates = hooks.coordinates_render_campaign_transition_second_page(object, nullptr);
  (void)hooks.render_campaign_transition_second_page_dependencies(
      object, nullptr, object_coordinates, score, 0U, 0xFFU, 0xFFU, 1);
  hooks.set_map_mode(map, nullptr, 1U);
  const auto variant = hooks.variant(object, nullptr);
  object_coordinates = hooks.coordinates_render_campaign_transition_second_page(object, nullptr);
  hooks.outline(
      map, nullptr, packed_coordinate_at(object_coordinates), variant, 0U);
}

}  // namespace

CampaignTransitionThirdPageDependencies&
campaign_transition_third_page_dependencies() noexcept {
  return dependencies;
}

void reset_campaign_transition_third_page_dependencies() noexcept {
  campaign_transition_coordinate() = 0U;
  campaign_transition_object_main_slot_1() = 0U;
  campaign_transition_record() = 0U;
  dependencies = kDefaultDependencies;
}

void __cdecl render_campaign_transition_third_page() noexcept {
  auto& hooks = campaign_transition_third_page_dependencies();
  bind_state(hooks);
  auto* const map = reinterpret_cast<void*>(kMapReceiver);
  std::uint8_t pair[2]{};
  (void)hooks.initialize_pair(pair, nullptr);

  const auto* const record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(*hooks.record));
  const auto* record_coordinates = hooks.coordinates_render_campaign_transition_second_page(record, nullptr);
  (void)hooks.copy_coordinates(pair, nullptr, record_coordinates);
  (void)hooks.action_restore(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      0x9DU, static_cast<std::uint32_t>(pair[0]) - 1U,
      static_cast<std::uint32_t>(pair[1]), 0xFFFFU);
  select(2U);
  restore(kTextLine01);
  hooks.mark_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
  hooks.set_deadline(
      timing_deadline_object(), nullptr, 4U);
  hooks.wait_animate_action_unit_frames();

  hooks.clear_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
  std::uint16_t coordinate = *hooks.coordinate_render_campaign_transition_fourth_page;
  coordinate = static_cast<std::uint16_t>(
      (coordinate & 0xFF00U) |
      static_cast<std::uint8_t>(static_cast<std::uint8_t>(coordinate) + 1U));
  *hooks.coordinate_render_campaign_transition_fourth_page = coordinate;
  hooks.mark_tile(*hooks.coordinate_render_campaign_transition_fourth_page);

  select(1U);
  restore(kTextLine02);
  hooks.sound_render_campaign_transition_third_page(
      reinterpret_cast<void*>(kSoundState), nullptr, 0, 1);

  auto object = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(*hooks.object_campaign_transition_first_page_dependencies));
  render_action_record(hooks, object, map);
  hooks.refresh_state(map, nullptr);
  hooks.refresh_region(map, nullptr);

  restore(kTextLine03);
  select(2U);
  restore(kTextLine04);
  show_event(1U);
  restore(kTextLine05);
  show_event(0U);
  restore(kTextLine06);

  for (std::uint32_t index = 0U; index < 6U; ++index) {
    hooks.clear_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
    coordinate = *hooks.coordinate_render_campaign_transition_fourth_page;
    coordinate = static_cast<std::uint16_t>(
        (coordinate & 0x00FFU) |
        (static_cast<std::uint16_t>(
             static_cast<std::uint8_t>(coordinate >> 8U) - 1U) << 8U));
    *hooks.coordinate_render_campaign_transition_fourth_page = coordinate;
    hooks.mark_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
    hooks.set_deadline(
        timing_deadline_object(), nullptr, 4U);
    hooks.wait_animate_action_unit_frames();
  }

  restore(kTextLine07);
  hooks.set_map_mode(map, nullptr, 0U);
  record_coordinates = hooks.coordinates_render_campaign_transition_second_page(object, nullptr);
  hooks.outline(
      map, nullptr, packed_coordinate_at(record_coordinates), 0xFFU, 0U);
  hooks.refresh_region(map, nullptr);

  record_coordinates = hooks.coordinates_render_campaign_transition_second_page(object, nullptr);
  (void)hooks.copy_coordinates(pair, nullptr, record_coordinates);
  coordinate = *hooks.coordinate_render_campaign_transition_fourth_page;
  (void)hooks.action_restore(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr, 0U,
      static_cast<std::uint32_t>(coordinate & 0x00FFU),
      static_cast<std::uint32_t>(coordinate >> 8U), 0xFFFFU);
  select(1U);
  restore(kTextLine08);
  hooks.sound_render_campaign_transition_third_page(
      reinterpret_cast<void*>(kSoundState), nullptr, 1, 1);
  hooks.dispatch_pair(object, nullptr, pair, 0U, 0U);
  hooks.refresh_region(map, nullptr);
  hooks.initialize_map_campaign_transition_third_page_dependencies(
      reinterpret_cast<void*>(kMapState), nullptr);

  select(2U);
  restore(kTextLine09);
  hooks.clear_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
  (void)hooks.copy_coordinates(
      hooks.coordinate_render_campaign_transition_fourth_page, nullptr, pair);
  restore(kTextLine10);
  hooks.mark_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
  restore(kTextLine11);
  hooks.sound_render_campaign_transition_third_page(
      reinterpret_cast<void*>(kSoundState), nullptr, 0, 1);

  render_action_record(hooks, object, map);
  hooks.refresh_region(map, nullptr);
  restore(kTextLine12);
  show_event(1U);
  restore(kTextLine13);
  trace_stage("line13-sound-begin");
  hooks.sound_render_campaign_transition_third_page(
      reinterpret_cast<void*>(kSoundState), nullptr, 0, 1);
  trace_stage("line13-sound-end");
  trace_stage("line13-mode-begin");
  hooks.set_map_mode(map, nullptr, 0U);
  trace_stage("line13-mode-end");
  record_coordinates = hooks.coordinates_render_campaign_transition_second_page(object, nullptr);
  hooks.outline(
      map, nullptr, packed_coordinate_at(record_coordinates), 0xFFU, 0U);
  trace_stage("line13-outline-end");
  hooks.clear_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
  trace_stage("line13-clear-end");
  hooks.refresh_region(map, nullptr);
  trace_stage("line13-refresh-end");

  coordinate = *hooks.coordinate_render_campaign_transition_fourth_page;
  trace_stage("line13-dialog-init-begin");
  hooks.initialize_dialog(
      reinterpret_cast<void*>(kDialogReceiver), nullptr,
      static_cast<std::uint32_t>(coordinate & 0x00FFU),
      static_cast<std::uint32_t>(coordinate >> 8U));
  trace_stage("line13-dialog-init-end");
  hooks.store_dialog_campaign_transition_third_page_dependencies_slot_1(
      reinterpret_cast<void*>(kDialogReceiver), nullptr, 1U);
  hooks.store_dialog_campaign_transition_third_page_dependencies_slot_2(
      reinterpret_cast<void*>(kDialogReceiver), nullptr, 1U);
  trace_stage("line13-dialog-finalize-begin");
  (void)hooks.finalize_dialog();
  trace_stage("line13-dialog-finalize-end");
  hooks.mark_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
  trace_stage("line13-mark-end");

  show_event(0U);
  restore(kTextLine14);
  show_event(2U);
  restore(kTextLine15);
  show_event(1U);
  restore(kTextLine16);
  hooks.clear_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
  show_event(0U);
  restore(kTextLine17);
}

}  // namespace caocao::native
