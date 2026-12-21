#include <caocao/native/sequence_status_handler.hpp>

#include <caocao/native/game_record.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kStatusRecord = 0x004B0770U;
constexpr std::uintptr_t kCdAudioHolder = 0x004B69B8U;
constexpr std::uint32_t kPackedSelector = 9U;
constexpr std::uint32_t kUnavailableSentinel = 0x8000U;
constexpr std::uint32_t kStopSentinel = 0xFFU;

constexpr SequenceStatusDependencies kDefaultDependencies = {
    &select_packed_value_4183f7,
    &set_configuration_byte_04,
    &forward_4745fe,
    &destroy_474619,
};

SequenceStatusDependencies dependencies = kDefaultDependencies;

}  // namespace

SequenceStatusDependencies& sequence_status_dependencies() noexcept {
  return dependencies;
}

void reset_sequence_status_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl select_sequence_status_41581c(void* object) noexcept {
  auto& hooks = sequence_status_dependencies();
  const auto value = hooks.select_value(object, nullptr, kPackedSelector);
  const auto low_word = value & 0xFFFFU;
  if (low_word == kUnavailableSentinel) return 5U;

  auto* const holder = reinterpret_cast<void*>(kCdAudioHolder);
  if (low_word == kStopSentinel) {
    hooks.set_status_byte(
        reinterpret_cast<std::uint8_t*>(kStatusRecord), kStopSentinel);
    (void)hooks.destroy_track(holder, nullptr);
  } else {
    (void)hooks.select_track(holder, nullptr, low_word + 2U);
  }
  return 1U;
}

}  // namespace caocao::native
