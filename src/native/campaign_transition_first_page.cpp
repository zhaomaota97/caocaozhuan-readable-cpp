#include <caocao/native/campaign_transition_first_page.hpp>

#include <caocao/native/campaign_transition_tiles.hpp>
#include <caocao/native/campaign_transition_state.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/simple_dialog_forwarders.hpp>
#include <caocao/native/timing_wait.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTransitionReceiver4b5df0 = 0x004B5DF0U;
constexpr std::uintptr_t kMapReceiver4b4250 = 0x004B4250U;

constexpr std::uintptr_t kText48cc98 = 0x0048CC98U;
constexpr std::uintptr_t kText48ccb4 = 0x0048CCB4U;
constexpr std::uintptr_t kText48ccc8 = 0x0048CCC8U;
constexpr std::uintptr_t kText48cd08 = 0x0048CD08U;
constexpr std::uintptr_t kText48cd40 = 0x0048CD40U;
constexpr std::uintptr_t kText48cd58 = 0x0048CD58U;
constexpr std::uintptr_t kText48cd88 = 0x0048CD88U;
constexpr std::uintptr_t kText48cdb8 = 0x0048CDB8U;
constexpr std::uintptr_t kText48cdec = 0x0048CDECU;
constexpr std::uintptr_t kText48ce24 = 0x0048CE24U;

std::uintptr_t __fastcall default_initialize_pair(
    void* pair, void*) noexcept {
  return pointer_self_45f710(pair);
}

std::uint32_t __fastcall default_restore(
    void*, void*, std::uintptr_t text, std::uint32_t mode) noexcept {
  using RestoreEntry = std::uint32_t(__fastcall*)(
      void*, void*, std::uintptr_t, std::uint32_t);
  return reinterpret_cast<RestoreEntry>(
      static_cast<std::uintptr_t>(0x0045965DU))(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      text, mode);
}

void __fastcall default_select(
    void*, void*, std::uint32_t action, std::int32_t target,
    std::uint8_t state, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  using SelectionEntry = void(__fastcall*)(
      void*, void*, std::uint32_t, std::int32_t, std::uint8_t,
      std::uint32_t, std::uint32_t, std::uint32_t);
  reinterpret_cast<SelectionEntry>(
      static_cast<std::uintptr_t>(0x00457428U))(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      action, target, state, first, second, third);
}

void __fastcall default_event(
    void*, void*, std::uint32_t action, std::uint32_t value,
    std::uint32_t first, std::uint32_t second) noexcept {
  using EventEntry = void(__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t,
      std::uint32_t, std::uint32_t);
  reinterpret_cast<EventEntry>(static_cast<std::uintptr_t>(0x0045778FU))(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      action, value, first, second);
}

const CampaignTransitionFirstPageDependencies kDefaultDependencies = {
    &default_initialize_pair,
    &default_restore,
    &mark_campaign_transition_tile_433726,
    &clear_campaign_transition_tile_43378d,
    &default_select,
    &set_timing_deadline_403340,
    &wait_for_timing_42c4e0,
    &reset_forwarded_object_44049e,
    &default_event,
    &refresh_map_state_453e32,
    &campaign_transition_coordinate_4b2c18(),
    &campaign_transition_object_4b2c0c(),
};

CampaignTransitionFirstPageDependencies dependencies = kDefaultDependencies;

void restore(std::uintptr_t text, std::uint32_t mode) noexcept {
  (void)dependencies.restore_45965d(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      text, mode);
}

void select(std::uint32_t state) noexcept {
  dependencies.select_457428(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      0x9DU, 0xFFFF, static_cast<std::uint8_t>(state), 0U, 1U, 1U);
}

}  // namespace

CampaignTransitionFirstPageDependencies&
campaign_transition_first_page_dependencies() noexcept {
  return dependencies;
}

void reset_campaign_transition_first_page_dependencies() noexcept {
  campaign_transition_coordinate_4b2c18() = 0U;
  campaign_transition_object_4b2c0c() = 0U;
  dependencies = kDefaultDependencies;
}

void __cdecl render_campaign_transition_first_page_43353c() noexcept {
  auto& hooks = campaign_transition_first_page_dependencies();
  std::uint8_t pair[4]{};
  (void)hooks.initialize_pair_45f710(pair, nullptr);

  restore(kText48cc98, 0x9DU);
  restore(kText48ccb4, 0x9DU);

  std::uint16_t coordinate = *hooks.coordinate_4b2c18;
  coordinate = static_cast<std::uint16_t>(
      (coordinate & 0xFF00U) |
      static_cast<std::uint8_t>(static_cast<std::uint8_t>(coordinate) + 1U));
  *hooks.coordinate_4b2c18 = coordinate;
  hooks.mark_tile_433726(coordinate);
  select(1U);

  restore(kText48ccc8, 0x9DU);
  select(2U);
  restore(kText48cd08, 0x9DU);
  restore(kText48cd40, 0x9DU);

  for (std::uint32_t index = 0U; index < 6U; ++index) {
    hooks.clear_tile_43378d(coordinate);
    coordinate = static_cast<std::uint16_t>(
        (coordinate & 0x00FFU) |
        (static_cast<std::uint16_t>(
             static_cast<std::uint8_t>(coordinate >> 8U) + 1U) << 8U));
    *hooks.coordinate_4b2c18 = coordinate;
    hooks.mark_tile_433726(coordinate);
    hooks.set_deadline_403340(
        timing_deadline_object_4b1b18(), nullptr, 4U);
    hooks.wait_42c4e0();
  }

  hooks.reset_44049e(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(*hooks.object_4b2c0c)),
      nullptr);
  restore(kText48cd58, 0x9DU);
  hooks.event_45778f(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      0x9DU, 1U, 1U, 1U);
  restore(kText48cd88, 0x9DU);
  hooks.event_45778f(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      0x9DU, 2U, 1U, 1U);
  restore(kText48cdb8, 0x9DU);
  hooks.event_45778f(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      0x9DU, 0U, 1U, 1U);
  restore(kText48cdec, 0x9DU);
  hooks.refresh_map_453e32(
      reinterpret_cast<void*>(kMapReceiver4b4250), nullptr);
  hooks.clear_tile_43378d(coordinate);
  restore(kText48ce24, 0x9DU);
}

}  // namespace caocao::native
