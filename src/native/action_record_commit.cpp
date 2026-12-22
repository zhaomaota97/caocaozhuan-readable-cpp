#include <caocao/native/action_record_commit.hpp>

#include <caocao/native/action_dialog_unit_details.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/action_record_removal.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionDefinitionTable = 0x004A1140U;

std::uint32_t default_validate(
    const void* source, std::uint8_t action) noexcept {
  return evaluate_action_condition_value(source, action);
}

std::uint8_t default_band(const void* table_entry) noexcept {
  return nested_state_band(table_entry);
}

std::uint32_t default_remove(void* receiver, std::uint32_t band) noexcept {
  return remove_action_record(receiver, nullptr, band);
}

void default_store(
    void* source, std::uint32_t band, std::uint32_t action,
    std::uint32_t second, std::uint32_t third) noexcept {
  store_indexed_triplet_default_store(
      source, band, action, second, third);
}

void default_notify(void* receiver, std::uint32_t band) noexcept {
  update_action_dialog_unit_details(receiver, nullptr, band);
}

std::uint32_t default_word(const void* source) noexcept {
  return record_word_mask_0fff(
      static_cast<const std::uint8_t*>(source));
}

void default_toggle(std::uint32_t value) noexcept {
  toggle_action_selection(value);
}

constexpr ActionRecordCommitDependencies kDefaultDependencies = {
    &default_validate,
    &default_band,
    &default_remove,
    &default_store,
    &default_notify,
    &default_word,
    &default_toggle,
};

ActionRecordCommitDependencies dependencies = kDefaultDependencies;

std::uintptr_t read_pointer(const std::uint8_t* object,
                            std::uint32_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, object + offset, sizeof(value));
  return value;
}

}  // namespace

ActionRecordCommitDependencies&
action_record_commit_dependencies() noexcept {
  return dependencies;
}

void reset_action_record_commit_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall commit_action_record(
    void* receiver, void*, const std::uint8_t* record) noexcept {
  auto& hooks = action_record_commit_dependencies();
  auto* const source = reinterpret_cast<void*>(read_pointer(
      static_cast<const std::uint8_t*>(receiver), 0x20));
  if (hooks.validate_action_dialog_selection_commit_dependencies(source, record[0]) == 0U) return 0U;
  const auto band = hooks.band(reinterpret_cast<const void*>(
      kActionDefinitionTable +
      static_cast<std::uint32_t>(record[0]) * 0x19U));
  if (hooks.remove(receiver, band) == 0U) return 0U;
  hooks.store_action_record_commit_dependencies(source, band, record[0], record[2], record[3]);
  hooks.notify_action_dialog_action_commit_dependencies(receiver, band);
  hooks.toggle_dispatch_action_sound(hooks.record_word(source));
  return 1U;
}

}  // namespace caocao::native
