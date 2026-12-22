#include <caocao/native/action_record_average_level.hpp>

#include <caocao/native/game_record.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kActionRecordCount = 0x1AU;
constexpr std::size_t kMaximumAveragedRecords = 0x0FU;

bool __cdecl default_configuration_clear(std::uint32_t index) noexcept {
  return action_record_configuration_is_clear_41a190(index);
}

std::uint8_t __fastcall default_record_level(
    const void* record, void*) noexcept {
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

constexpr ActionRecordAverageLevelDependencies kDefaultDependencies = {
    &default_configuration_clear,
    &default_record_level,
};

ActionRecordAverageLevelDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionRecordAverageLevelDependencies&
action_record_average_level_dependencies() noexcept {
  return dependencies;
}

void reset_action_record_average_level_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t average_action_record_level_40c14f() noexcept {
  auto& hooks = dependencies;
  std::array<std::uint32_t, kActionRecordCount> levels{};
  std::uint32_t collected = 0;
  for (std::uint32_t index = 0; index < kActionRecordCount; ++index) {
    if (!hooks.configuration_clear_41a190(index)) continue;
    const auto address = static_cast<std::uintptr_t>(
        kActionRecordBase + index * kActionRecordStride);
    levels[collected++] = hooks.record_level_4065d0(
        reinterpret_cast<const void*>(address), nullptr);
  }

  // The native routine reuses this scratch slot as its bubble-sort swap
  // temporary and deliberately does not clear it before summing.
  std::uint32_t scratch = 0;
  for (std::uint32_t outer = 0; outer < collected; ++outer) {
    for (std::uint32_t inner = 0; inner + 1U < collected; ++inner) {
      if (levels[inner] < levels[inner + 1U]) {
        scratch = levels[inner];
        levels[inner] = levels[inner + 1U];
        levels[inner + 1U] = scratch;
      }
    }
  }

  std::size_t selected = 0;
  while (selected < collected && selected < kMaximumAveragedRecords) {
    scratch += levels[selected];
    ++selected;
  }
  if (selected == 0U) return 1U;

  const auto average = scratch / static_cast<std::uint32_t>(selected);
  return average < 2U ? 1U : static_cast<std::uint8_t>(average);
}

}  // namespace caocao::native
