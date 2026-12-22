#include <caocao/native/campaign_transition_state.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint16_t coordinate_render_campaign_transition_fourth_page = 0U;
std::uint32_t object_campaign_transition_first_page_dependencies = 0U;
std::uint32_t object_render_campaign_transition_second_page = 0U;
std::uint32_t record = 0U;
std::uint8_t flag_run_campaign_transition_followup = 0U;
std::uint32_t value_campaign_transition_flow_dependencies = 0U;

}  // namespace

std::uint16_t& campaign_transition_coordinate() noexcept {
  return coordinate_render_campaign_transition_fourth_page;
}

std::uint32_t& campaign_transition_object_main_slot_1() noexcept {
  return object_campaign_transition_first_page_dependencies;
}

std::uint32_t& campaign_transition_object_main_slot_2() noexcept {
  return object_render_campaign_transition_second_page;
}

std::uint32_t& campaign_transition_record() noexcept {
  return record;
}

std::uint8_t& campaign_transition_flag() noexcept {
  return flag_run_campaign_transition_followup;
}

std::uint32_t& campaign_transition_value() noexcept {
  return value_campaign_transition_flow_dependencies;
}

void reset_campaign_transition_state() noexcept {
  coordinate_render_campaign_transition_fourth_page = 0U;
  object_campaign_transition_first_page_dependencies = 0U;
  object_render_campaign_transition_second_page = 0U;
  record = 0U;
  flag_run_campaign_transition_followup = 0U;
  value_campaign_transition_flow_dependencies = 0U;
}

}  // namespace caocao::native
