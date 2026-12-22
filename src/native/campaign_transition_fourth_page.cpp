#include <caocao/native/campaign_transition_fourth_page.hpp>

#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/campaign_transition_tiles.hpp>
#include <caocao/native/campaign_transition_state.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_unit_hover.hpp>
#include <caocao/native/simple_dialog_forwarders.hpp>
#include <caocao/native/timing_wait.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTransitionReceiver = 0x004B5DF0U;
constexpr std::uintptr_t kMapReceiver = 0x004B4250U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;

constexpr std::uintptr_t kTextLine01 = 0x0048D4A8U;
constexpr std::uintptr_t kTextLine02 = 0x0048D4C0U;
constexpr std::uintptr_t kTextLine03 = 0x0048D4DCU;
constexpr std::uintptr_t kTextLine04 = 0x0048D524U;
constexpr std::uintptr_t kTextLine05 = 0x0048D554U;
constexpr std::uintptr_t kTextLine06 = 0x0048D584U;
constexpr std::uintptr_t kTextLine07 = 0x0048D5A0U;
constexpr std::uintptr_t kTextLine08 = 0x0048D5D0U;
constexpr std::uintptr_t kTextLine09 = 0x0048D614U;
constexpr std::uintptr_t kTextLine10 = 0x0048D64CU;
constexpr std::uintptr_t kTextLine11 = 0x0048D67CU;
constexpr std::uintptr_t kTextLine12 = 0x0048D6A8U;
constexpr std::uintptr_t kTextLine13 = 0x0048D6DCU;
constexpr std::uintptr_t kTextLine14 = 0x0048D720U;
constexpr std::uintptr_t kTextLine15 = 0x0048D748U;
constexpr std::uintptr_t kTextLine16 = 0x0048D774U;
constexpr std::uintptr_t kTextLine17 = 0x0048D794U;
constexpr std::uintptr_t kTextLine18 = 0x0048D7C8U;
constexpr std::uintptr_t kTextLine19 = 0x0048D7FCU;
constexpr std::uintptr_t kTextLine20 = 0x0048D83CU;
constexpr std::uintptr_t kTextLine21 = 0x0048D858U;
constexpr std::uintptr_t kTextLine22 = 0x0048D888U;
constexpr std::uintptr_t kTextLine23 = 0x0048D8B4U;
constexpr std::uintptr_t kTextLine24 = 0x0048D8E4U;
constexpr std::uintptr_t kTextLine25 = 0x0048D91CU;

std::uintptr_t __fastcall default_initialize_pair(
    void* pair, void*) noexcept {
  return pointer_self(pair);
}

std::uint32_t __fastcall default_restore(
    void*, void*, std::uintptr_t text, std::uint32_t mode) noexcept {
  using Entry = std::uint32_t (__fastcall*)(
      void*, void*, std::uintptr_t, std::uint32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0045965DU))(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      text, mode);
}

void __fastcall default_event(
    void*, void*, std::uint32_t action, std::uint32_t value,
    std::uint32_t first, std::uint32_t second) noexcept {
  using Entry = void (__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
      std::uint32_t);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0045778FU))(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      action, value, first, second);
}

void __fastcall default_select(
    void*, void*, std::uint32_t action, std::int32_t target,
    std::uint8_t state, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  using Entry = void (__fastcall*)(
      void*, void*, std::uint32_t, std::int32_t, std::uint8_t,
      std::uint32_t, std::uint32_t, std::uint32_t);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00457428U))(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      action, target, state, first, second, third);
}

void __fastcall default_sound(
    void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(state), sound, restart);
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

std::int32_t __fastcall default_action_restore(
    void*, void*, std::uint32_t action, std::uint32_t x,
    std::uint32_t y, std::uint32_t target) noexcept {
  using Entry = std::int32_t (__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
      std::uint32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00459487U))(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      action, x, y, target);
}

const CampaignTransitionFourthPageDependencies kDefaultDependencies = {
    &default_initialize_pair,
    &mark_campaign_transition_tile,
    &clear_campaign_transition_tile,
    &default_event,
    &default_restore,
    &default_select,
    &set_timing_deadline_default_set_deadline,
    &wait_for_timing,
    &default_sound,
    &render_map_unit_hover,
    &refresh_map_state,
    &refresh_map_region_default_refresh_map,
    &default_coordinates,
    &default_copy_coordinates,
    &default_action_restore,
    &reset_forwarded_object,
    &campaign_transition_coordinate(),
    &campaign_transition_object_main_slot_2(),
    &campaign_transition_record(),
};

CampaignTransitionFourthPageDependencies dependencies = kDefaultDependencies;

void restore(std::uintptr_t text) noexcept {
  (void)dependencies.restore(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      text, 0x9DU);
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

}  // namespace

CampaignTransitionFourthPageDependencies&
campaign_transition_fourth_page_dependencies() noexcept {
  return dependencies;
}

