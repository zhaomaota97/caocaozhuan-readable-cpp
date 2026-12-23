#include <caocao/native/action_candidate_choice_command.hpp>

#include <caocao/native/action_candidate_commit.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedActionReceiver = 0x004b5df0U;
constexpr std::uintptr_t kConfigurationRecordBase = 0x004b2c50U;
constexpr std::uintptr_t kPackedRecordBase = 0x00492f90U;
constexpr std::uint32_t kConfigurationRecordStride = 0x24U;
constexpr std::uint32_t kMaximumNestedIndex = 0x0fU;
constexpr std::uint32_t kDwordSentinel = 0x80000000U;
constexpr std::uint32_t kWordSentinel = 0x8000U;
constexpr std::uint32_t kInvalidCandidate = 0xffffU;
constexpr std::uint8_t kConfigurationTypeThree = 3U;

std::uint32_t __fastcall default_select_value(
    void* command, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(command, unused_edx, selector);
}

std::uint32_t __cdecl default_configuration_is_three() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

std::uint8_t __fastcall default_configuration_byte(
    const std::uint8_t* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return configuration_byte_0c(record);
}

const std::uint32_t* __fastcall default_nested_value(
    std::uint8_t* record, void* unused_edx,
    std::uint32_t index) noexcept {
  (void)unused_edx;
  return reinterpret_cast<const std::uint32_t*>(
      configuration_nested_record(record, index));
}

std::int32_t __fastcall default_commit_candidate(
    void*, void*, std::uint32_t candidate, std::uint8_t second,
    std::uint8_t third, std::uint8_t payload) noexcept {
  return commit_action_candidate(candidate, second, third, payload);
}

constexpr ActionCandidateChoiceCommandDependencies kDefaultDependencies = {
    &default_select_value,
    &default_configuration_is_three,
    &default_configuration_byte,
    &default_nested_value,
    &default_commit_candidate,
};

ActionCandidateChoiceCommandDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionCandidateChoiceCommandDependencies&
action_candidate_choice_command_dependencies() noexcept {
  return dependencies;
}

void reset_action_candidate_choice_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_action_candidate_choice_command(
    void* command) noexcept {
  auto& hooks = dependencies;

  auto mode = static_cast<std::uint16_t>(
      hooks.select_value(command, nullptr, 0x40U));
  if (mode == kWordSentinel) return 5U;

  const auto raw_identity = hooks.select_value(command, nullptr, 2U);
  if (static_cast<std::uint16_t>(raw_identity) == kWordSentinel) return 5U;

  const auto first = hooks.select_value(command, nullptr, 4U);
  if (first == kDwordSentinel) return 5U;

  const auto second = hooks.select_value(command, nullptr, 4U);
  if (second == kDwordSentinel) return 5U;

  const auto third = hooks.select_value(command, nullptr, 4U);
  if (third == kDwordSentinel) return 5U;

  const auto raw_payload = hooks.select_value(command, nullptr, 0x2bU);
  if (static_cast<std::uint16_t>(raw_payload) == kWordSentinel) return 5U;

  if (mode == kInvalidCandidate) mode = 0U;
  auto payload = static_cast<std::uint8_t>(raw_payload);
  if (static_cast<std::uint16_t>(raw_payload) == kInvalidCandidate) {
    payload = 2U;
  }

  if (hooks.configuration_is_three() == 0U) return 1U;

  std::uint32_t candidate = kInvalidCandidate;
  if (mode == 1U && first < kMaximumNestedIndex) {
    const auto* const configuration_record =
        reinterpret_cast<const std::uint8_t*>(
            kConfigurationRecordBase + first * kConfigurationRecordStride);
    if (hooks.configuration_byte(configuration_record, nullptr) ==
        kConfigurationTypeThree) {
      const auto* const nested = hooks.nested_value(
          reinterpret_cast<std::uint8_t*>(kPackedRecordBase), nullptr,
          first);
      candidate = *nested;
    }
  } else if (mode == 0U) {
    candidate = static_cast<std::uint16_t>(raw_identity);
  }

  if (candidate != kInvalidCandidate) {
    (void)hooks.commit_candidate(
        reinterpret_cast<void*>(kFixedActionReceiver), nullptr, candidate,
        static_cast<std::uint8_t>(second),
        static_cast<std::uint8_t>(third), payload);
  }
  return 1U;
}

}  // namespace caocao::native
