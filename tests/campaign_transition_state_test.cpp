#include <caocao/native/campaign_transition_first_page.hpp>
#include <caocao/native/campaign_transition_flow.hpp>
#include <caocao/native/campaign_transition_fourth_page.hpp>
#include <caocao/native/campaign_transition_initialization.hpp>
#include <caocao/native/campaign_transition_messages.hpp>
#include <caocao/native/campaign_transition_second_page.hpp>
#include <caocao/native/campaign_transition_state.hpp>
#include <caocao/native/campaign_transition_third_page.hpp>

int main() {
  using namespace caocao::native;

  auto& initialization = campaign_transition_initialization_dependencies();
  auto& first = campaign_transition_first_page_dependencies();
  auto& second = campaign_transition_second_page_dependencies();
  auto& third = campaign_transition_third_page_dependencies();
  auto& fourth = campaign_transition_fourth_page_dependencies();
  auto& messages = campaign_transition_message_dependencies();
  auto& flow = campaign_transition_flow_dependencies();

  if (initialization.coordinate_render_campaign_transition_fourth_page !=
          &campaign_transition_coordinate() ||
      initialization.object_campaign_transition_first_page_dependencies !=
          &campaign_transition_object_main_slot_1() ||
      initialization.object_render_campaign_transition_second_page !=
          &campaign_transition_object_main_slot_2() ||
      initialization.record !=
          &campaign_transition_record() ||
      initialization.flag_run_campaign_transition_followup !=
          &campaign_transition_flag() ||
      initialization.flag_initialize_campaign_transition !=
          &campaign_transition_value()) {
    return 10;
  }

  if (first.coordinate_render_campaign_transition_fourth_page !=
          &campaign_transition_coordinate() ||
      first.object_campaign_transition_first_page_dependencies != &campaign_transition_object_main_slot_1() ||
      second.coordinate_render_campaign_transition_fourth_page !=
          &campaign_transition_coordinate() ||
      second.object_render_campaign_transition_second_page != &campaign_transition_object_main_slot_2() ||
      second.record != &campaign_transition_record() ||
      third.coordinate_render_campaign_transition_fourth_page !=
          &campaign_transition_coordinate() ||
      third.object_campaign_transition_first_page_dependencies != &campaign_transition_object_main_slot_1() ||
      third.record != &campaign_transition_record() ||
      fourth.coordinate_render_campaign_transition_fourth_page !=
          &campaign_transition_coordinate() ||
      fourth.object_render_campaign_transition_second_page != &campaign_transition_object_main_slot_2() ||
      fourth.record != &campaign_transition_record()) {
    return 11;
  }

  if (messages.flag_run_campaign_transition_followup != &campaign_transition_flag() ||
      flow.flag_run_campaign_transition_followup != &campaign_transition_flag() ||
      flow.value_campaign_transition_flow_dependencies != &campaign_transition_value()) {
    return 12;
  }

  campaign_transition_flag() = 0xA5U;
  campaign_transition_value() = 0x10203040U;
  if (*messages.flag_run_campaign_transition_followup != 0xA5U || *flow.flag_run_campaign_transition_followup != 0xA5U ||
      *flow.value_campaign_transition_flow_dependencies != 0x10203040U) {
    return 13;
  }

  reset_campaign_transition_state();
  if (campaign_transition_coordinate() != 0U ||
      campaign_transition_object_main_slot_1() != 0U ||
      campaign_transition_object_main_slot_2() != 0U ||
      campaign_transition_record() != 0U ||
      campaign_transition_flag() != 0U ||
      campaign_transition_value() != 0U) {
    return 14;
  }

  return 0;
}
