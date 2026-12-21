#include <caocao/native/campaign_transition_second_page.hpp>

#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/campaign_transition_tiles.hpp>
#include <caocao/native/campaign_transition_state.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_outline.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/simple_dialog_forwarders.hpp>
#include <caocao/native/timing_wait.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTransitionReceiver4b5df0 = 0x004B5DF0U;
constexpr std::uintptr_t kMapReceiver4b4250 = 0x004B4250U;
constexpr std::uintptr_t kSoundState4b69b0 = 0x004B69B0U;

constexpr std::uintptr_t kText48ce3c = 0x0048CE3CU;
constexpr std::uintptr_t kText48ce58 = 0x0048CE58U;
constexpr std::uintptr_t kText48ce7c = 0x0048CE7CU;
constexpr std::uintptr_t kText48cea8 = 0x0048CEA8U;
constexpr std::uintptr_t kText48cedc = 0x0048CEDCU;
constexpr std::uintptr_t kText48cf24 = 0x0048CF24U;
constexpr std::uintptr_t kText48cf58 = 0x0048CF58U;
constexpr std::uintptr_t kText48cf78 = 0x0048CF78U;
constexpr std::uintptr_t kText48cfc0 = 0x0048CFC0U;
constexpr std::uintptr_t kText48cff0 = 0x0048CFF0U;
constexpr std::uintptr_t kText48d030 = 0x0048D030U;
constexpr std::uintptr_t kText48d050 = 0x0048D050U;
constexpr std::uintptr_t kText48d09c = 0x0048D09CU;
constexpr std::uintptr_t kText48d0d0 = 0x0048D0D0U;
constexpr std::uintptr_t kText48d10c = 0x0048D10CU;
constexpr std::uintptr_t kText48d158 = 0x0048D158U;

std::uintptr_t __fastcall default_initialize_pair(
    void* pair, void*) noexcept {
  return pointer_self_45f710(pair);
}

std::uint32_t __fastcall default_restore(
    void*, void*, std::uintptr_t text, std::uint32_t mode) noexcept {
  using Entry = std::uint32_t (__fastcall*)(
      void*, void*, std::uintptr_t, std::uint32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0045965DU))(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      text, mode);
}

std::int32_t __fastcall default_action_restore(
    void*, void*, std::uint32_t action, std::uint32_t x,
    std::uint32_t y, std::uint32_t target) noexcept {
  using Entry = std::int32_t (__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
      std::uint32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00459487U))(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      action, x, y, target);
}

void __fastcall default_select(
    void*, void*, std::uint32_t action, std::int32_t target,
    std::uint8_t state, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  using Entry = void (__fastcall*)(
      void*, void*, std::uint32_t, std::int32_t, std::uint8_t,
      std::uint32_t, std::uint32_t, std::uint32_t);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00457428U))(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      action, target, state, first, second, third);
}

void __fastcall default_event(
    void*, void*, std::uint32_t action, std::uint32_t value,
    std::uint32_t first, std::uint32_t second) noexcept {
  using Entry = void (__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
      std::uint32_t);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0045778FU))(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      action, value, first, second);
}

void __fastcall default_sound(
    void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset_47467a(
      static_cast<DirectSoundState*>(state), sound, restart);
}

std::uint8_t __fastcall default_score(
    const void* record, void*) noexcept {
  return action_record_adjusted_score_43f74f(
      static_cast<const std::uint32_t*>(record));
}

const std::uint8_t* __fastcall default_coordinates(
    const void* record, void*) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      pointer_offset_403360(record));
}

void* __fastcall default_copy_coordinates(
    void* pair, void*, const std::uint8_t* source) noexcept {
  return copy_record_prefix(static_cast<std::uint8_t*>(pair), source);
}

std::uint8_t __fastcall default_render(
    void* record, void*, const std::uint8_t* coordinates, std::uint32_t score,
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::int32_t variant) noexcept {
  using Entry = std::uint8_t (__fastcall*)(
      void*, void*, const std::uint8_t*, std::uint32_t, std::uint32_t,
      std::uint32_t, std::uint32_t, std::int32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00438308U))(
      record, nullptr, coordinates, score, first, second, third, variant);
}

void __fastcall default_store(
    void* object, void*, std::uint32_t value) noexcept {
  store_u32_4350f0(object, value);
}

std::uint8_t __fastcall default_variant(
    const void* record, void*) noexcept {
  return action_record_variant_43f8be(
      static_cast<const std::uint32_t*>(record), nullptr);
}

void __fastcall default_outline(
    void* map, void*, std::uint32_t packed_coordinate,
    std::uint32_t pattern, std::uint32_t include_center) noexcept {
  set_map_outline_4539dc(
      static_cast<MapOutlineState*>(map), nullptr, packed_coordinate,
      pattern, include_center);
}

const CampaignTransitionSecondPageDependencies kDefaultDependencies = {
    &default_initialize_pair,
    &default_restore,
    &mark_campaign_transition_tile_433726,
    &clear_campaign_transition_tile_43378d,
    &default_action_restore,
    &default_select,
    &set_timing_deadline_403340,
    &wait_for_timing_42c4e0,
    &reset_forwarded_object_44049e,
    &default_event,
    &default_sound,
    &default_score,
    &default_coordinates,
    &default_copy_coordinates,
    &default_render,
    &default_store,
    &default_variant,
    &default_outline,
    &refresh_map_state_453e32,
    &refresh_map_region_453b13,
    &campaign_transition_coordinate_4b2c18(),
    &campaign_transition_object_4b2c04(),
    &campaign_transition_record_4b2c14(),
};

