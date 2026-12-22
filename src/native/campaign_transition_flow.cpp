#include <caocao/native/campaign_transition_flow.hpp>

#include <caocao/native/action_restore_sequence.hpp>
#include <caocao/native/campaign_transition_first_page.hpp>
#include <caocao/native/campaign_transition_initialization.hpp>
#include <caocao/native/campaign_transition_messages.hpp>
#include <caocao/native/campaign_transition_followup_actions.hpp>
#include <caocao/native/campaign_transition_fourth_page.hpp>
#include <caocao/native/campaign_transition_second_page.hpp>
#include <caocao/native/campaign_transition_state.hpp>
#include <caocao/native/campaign_transition_third_page.hpp>
#include <caocao/native/small_forwarder_variants.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTransitionReceiver4b5df0 = 0x004B5DF0U;
constexpr std::uintptr_t kClosingText48c970 = 0x0048C970U;

void __cdecl default_initialize() noexcept {
  initialize_campaign_transition();
}
void __cdecl default_first_page() noexcept {
  render_campaign_transition_first_page();
}
void __cdecl default_second_page() noexcept {
  render_campaign_transition_second_page();
}
void __cdecl default_third_page() noexcept {
  render_campaign_transition_third_page();
}
void __cdecl default_fourth_page() noexcept {
  render_campaign_transition_fourth_page();
}
void __cdecl default_finish_common() noexcept {
  (void)load_fixed_text_pairs();
}
void __cdecl default_conditional_campaign_transition_flow_slot_1() noexcept {
  run_campaign_transition_followup();
}
void __cdecl default_conditional_campaign_transition_flow_slot_2() noexcept {
  run_campaign_transition_unit_table();
}

std::uint32_t __fastcall default_restore(
    void*, void*, std::uintptr_t text, std::uint32_t mode) noexcept {
  apply_restored_unit_action(
      reinterpret_cast<const std::uint8_t*>(text), mode);
  return 0U;
}

const CampaignTransitionFlowDependencies kDefaultDependencies = {
    &default_initialize,
    &prepare_campaign_transition,
    &default_first_page,
    &query_campaign_transition,
    &default_second_page,
    &default_third_page,
    &default_fourth_page,
    &default_finish_common,
    &default_conditional_campaign_transition_flow_slot_1,
    &default_conditional_campaign_transition_flow_slot_2,
    &default_restore,
    &campaign_transition_flag(),
    &campaign_transition_value(),
};

CampaignTransitionFlowDependencies dependencies = kDefaultDependencies;

}  // namespace

CampaignTransitionFlowDependencies&
campaign_transition_flow_dependencies() noexcept {
  return dependencies;
}

void reset_campaign_transition_flow_dependencies() noexcept {
  campaign_transition_flag() = 0U;
  campaign_transition_value() = 0U;
  dependencies = kDefaultDependencies;
}

void __cdecl render_campaign_transition_flow() noexcept {
  auto& hooks = campaign_transition_flow_dependencies();
  hooks.initialize_campaign_transition_flow_dependencies();

  if (hooks.prepare_campaign_transition_flow_dependencies() != 0U) {
    hooks.render_first_page();
    if (hooks.query_render_campaign_transition_flow() != 0U) {
      hooks.render_second_page();
      if (hooks.query_render_campaign_transition_flow() != 0U) {
        hooks.render_third_page();
        if (hooks.query_render_campaign_transition_flow() != 0U) {
          hooks.render_fourth_page();
        }
      }
    }
    hooks.finish_common();
  }

  if (*hooks.flag_run_campaign_transition_followup != 0U) {
    hooks.conditional_campaign_transition_flow_dependencies_slot_1();
  }
  if (*hooks.value_campaign_transition_flow_dependencies != 0U) {
    hooks.conditional_campaign_transition_flow_dependencies_slot_2();
  }

  (void)hooks.restore(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      kClosingText48c970, 0x9DU);
}

}  // namespace caocao::native
