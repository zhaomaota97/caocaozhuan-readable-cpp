#include <caocao/native/action_unit_selection_commit.hpp>

#include <caocao/native/action_search.hpp>
#include <caocao/native/action_unit_configuration.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kNativeFailure = 0xFFFFFFFFU;
constexpr std::uint32_t kSelectionMask = 0x80U;
constexpr std::uintptr_t kModeValues = 0x0048E380U;

std::uint8_t* __cdecl default_find_unit(std::uint32_t identity) noexcept {
  return find_configured_unit_by_identity_456079(identity);
}

bool __cdecl default_record_clear(std::uint32_t identity) noexcept {
  return action_record_configuration_is_clear_41a190(identity);
}

void __fastcall default_clear_bits(
    void* record, void*, std::uint32_t bits) noexcept {
  clear_record_bits_0d(static_cast<std::uint8_t*>(record), bits);
}

std::uint8_t __cdecl default_mode_value(std::uint32_t selector) noexcept {
  const auto* const values = reinterpret_cast<const std::uint8_t*>(kModeValues);
  return values[static_cast<std::uint8_t>(selector) * 4U];
}

void __fastcall default_store_mode(
    void* record, void*, std::uint32_t value) noexcept {
  store_byte_if_at_most_seven_442669(record, value);
}

std::uint32_t __fastcall default_copy_configuration(
    void* receiver, void*, std::uint32_t first_identity,
    std::uint32_t second_identity) noexcept {
  return copy_action_unit_configuration(
      receiver, nullptr, first_identity, second_identity);
}

std::uint32_t __fastcall default_configure_position(
    void* receiver, void*, std::uint32_t identity, std::uint32_t x,
    std::uint32_t y) noexcept {
  return configure_action_unit_position(
      receiver, nullptr, identity, x, y);
}

constexpr ActionUnitSelectionCommitDependencies kDefaultDependencies = {
    &default_find_unit,
    &default_record_clear,
    &default_clear_bits,
    &default_mode_value,
    &default_store_mode,
    &default_copy_configuration,
    &default_configure_position,
};

ActionUnitSelectionCommitDependencies dependencies = kDefaultDependencies;

bool lookup_failed(const std::uint8_t* record) noexcept {
  return reinterpret_cast<std::uintptr_t>(record) == kNativeFailure;
}

}  // namespace

ActionUnitSelectionCommitDependencies&
action_unit_selection_commit_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_selection_commit_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall commit_action_unit_selection(
    void* receiver, void*, std::uint32_t identity,
    std::uint32_t selector, std::uint32_t configuration_identity,
    std::uint32_t x, std::uint32_t y) noexcept {
  auto& hooks = dependencies;
  auto* const record = hooks.find_unit(identity);
  if (lookup_failed(record)) return kNativeFailure;

  const auto byte_selector = static_cast<std::uint8_t>(selector);
  if (byte_selector >= 7U || hooks.record_clear(identity)) {
    return kNativeFailure;
  }

  hooks.clear_bits(record, nullptr, kSelectionMask);
  hooks.store_mode(
      record, nullptr, hooks.mode_value(byte_selector));

  switch (byte_selector) {
    case 3:
    case 5:
      (void)hooks.copy_configuration(
          receiver, nullptr, identity, configuration_identity);
      break;
    case 4:
    case 6:
      (void)hooks.configure_position(receiver, nullptr, identity, x, y);
      break;
    default:
      break;
  }
  return 1U;
}

}  // namespace caocao::native
