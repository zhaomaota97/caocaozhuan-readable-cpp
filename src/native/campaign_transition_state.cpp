#include <caocao/native/campaign_transition_state.hpp>

#include <caocao/native/native_object_lifecycle.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint16_t coordinate_render_campaign_transition_fourth_page = 0U;
std::uint32_t object_campaign_transition_first_page_dependencies = 0U;
std::uint32_t object_render_campaign_transition_second_page = 0U;
std::uint32_t record = 0U;
std::uint8_t flag_run_campaign_transition_followup = 0U;
std::uint32_t value_campaign_transition_flow_dependencies = 0U;

constexpr std::uintptr_t kNativeCoordinate = 0x004B2C18U;
constexpr std::uintptr_t kNativeFirstPageObject = 0x004B2C0CU;
constexpr std::uintptr_t kNativeSecondPageObject = 0x004B2C04U;
constexpr std::uintptr_t kNativeRecord = 0x004B2C14U;
constexpr std::uintptr_t kNativeFollowupFlag = 0x004B2C10U;
constexpr std::uintptr_t kNativeFlowValue = 0x004B2C08U;

template <typename Value>
Value& state(Value& fallback, std::uintptr_t native_address) noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<Value*>(native_address);
  }
  return fallback;
}

}  // namespace

std::uint16_t& campaign_transition_coordinate() noexcept {
  return state(
      coordinate_render_campaign_transition_fourth_page,
      kNativeCoordinate);
}

std::uint32_t& campaign_transition_object_main_slot_1() noexcept {
  return state(
      object_campaign_transition_first_page_dependencies,
      kNativeFirstPageObject);
}

std::uint32_t& campaign_transition_object_main_slot_2() noexcept {
  return state(
      object_render_campaign_transition_second_page,
      kNativeSecondPageObject);
}

std::uint32_t& campaign_transition_record() noexcept {
  return state(record, kNativeRecord);
}

std::uint8_t& campaign_transition_flag() noexcept {
  return state(flag_run_campaign_transition_followup, kNativeFollowupFlag);
}

std::uint32_t& campaign_transition_value() noexcept {
  return state(value_campaign_transition_flow_dependencies, kNativeFlowValue);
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
