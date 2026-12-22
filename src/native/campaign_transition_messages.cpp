#include <caocao/native/campaign_transition_messages.hpp>

#include <caocao/native/action_restore_sequence.hpp>
#include <caocao/native/campaign_transition_state.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTransitionReceiver4b5df0 = 0x004B5DF0U;
constexpr std::uintptr_t kText48c994 = 0x0048C994U;
constexpr std::uintptr_t kText48c9ac = 0x0048C9ACU;
constexpr std::uintptr_t kText48c9c4 = 0x0048C9C4U;
constexpr std::uintptr_t kText48c9dc = 0x0048C9DCU;
constexpr std::uintptr_t kText48ca10 = 0x0048CA10U;
constexpr std::uintptr_t kText48ca48 = 0x0048CA48U;
constexpr std::uintptr_t kText48ca98 = 0x0048CA98U;
constexpr std::uintptr_t kText48cac4 = 0x0048CAC4U;
constexpr std::uintptr_t kText48cafc = 0x0048CAFCU;
constexpr std::uintptr_t kText48cb50 = 0x0048CB50U;
constexpr std::uintptr_t kText48cb70 = 0x0048CB70U;
constexpr std::uintptr_t kText48cb94 = 0x0048CB94U;
constexpr std::uintptr_t kText48cbe0 = 0x0048CBE0U;

std::uint32_t __fastcall default_restore(
    void*, void*, std::uintptr_t text, std::uint32_t mode) noexcept {
  apply_restored_unit_action(
      reinterpret_cast<const std::uint8_t*>(text), mode);
  return 0U;
}

std::uint32_t __cdecl default_query(
    const void* text, std::int32_t mode) noexcept {
  using RawEntry = std::uint32_t(__cdecl*)(
      const void*, std::int32_t);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0042DE12U))(text, mode);
}

void __fastcall default_selection(
    void*, void*, std::uint32_t action, std::int32_t target,
    std::uint8_t state, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  using RawEntry = void(__fastcall*)(
      void*, void*, std::uint32_t, std::int32_t, std::uint8_t,
      std::uint32_t, std::uint32_t, std::uint32_t);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00457428U))(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      action, target, state, first, second, third);
}

const CampaignTransitionMessageDependencies kDefaultDependencies = {
    &default_restore,
    &default_query,
    &default_selection,
    &campaign_transition_flag(),
};

CampaignTransitionMessageDependencies dependencies = kDefaultDependencies;

void restore(std::uintptr_t text, std::uint32_t mode) noexcept {
  (void)campaign_transition_message_dependencies().restore(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      text, mode);
}

std::uint8_t query_low_byte(std::uintptr_t text) noexcept {
  return static_cast<std::uint8_t>(
      campaign_transition_message_dependencies().query_campaign_transition_followup_dependencies(
          reinterpret_cast<const void*>(text), 0));
}

}  // namespace

CampaignTransitionMessageDependencies&
campaign_transition_message_dependencies() noexcept {
  return dependencies;
}

void reset_campaign_transition_message_dependencies() noexcept {
  campaign_transition_flag() = 0U;
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl query_campaign_transition() noexcept {
  restore(kText48c994, 0x9DU);
  return query_low_byte(kText48c9ac) == 0U ? 1U : 0U;
}

std::uint32_t __cdecl prepare_campaign_transition() noexcept {
  auto& hooks = campaign_transition_message_dependencies();
  restore(kText48c9c4, 0x9DU);
  hooks.select_campaign_transition_first_page_dependencies(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      0U, 0x9D, 0xFFU, 0U, 1U, 1U);
  restore(kText48c9dc, 0U);

  if (*hooks.flag_run_campaign_transition_followup == 0U) {
    restore(kText48ca10, 0x9DU);
    restore(kText48ca48, 0x9DU);
  } else {
    restore(kText48ca98, 0x9DU);
    restore(kText48cac4, 0x9DU);
    restore(kText48cafc, 0x9DU);
  }

  if (query_low_byte(kText48cb50) == 0U) {
    restore(kText48cb70, 0U);
    return 1U;
  }
  restore(kText48cb94, 0U);
  restore(kText48cbe0, 0x9DU);
  return 0U;
}

}  // namespace caocao::native
