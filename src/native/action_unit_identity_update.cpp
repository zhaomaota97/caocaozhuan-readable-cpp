#include <caocao/native/action_unit_identity_update.hpp>

#include <caocao/native/action_search.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __fastcall default_read_selector(
    void* command_stream, void* unused_edx,
    std::uint32_t selector) noexcept {
  return select_packed_value_4183f7(
      command_stream, unused_edx, selector);
}

bool __cdecl default_mode_is_three() noexcept {
  return global_byte_4ac63c_equals_3_40b922();
}

std::uint8_t default_find_unit_by_action(
    std::uint32_t action_index) noexcept {
  auto* const action_record = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(0x004A1B68U) +
      action_index * 0x48U);
  return find_unit_index_by_action_identity(
      reinterpret_cast<const std::uint16_t*>(action_record), nullptr);
}

void default_store_unit_field(
    std::uint8_t* unit_record, std::uint32_t value) noexcept {
  set_configuration_word_20(unit_record, value);
}

constexpr ActionUnitIdentityUpdateDependencies kDefaultDependencies = {
    &default_read_selector,
    &default_mode_is_three,
    &default_find_unit_by_action,
    &default_store_unit_field,
};

ActionUnitIdentityUpdateDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionUnitIdentityUpdateDependencies&
action_unit_identity_update_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_identity_update_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl update_unit_identity_from_action(
    void* command_stream) noexcept {
  auto& hooks = action_unit_identity_update_dependencies();
  const auto action =
      hooks.read_selector(command_stream, nullptr, 2U);
  if (static_cast<std::uint16_t>(action) == 0x8000U) return 5U;

  const auto value =
      hooks.read_selector(command_stream, nullptr, 0x27U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;

  if (!hooks.mode_is_three()) return 1U;
  const auto unit = hooks.find_unit_by_action(
      static_cast<std::uint16_t>(action));
  if (unit != 0xFFU) {
    hooks.store_unit_field(
        differential_unit_record_4b2c50(unit),
        static_cast<std::uint16_t>(value) != 0U ? 1U : 0U);
  }
  return 1U;
}

}  // namespace caocao::native
