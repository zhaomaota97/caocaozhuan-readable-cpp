#include <caocao/native/action_sound_state.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitDefinitions = 0x004A1140U;
constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kActionRecords = 0x004A1B68U;
constexpr std::uint32_t kUnitDefinitionStride = 0x19U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

std::uint8_t __fastcall default_definition_code(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return static_cast<const std::uint8_t*>(record)[0x11U];
}

std::uint32_t __fastcall default_class(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_add_available_actions(record);
}

const ActionSoundStateDependencies kDefaultDependencies = {
    &default_definition_code,
    &default_class,
};

ActionSoundStateDependencies dependencies = kDefaultDependencies;

void store_pointer(void* object, std::size_t offset,
                   std::uintptr_t value) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object) + offset;
  bytes[0] = static_cast<std::uint8_t>(value);
  bytes[1] = static_cast<std::uint8_t>(value >> 8U);
  bytes[2] = static_cast<std::uint8_t>(value >> 16U);
  bytes[3] = static_cast<std::uint8_t>(value >> 24U);
}

}  // namespace

ActionSoundStateDependencies& action_sound_state_dependencies() noexcept {
  return dependencies;
}

void reset_action_sound_state_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_action_sound_state(
    void* state, void* unused_edx, std::uint8_t sound,
    std::uint8_t unit) noexcept {
  (void)unused_edx;
  auto& hooks = action_sound_state_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(state);
  bytes[0] = sound;
  const auto definition = kUnitDefinitions +
      static_cast<std::uint32_t>(sound) * kUnitDefinitionStride;
  store_pointer(state, 0x14U, definition);
  bytes[1] = hooks.definition_code(
      reinterpret_cast<const void*>(definition), nullptr);
  bytes[2] = unit;
  const auto unit_record = kUnitRecords +
      static_cast<std::uint32_t>(unit) * kUnitRecordStride;
  store_pointer(state, 0x04U, unit_record);
  const auto action_class = hooks.class_reader(
      reinterpret_cast<const void*>(unit_record), nullptr);
  store_pointer(state, 0x0CU, kActionRecords +
      action_class * kActionRecordStride);
  bytes[0x18U] = 1U;
  bytes[0x1CU] = 0U;
  bytes[0x1DU] = 0U;
  bytes[0x1EU] = 0U;
  bytes[0x1FU] = 0U;
}

}  // namespace caocao::native