CampaignTransitionSecondPageDependencies dependencies = kDefaultDependencies;

void restore(std::uintptr_t text) noexcept {
  (void)dependencies.restore_45965d(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      text, 0x9DU);
}

void select(std::uint32_t state) noexcept {
  dependencies.select_457428(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      0x9DU, 0xFFFF, static_cast<std::uint8_t>(state), 0U, 1U, 1U);
}

void show_event(std::uint32_t value) noexcept {
  dependencies.event_45778f(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      0x9DU, value, 1U, 1U);
}

std::uint32_t packed_coordinate_at(
    const std::uint8_t* coordinates) noexcept {
  return static_cast<std::uint32_t>(coordinates[0]) |
      (static_cast<std::uint32_t>(coordinates[1]) << 8U);
}

}  // namespace

CampaignTransitionSecondPageDependencies&
campaign_transition_second_page_dependencies() noexcept {
  return dependencies;
}

void reset_campaign_transition_second_page_dependencies() noexcept {
  campaign_transition_coordinate_4b2c18() = 0U;
  campaign_transition_object_4b2c04() = 0U;
  campaign_transition_record_4b2c14() = 0U;
  dependencies = kDefaultDependencies;
}

void __cdecl render_campaign_transition_second_page_4337f4() noexcept {
  auto& hooks = campaign_transition_second_page_dependencies();
  std::uint8_t pair[2]{};
  (void)hooks.initialize_pair_45f710(pair, nullptr);

  restore(kText48ce3c);
  hooks.mark_tile_433726(*hooks.coordinate_4b2c18);

  const auto* const record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(*hooks.record_4b2c14));
  const auto* const record_coordinates =
      hooks.coordinates_403360(record, nullptr);
  (void)hooks.copy_coordinates_4065a0(
      pair, nullptr, record_coordinates);

  (void)hooks.action_restore_459487(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      0x9DU, static_cast<std::uint32_t>(pair[0]) + 1U,
      static_cast<std::uint32_t>(pair[1]), 0xFFFFU);
  select(3U);

  restore(kText48ce58);
  hooks.set_deadline_403340(
      timing_deadline_object_4b1b18(), nullptr, 4U);
  hooks.wait_42c4e0();

  hooks.clear_tile_43378d(*hooks.coordinate_4b2c18);
  std::uint16_t coordinate = *hooks.coordinate_4b2c18;
  coordinate = static_cast<std::uint16_t>(
      (coordinate & 0xFF00U) |
      static_cast<std::uint8_t>(static_cast<std::uint8_t>(coordinate) - 1U));
  *hooks.coordinate_4b2c18 = coordinate;
  hooks.mark_tile_433726(*hooks.coordinate_4b2c18);

  hooks.reset_44049e(
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(*hooks.object_4b2c04)),
      nullptr);

  restore(kText48ce7c);
  select(2U);
  restore(kText48cea8);
  restore(kText48cedc);
  show_event(2U);
  restore(kText48cf24);
  show_event(0U);
  restore(kText48cf58);
  show_event(5U);
  restore(kText48cf78);
  select(3U);
  restore(kText48cfc0);

  hooks.sound_47467a(
      reinterpret_cast<void*>(kSoundState4b69b0), nullptr, 0, 1);

  auto object = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(*hooks.object_4b2c04));
  auto* map = reinterpret_cast<void*>(kMapReceiver4b4250);
  const auto score = hooks.score_43f74f(object, nullptr);
  const auto* object_coordinates = hooks.coordinates_403360(object, nullptr);
  (void)hooks.render_438308(
      object, nullptr, object_coordinates, score, 0U, 0xFFU, 0xFFU, 1);
  hooks.store_4350f0(map, nullptr, 1U);
  const auto variant = hooks.variant_43f8be(object, nullptr);
  object_coordinates = hooks.coordinates_403360(object, nullptr);
  hooks.outline_4539dc(
      map, nullptr, packed_coordinate_at(object_coordinates), variant, 0U);
  hooks.refresh_state_453e32(map, nullptr);
  hooks.refresh_region_453b13(map, nullptr);

  select(2U);
  restore(kText48cff0);
  show_event(6U);
  restore(kText48d030);
  show_event(0U);
  restore(kText48d050);
  restore(kText48d09c);

  hooks.sound_47467a(
      reinterpret_cast<void*>(kSoundState4b69b0), nullptr, 2, 1);
  hooks.store_4350f0(map, nullptr, 0U);
  object = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(*hooks.object_4b2c04));
  object_coordinates = hooks.coordinates_403360(object, nullptr);
  hooks.outline_4539dc(
      map, nullptr, packed_coordinate_at(object_coordinates), 0xFFU, 0U);
  hooks.refresh_region_453b13(map, nullptr);

  show_event(1U);
  restore(kText48d0d0);
  show_event(2U);
  restore(kText48d10c);
  hooks.clear_tile_43378d(*hooks.coordinate_4b2c18);
  show_event(0U);
  restore(kText48d158);
}

}  // namespace caocao::native
