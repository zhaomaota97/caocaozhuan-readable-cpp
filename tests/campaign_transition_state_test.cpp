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
          &campaign_transition_coordinate() ||
      initialization.object_4b2c0c !=
          &campaign_transition_object_4b2c0c() ||
      initialization.object_4b2c04 !=
          &campaign_transition_object_4b2c04() ||
      initialization.record_4b2c14 !=
          &campaign_transition_record() ||
      initialization.flag_4b2c10 !=
          &campaign_transition_flag() ||
      initialization.flag_4b2c08 !=
          &campaign_transition_value()) {
    return 10;
  }

  if (first.coordinate_4b2c18 !=
          &campaign_transition_coordinate() ||
      first.object_4b2c0c != &campaign_transition_object_4b2c0c() ||
      second.coordinate_4b2c18 !=
          &campaign_transition_coordinate() ||
      second.object_4b2c04 != &campaign_transition_object_4b2c04() ||
      second.record_4b2c14 != &campaign_transition_record() ||
      third.coordinate_4b2c18 !=
          &campaign_transition_coordinate() ||
      third.object_4b2c0c != &campaign_transition_object_4b2c0c() ||
      third.record_4b2c14 != &campaign_transition_record() ||
      fourth.coordinate_4b2c18 !=
          &campaign_transition_coordinate() ||
      fourth.object_4b2c04 != &campaign_transition_object_4b2c04() ||
      fourth.record_4b2c14 != &campaign_transition_record()) {
    return 11;
  }

  if (messages.flag_4b2c10 != &campaign_transition_flag() ||
      flow.flag_4b2c10 != &campaign_transition_flag() ||
      flow.value_4b2c08 != &campaign_transition_value()) {
    return 12;
  }

  campaign_transition_flag() = 0xA5U;
  campaign_transition_value() = 0x10203040U;
  if (*messages.flag_4b2c10 != 0xA5U || *flow.flag_4b2c10 != 0xA5U ||
      *flow.value_4b2c08 != 0x10203040U) {
    return 13;
  }

  reset_campaign_transition_state();
  if (campaign_transition_coordinate() != 0U ||
      campaign_transition_object_4b2c0c() != 0U ||
      campaign_transition_object_4b2c04() != 0U ||
      campaign_transition_record() != 0U ||
      campaign_transition_flag() != 0U ||
      campaign_transition_value() != 0U) {
    return 14;
  }

  return 0;
}
