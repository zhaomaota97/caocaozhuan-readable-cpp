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
  initialize_campaign_transition_434f84();
}
void __cdecl default_first_page() noexcept {
  render_campaign_transition_first_page_43353c();
}
void __cdecl default_second_page() noexcept {
  render_campaign_transition_second_page_4337f4();
}
void __cdecl default_third_page() noexcept {
  render_campaign_transition_third_page_433bc8();
}
void __cdecl default_fourth_page() noexcept {
  render_campaign_transition_fourth_page_43419f();
}
void __cdecl default_finish_common() noexcept {
  (void)load_fixed_text_pairs_433512();
}
void __cdecl default_conditional_4347ff() noexcept {
  run_campaign_transition_followup_4347ff();
}
void __cdecl default_conditional_434d33() noexcept {
  run_campaign_transition_unit_table_434d33();
}

std::uint32_t __fastcall default_restore(
    void*, void*, std::uintptr_t text, std::uint32_t mode) noexcept {
  apply_restored_unit_action_45965d(
      reinterpret_cast<const std::uint8_t*>(text), mode);
  return 0U;
}

const CampaignTransitionFlowDependencies kDefaultDependencies = {
    &default_initialize,
    &prepare_campaign_transition_433404,
    &default_first_page,
    &query_campaign_transition_4333d2,
    &default_second_page,
    &default_third_page,
    &default_fourth_page,
    &default_finish_common,
    &default_conditional_4347ff,
    &default_conditional_434d33,
    &default_restore,
    &campaign_transition_flag_4b2c10(),
    &campaign_transition_value_4b2c08(),
};

CampaignTransitionFlowDependencies dependencies = kDefaultDependencies;

}  // namespace

CampaignTransitionFlowDependencies&
campaign_transition_flow_dependencies() noexcept {
  return dependencies;
}

void reset_campaign_transition_flow_dependencies() noexcept {
  campaign_transition_flag_4b2c10() = 0U;
  campaign_transition_value_4b2c08() = 0U;
  dependencies = kDefaultDependencies;
}

void __cdecl render_campaign_transition_flow_433359() noexcept {
  auto& hooks = campaign_transition_flow_dependencies();
  hooks.initialize_434f84();

  if (hooks.prepare_433404() != 0U) {
    hooks.render_first_page_43353c();
    if (hooks.query_4333d2() != 0U) {
      hooks.render_second_page_4337f4();
      if (hooks.query_4333d2() != 0U) {
        hooks.render_third_page_433bc8();
        if (hooks.query_4333d2() != 0U) {
          hooks.render_fourth_page_43419f();
        }
      }
    }
    hooks.finish_common_433512();
  }

  if (*hooks.flag_4b2c10 != 0U) {
    hooks.conditional_4347ff();
  }
  if (*hooks.value_4b2c08 != 0U) {
    hooks.conditional_434d33();
  }

  (void)hooks.restore_45965d(
      reinterpret_cast<void*>(kTransitionReceiver4b5df0), nullptr,
      kClosingText48c970, 0x9DU);
}

}  // namespace caocao::native
