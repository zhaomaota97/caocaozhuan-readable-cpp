#include <caocao/native/campaign_transition_messages.hpp>

#include <caocao/native/action_restore_sequence.hpp>
#include <caocao/native/campaign_transition_state.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTransitionReceiver = 0x004B5DF0U;
constexpr std::uintptr_t kTextLine01 = 0x0048C994U;
constexpr std::uintptr_t kTextLine02 = 0x0048C9ACU;
constexpr std::uintptr_t kTextLine03 = 0x0048C9C4U;
constexpr std::uintptr_t kTextLine04 = 0x0048C9DCU;
constexpr std::uintptr_t kTextLine05 = 0x0048CA10U;
constexpr std::uintptr_t kTextLine06 = 0x0048CA48U;
constexpr std::uintptr_t kTextLine07 = 0x0048CA98U;
constexpr std::uintptr_t kTextLine08 = 0x0048CAC4U;
constexpr std::uintptr_t kTextLine09 = 0x0048CAFCU;
constexpr std::uintptr_t kTextLine10 = 0x0048CB50U;
constexpr std::uintptr_t kTextLine11 = 0x0048CB70U;
constexpr std::uintptr_t kTextLine12 = 0x0048CB94U;
constexpr std::uintptr_t kTextLine13 = 0x0048CBE0U;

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
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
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
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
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
  restore(kTextLine01, 0x9DU);
  return query_low_byte(kTextLine02) == 0U ? 1U : 0U;
}

std::uint32_t __cdecl prepare_campaign_transition() noexcept {
  auto& hooks = campaign_transition_message_dependencies();
  restore(kTextLine03, 0x9DU);
  hooks.select_campaign_transition_first_page_dependencies(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      0U, 0x9D, 0xFFU, 0U, 1U, 1U);
  restore(kTextLine04, 0U);

  if (*hooks.flag_run_campaign_transition_followup == 0U) {
    restore(kTextLine05, 0x9DU);
    restore(kTextLine06, 0x9DU);
  } else {
    restore(kTextLine07, 0x9DU);
    restore(kTextLine08, 0x9DU);
    restore(kTextLine09, 0x9DU);
  }

  if (query_low_byte(kTextLine10) == 0U) {
    restore(kTextLine11, 0U);
    return 1U;
  }
  restore(kTextLine12, 0U);
  restore(kTextLine13, 0x9DU);
  return 0U;
}

}  // namespace caocao::native
