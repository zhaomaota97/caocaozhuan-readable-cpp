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

  if (initialization.coordinate_4b2c18 !=
          &campaign_transition_coordinate_4b2c18() ||
      initialization.object_4b2c0c !=
          &campaign_transition_object_4b2c0c() ||
      initialization.object_4b2c04 !=
          &campaign_transition_object_4b2c04() ||
      initialization.record_4b2c14 !=
          &campaign_transition_record_4b2c14() ||
      initialization.flag_4b2c10 !=
          &campaign_transition_flag_4b2c10() ||
      initialization.flag_4b2c08 !=
          &campaign_transition_value_4b2c08()) {
    return 10;
  }

  if (first.coordinate_4b2c18 !=
          &campaign_transition_coordinate_4b2c18() ||
      first.object_4b2c0c != &campaign_transition_object_4b2c0c() ||
      second.coordinate_4b2c18 !=
          &campaign_transition_coordinate_4b2c18() ||
      second.object_4b2c04 != &campaign_transition_object_4b2c04() ||
      second.record_4b2c14 != &campaign_transition_record_4b2c14() ||
      third.coordinate_4b2c18 !=
          &campaign_transition_coordinate_4b2c18() ||
      third.object_4b2c0c != &campaign_transition_object_4b2c0c() ||
      third.record_4b2c14 != &campaign_transition_record_4b2c14() ||
      fourth.coordinate_4b2c18 !=
          &campaign_transition_coordinate_4b2c18() ||
      fourth.object_4b2c04 != &campaign_transition_object_4b2c04() ||
      fourth.record_4b2c14 != &campaign_transition_record_4b2c14()) {
    return 11;
  }

  if (messages.flag_4b2c10 != &campaign_transition_flag_4b2c10() ||
      flow.flag_4b2c10 != &campaign_transition_flag_4b2c10() ||
      flow.value_4b2c08 != &campaign_transition_value_4b2c08()) {
    return 12;
  }

  campaign_transition_flag_4b2c10() = 0xA5U;
  campaign_transition_value_4b2c08() = 0x10203040U;
  if (*messages.flag_4b2c10 != 0xA5U || *flow.flag_4b2c10 != 0xA5U ||
      *flow.value_4b2c08 != 0x10203040U) {
    return 13;
  }

  reset_campaign_transition_state();
  if (campaign_transition_coordinate_4b2c18() != 0U ||
      campaign_transition_object_4b2c0c() != 0U ||
      campaign_transition_object_4b2c04() != 0U ||
      campaign_transition_record_4b2c14() != 0U ||
      campaign_transition_flag_4b2c10() != 0U ||
      campaign_transition_value_4b2c08() != 0U) {
    return 14;
  }

  return 0;
}
