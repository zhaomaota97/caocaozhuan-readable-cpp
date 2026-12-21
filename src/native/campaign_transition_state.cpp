#include <caocao/native/campaign_transition_state.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint16_t coordinate_4b2c18 = 0U;
std::uint32_t object_4b2c0c = 0U;
std::uint32_t object_4b2c04 = 0U;
std::uint32_t record_4b2c14 = 0U;
std::uint8_t flag_4b2c10 = 0U;
std::uint32_t value_4b2c08 = 0U;

}  // namespace

std::uint16_t& campaign_transition_coordinate_4b2c18() noexcept {
  return coordinate_4b2c18;
}

std::uint32_t& campaign_transition_object_4b2c0c() noexcept {
  return object_4b2c0c;
}

std::uint32_t& campaign_transition_object_4b2c04() noexcept {
  return object_4b2c04;
}

std::uint32_t& campaign_transition_record_4b2c14() noexcept {
  return record_4b2c14;
}

std::uint8_t& campaign_transition_flag_4b2c10() noexcept {
  return flag_4b2c10;
}

std::uint32_t& campaign_transition_value_4b2c08() noexcept {
  return value_4b2c08;
}

void reset_campaign_transition_state() noexcept {
  coordinate_4b2c18 = 0U;
  object_4b2c0c = 0U;
  object_4b2c04 = 0U;
  record_4b2c14 = 0U;
  flag_4b2c10 = 0U;
  value_4b2c08 = 0U;
}

}  // namespace caocao::native