void reset_campaign_transition_fourth_page_dependencies() noexcept {
  campaign_transition_coordinate() = 0U;
  campaign_transition_object_main_slot_2() = 0U;
  campaign_transition_record() = 0U;
  dependencies = kDefaultDependencies;
}

void __cdecl render_campaign_transition_fourth_page() noexcept {
  auto& hooks = campaign_transition_fourth_page_dependencies();
  auto* const map = reinterpret_cast<void*>(kMapReceiver);
  std::uint8_t pair[2]{};
  (void)hooks.initialize_pair(pair, nullptr);

  hooks.mark_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
  show_event(0U);
  restore(kTextLine01);
  select(1U);
  select(2U);
  select(3U);
  restore(kTextLine02);
  select(2U);
  restore(kTextLine03);
  show_event(1U);
  restore(kTextLine04);
  show_event(0U);
  restore(kTextLine05);
  restore(kTextLine06);

  for (std::uint32_t index = 0U; index < 2U; ++index) {
    hooks.clear_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
    std::uint16_t coordinate = *hooks.coordinate_render_campaign_transition_fourth_page;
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

  hooks.clear_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
  std::uint16_t coordinate = *hooks.coordinate_render_campaign_transition_fourth_page;
  coordinate = static_cast<std::uint16_t>(
      (coordinate & 0xFF00U) |
      static_cast<std::uint8_t>(static_cast<std::uint8_t>(coordinate) + 1U));
  *hooks.coordinate_render_campaign_transition_fourth_page = coordinate;
  hooks.mark_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
  select(1U);
  restore(kTextLine07);
  hooks.sound_render_campaign_transition_third_page(
      reinterpret_cast<void*>(kSoundState), nullptr, 0, 1);
  hooks.clear_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
  hooks.hover(
      map, nullptr, reinterpret_cast<const std::uint8_t*>(
          hooks.coordinate_render_campaign_transition_fourth_page), 0);
  hooks.mark_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
  select(2U);
  restore(kTextLine08);
  show_event(5U);
  restore(kTextLine09);
  show_event(0U);
  restore(kTextLine10);
  show_event(2U);
  restore(kTextLine11);
  show_event(0U);
  restore(kTextLine12);
  show_event(1U);
  restore(kTextLine13);
  show_event(0U);
  restore(kTextLine14);
  hooks.sound_render_campaign_transition_third_page(
      reinterpret_cast<void*>(kSoundState), nullptr, 1, 1);
  hooks.refresh_state(map, nullptr);
  hooks.refresh_region(map, nullptr);

  auto object = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(*hooks.object_render_campaign_transition_second_page));
  const auto* const record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(*hooks.record));
  const auto* record_coordinates = hooks.coordinates_render_campaign_transition_second_page(record, nullptr);
  (void)hooks.copy_coordinates(pair, nullptr, record_coordinates);
  (void)hooks.action_restore(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      0x9DU, static_cast<std::uint32_t>(
          static_cast<std::uint8_t>(pair[0] + 1U)),
      static_cast<std::uint32_t>(pair[1]), 0xFFFFU);
  select(2U);
  restore(kTextLine15);
  select(3U);
  restore(kTextLine16);

  for (std::uint32_t index = 0U; index < 2U; ++index) {
    hooks.clear_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
    coordinate = *hooks.coordinate_render_campaign_transition_fourth_page;
    coordinate = static_cast<std::uint16_t>(
        (coordinate & 0xFF00U) |
        static_cast<std::uint8_t>(static_cast<std::uint8_t>(coordinate) - 1U));
    *hooks.coordinate_render_campaign_transition_fourth_page = coordinate;
    hooks.mark_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
    hooks.set_deadline(
        timing_deadline_object(), nullptr, 4U);
    hooks.wait_animate_action_unit_frames();
  }

  for (std::uint32_t index = 0U; index < 2U; ++index) {
    hooks.clear_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
    coordinate = *hooks.coordinate_render_campaign_transition_fourth_page;
    coordinate = static_cast<std::uint16_t>(
        (coordinate & 0x00FFU) |
        (static_cast<std::uint16_t>(
             static_cast<std::uint8_t>(coordinate >> 8U) + 1U) << 8U));
    *hooks.coordinate_render_campaign_transition_fourth_page = coordinate;
    hooks.mark_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
    hooks.set_deadline(
        timing_deadline_object(), nullptr, 4U);
    hooks.wait_animate_action_unit_frames();
  }

  hooks.reset_campaign_transition_first_page(object, nullptr);
  select(2U);
  restore(kTextLine17);
  show_event(5U);
  restore(kTextLine18);
  show_event(0U);
  restore(kTextLine19);
  hooks.refresh_state(map, nullptr);
  hooks.clear_tile(*hooks.coordinate_render_campaign_transition_fourth_page);
  restore(kTextLine20);
  select(0U);
  restore(kTextLine21);
  select(2U);
  restore(kTextLine22);
  show_event(2U);
  restore(kTextLine23);
  show_event(1U);
  restore(kTextLine24);
  show_event(0U);
  restore(kTextLine25);
}

}  // namespace caocao::native
