#include <caocao/native/action_unit_blink_command.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kConfigurationRecordBase = 0x004b2c50U;
constexpr std::uintptr_t kFixedMapReceiver = 0x004b4250U;
constexpr std::uintptr_t kFixedTimingReceiver = 0x004b1b18U;
constexpr std::uint32_t kConfigurationRecordStride = 0x24U;
constexpr std::uint32_t kRecordCount = 0x73U;
constexpr std::uint32_t kWordSentinel = 0x8000U;
constexpr std::uint32_t kInvalidIdentity = 0xffffU;
constexpr std::uint32_t kMaximumIdentity = 0x1ffU;
constexpr std::uint8_t kConfigurationTypeTwo = 2U;

std::uint32_t __fastcall default_select_value(
    void* command, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(command, unused_edx, selector);
}

std::uint32_t __cdecl default_configuration_is_three() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

std::uint32_t __fastcall default_record_identity(
    const void* record, void*) noexcept {
  return *static_cast<const std::uint32_t*>(record);
}
std::uint8_t __fastcall default_configuration_byte(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}
const std::uint16_t* __fastcall default_record_position(
    const void* record, void*) noexcept {
  return reinterpret_cast<const std::uint16_t*>(
      static_cast<const std::uint8_t*>(record) + 6);
}
void __fastcall default_focus_position(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {}
void __fastcall default_prepare_record(void*, void*) noexcept {}
void __fastcall default_select_unit(void*, void*, std::uint32_t) noexcept {}
void __fastcall default_draw_record(void*, void*) noexcept {}
void __fastcall default_delay(void*, void*, std::uint32_t) noexcept {}
void __cdecl default_tick() noexcept {}
void __fastcall default_finish(void*, void*) noexcept {}

constexpr ActionUnitBlinkCommandDependencies kDefaultDependencies = {
    &default_select_value, &default_configuration_is_three,
    &default_record_identity, &default_configuration_byte,
    &default_record_position, &default_focus_position,
    &default_prepare_record, &default_select_unit, &default_draw_record,
    &default_delay, &default_tick, &default_finish,
};

ActionUnitBlinkCommandDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionUnitBlinkCommandDependencies&
action_unit_blink_command_dependencies() noexcept { return dependencies; }
void reset_action_unit_blink_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_action_unit_blink_command(
    void* command) noexcept {
  auto& hooks = dependencies;
  const auto identity =
      static_cast<std::uint16_t>(hooks.select_value(command, nullptr, 2U));
  if (identity == kWordSentinel) return 5U;
  if (hooks.configuration_is_three() == 0U ||
      identity == kInvalidIdentity ||
      static_cast<std::int32_t>(identity) >=
          static_cast<std::int32_t>(kMaximumIdentity + 1U)) {
    return 0U;
  }

  std::uint32_t found = kRecordCount;
  for (std::uint32_t index = 0; index < kRecordCount; ++index) {
    auto* const record = reinterpret_cast<void*>(
        kConfigurationRecordBase + index * kConfigurationRecordStride);
    if (hooks.record_identity(record, nullptr) == identity &&
        hooks.configuration_byte(record, nullptr) ==
            kConfigurationTypeTwo) {
      found = index;
      break;
    }
  }
  if (found == kRecordCount) return 0U;

  auto* const record = reinterpret_cast<void*>(
      kConfigurationRecordBase + found * kConfigurationRecordStride);
  const auto* const position = hooks.record_position(record, nullptr);
  const auto packed_position = *position;
  hooks.focus_position(
      reinterpret_cast<void*>(kFixedMapReceiver), nullptr,
      static_cast<std::uint8_t>(packed_position),
      static_cast<std::uint8_t>(packed_position >> 8));
  hooks.prepare_record(record, nullptr);
  for (std::uint32_t iteration = 0; iteration < 3U; ++iteration) {
    hooks.select_unit(
        reinterpret_cast<void*>(kFixedMapReceiver), nullptr, found);
    hooks.draw_record(record, nullptr);
    hooks.delay(reinterpret_cast<void*>(kFixedTimingReceiver), nullptr, 10U);
    hooks.tick();
    hooks.select_unit(
        reinterpret_cast<void*>(kFixedMapReceiver), nullptr, 0xffU);
    hooks.draw_record(record, nullptr);
    hooks.delay(reinterpret_cast<void*>(kFixedTimingReceiver), nullptr, 10U);
    hooks.tick();
  }
  hooks.finish(reinterpret_cast<void*>(kFixedMapReceiver), nullptr);
  return 1U;
}

}  // namespace caocao::native
