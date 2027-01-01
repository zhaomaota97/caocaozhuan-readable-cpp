#include <caocao/native/campaign_transition_first_page.hpp>

#include <caocao/native/action_unit_facing_update.hpp>
#include <caocao/native/action_restore_sequence.hpp>
#include <caocao/native/campaign_transition_event.hpp>
#include <caocao/native/campaign_transition_tiles.hpp>
#include <caocao/native/campaign_transition_state.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/simple_dialog_forwarders.hpp>
#include <caocao/native/timing_wait.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTransitionReceiver = 0x004B5DF0U;
constexpr std::uintptr_t kMapReceiver = 0x004B4250U;

constexpr std::uintptr_t kTextLine01 = 0x0048CC98U;
constexpr std::uintptr_t kTextLine02 = 0x0048CCB4U;
constexpr std::uintptr_t kTextLine03 = 0x0048CCC8U;
constexpr std::uintptr_t kTextLine04 = 0x0048CD08U;
constexpr std::uintptr_t kTextLine05 = 0x0048CD40U;
constexpr std::uintptr_t kTextLine06 = 0x0048CD58U;
constexpr std::uintptr_t kTextLine07 = 0x0048CD88U;
constexpr std::uintptr_t kTextLine08 = 0x0048CDB8U;
constexpr std::uintptr_t kTextLine09 = 0x0048CDECU;
constexpr std::uintptr_t kTextLine10 = 0x0048CE24U;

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

const CampaignTransitionFirstPageDependencies kDefaultDependencies = {
    &default_initialize_pair,
    &default_restore,
    &mark_campaign_transition_tile,
    &clear_campaign_transition_tile,
    &default_select,
    &set_timing_deadline_default_set_deadline,
    &wait_for_timing,
    &reset_forwarded_object,
    &default_event,
    &refresh_map_state,
    nullptr,
    nullptr,
};

CampaignTransitionFirstPageDependencies dependencies = kDefaultDependencies;

void bind_state(CampaignTransitionFirstPageDependencies& hooks) noexcept {
  if (hooks.coordinate_render_campaign_transition_fourth_page == nullptr) {
    hooks.coordinate_render_campaign_transition_fourth_page =
        &campaign_transition_coordinate();
  }
  if (hooks.object_campaign_transition_first_page_dependencies == nullptr) {
    hooks.object_campaign_transition_first_page_dependencies =
        &campaign_transition_object_main_slot_1();
  }
}

void restore(std::uintptr_t text, std::uint32_t mode) noexcept {
  (void)dependencies.restore(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      text, mode);
}

void select(std::uint32_t state) noexcept {
  dependencies.select_campaign_transition_first_page_dependencies(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      0x9DU, 0xFFFF, static_cast<std::uint8_t>(state), 0U, 1U, 1U);
}

}  // namespace

CampaignTransitionFirstPageDependencies&
campaign_transition_first_page_dependencies() noexcept {
  return dependencies;
}

void reset_campaign_transition_first_page_dependencies() noexcept {
  campaign_transition_coordinate() = 0U;
  campaign_transition_object_main_slot_1() = 0U;
  dependencies = kDefaultDependencies;
}

void __cdecl render_campaign_transition_first_page() noexcept {
  auto& hooks = campaign_transition_first_page_dependencies();
  bind_state(hooks);
  std::uint8_t pair[4]{};
  (void)hooks.initialize_pair(pair, nullptr);

  restore(kTextLine01, 0x9DU);
  restore(kTextLine02, 0x9DU);

  std::uint16_t coordinate = *hooks.coordinate_render_campaign_transition_fourth_page;
  coordinate = static_cast<std::uint16_t>(
      (coordinate & 0xFF00U) |
      static_cast<std::uint8_t>(static_cast<std::uint8_t>(coordinate) + 1U));
  *hooks.coordinate_render_campaign_transition_fourth_page = coordinate;
  hooks.mark_tile(coordinate);
  select(1U);

  restore(kTextLine03, 0x9DU);
  select(2U);
  restore(kTextLine04, 0x9DU);
  restore(kTextLine05, 0x9DU);

  for (std::uint32_t index = 0U; index < 6U; ++index) {
    hooks.clear_tile(coordinate);
    coordinate = static_cast<std::uint16_t>(
        (coordinate & 0x00FFU) |
        (static_cast<std::uint16_t>(
             static_cast<std::uint8_t>(coordinate >> 8U) + 1U) << 8U));
    *hooks.coordinate_render_campaign_transition_fourth_page = coordinate;
    hooks.mark_tile(coordinate);
    hooks.set_deadline(
        timing_deadline_object(), nullptr, 4U);
    hooks.wait_animate_action_unit_frames();
  }

  hooks.reset_campaign_transition_first_page(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(*hooks.object_campaign_transition_first_page_dependencies)),
      nullptr);
  restore(kTextLine06, 0x9DU);
  hooks.event(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      0x9DU, 1U, 1U, 1U);
  restore(kTextLine07, 0x9DU);
  hooks.event(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      0x9DU, 2U, 1U, 1U);
  restore(kTextLine08, 0x9DU);
  hooks.event(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      0x9DU, 0U, 1U, 1U);
  restore(kTextLine09, 0x9DU);
  hooks.refresh_map_action_unit_card_draw_dependencies(
      reinterpret_cast<void*>(kMapReceiver), nullptr);
  hooks.clear_tile(coordinate);
  restore(kTextLine10, 0x9DU);
}

}  // namespace caocao::native
