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
#include <caocao/native/readable_runtime_wiring.hpp>

#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTransitionReceiver = 0x004B5DF0U;
constexpr std::uintptr_t kClosingText = 0x0048C970U;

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
    nullptr,
    nullptr,
};

CampaignTransitionFlowDependencies dependencies = kDefaultDependencies;

void bind_state(CampaignTransitionFlowDependencies& hooks) noexcept {
  if (hooks.flag_run_campaign_transition_followup == nullptr) {
    hooks.flag_run_campaign_transition_followup = &campaign_transition_flag();
  }
  if (hooks.value_campaign_transition_flow_dependencies == nullptr) {
    hooks.value_campaign_transition_flow_dependencies =
        &campaign_transition_value();
  }
}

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
  bind_state(hooks);
  const auto trace_stage = [](const char* stage) noexcept {
    if (!readable_runtime_trace_enabled()) return;
    std::fprintf(stderr, "campaign-transition stage=%s\n", stage);
    std::fflush(stderr);
  };
  trace_stage("begin");
  hooks.initialize_campaign_transition_flow_dependencies();

  if (hooks.prepare_campaign_transition_flow_dependencies() != 0U) {
    trace_stage("first-page");
    hooks.render_first_page();
    if (hooks.query_render_campaign_transition_flow() != 0U) {
      trace_stage("second-page");
      hooks.render_second_page();
      if (hooks.query_render_campaign_transition_flow() != 0U) {
        trace_stage("third-page");
        hooks.render_third_page();
        if (hooks.query_render_campaign_transition_flow() != 0U) {
          trace_stage("fourth-page");
          hooks.render_fourth_page();
        }
      }
    }
    trace_stage("finish-common");
    hooks.finish_common();
  }

  if (*hooks.flag_run_campaign_transition_followup != 0U) {
    trace_stage("followup");
    hooks.conditional_campaign_transition_flow_dependencies_slot_1();
    trace_stage("followup-complete");
  }
  if (*hooks.value_campaign_transition_flow_dependencies != 0U) {
    trace_stage("unit-table");
    hooks.conditional_campaign_transition_flow_dependencies_slot_2();
    trace_stage("unit-table-complete");
  }

  trace_stage("restore");
  (void)hooks.restore(
      reinterpret_cast<void*>(kTransitionReceiver), nullptr,
      kClosingText, 0x9DU);
  trace_stage("complete");
}

}  // namespace caocao::native
