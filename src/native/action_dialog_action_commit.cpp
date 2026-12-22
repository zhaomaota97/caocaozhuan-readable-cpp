#include <caocao/native/action_dialog_action_commit.hpp>

#include <caocao/native/action_dialog_unit_details.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/action_record_removal.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/runtime_bridge_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kControllerOffset = 0x20U;
constexpr std::size_t kSecondaryOffset = 0x24U;
constexpr std::uint32_t kActionRecordTable = 0x004B0770U;
constexpr std::uint32_t kSoundState = 0x004B69B0U;
constexpr std::uint8_t kRecordLimit = 200U;

std::uint8_t __fastcall default_lookup(
    void* controller, void*, std::uint32_t action) noexcept {
  return record_triple_2e(static_cast<const std::uint8_t*>(controller), action);
}

std::uint8_t default_count() noexcept {
  return count_non_ff_entries(reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(kActionRecordTable)));
}

void default_sound(std::int32_t sound) noexcept {
  play_direct_sound_forced(
      reinterpret_cast<DirectSoundState*>(
          static_cast<std::uintptr_t>(kSoundState)),
      nullptr, sound);
}

std::uint32_t __fastcall default_remove(
    void* receiver, void*, std::uint32_t action) noexcept {
  return remove_action_record(receiver, nullptr, action);
}

void __fastcall default_notify(
    void* receiver, void*, std::uint32_t action) noexcept {
  update_action_dialog_unit_details(receiver, nullptr, action);
}

void __fastcall default_overview(void* receiver, void*) noexcept {
  (void)send_overview_message(receiver, nullptr);
}

std::uint32_t __fastcall default_word(
    const void* controller, void*) noexcept {
  return record_word_mask_0fff(
      static_cast<const std::uint8_t*>(controller));
}

void default_toggle(std::uint32_t action_index) noexcept {
  toggle_action_selection(action_index);
}

void __fastcall default_layout(void* secondary, void*) noexcept {
  relayout_action_panel(secondary, nullptr);
}

constexpr ActionDialogActionCommitDependencies kDefaultDependencies = {
    &default_lookup,
    &default_count,
    &default_sound,
    &default_remove,
    &default_notify,
    &default_overview,
    &default_word,
    &default_toggle,
    &default_layout,
};

ActionDialogActionCommitDependencies dependencies = kDefaultDependencies;

void* load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return reinterpret_cast<void*>(value);
}

}  // namespace

ActionDialogActionCommitDependencies&
action_dialog_action_commit_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_action_commit_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall commit_action_dialog_action(
    void* receiver, void*, std::uint32_t action) noexcept {
  auto& hooks = dependencies;
  const auto action_byte = static_cast<std::uint8_t>(action);
  const auto action_value = static_cast<std::uint32_t>(action_byte);
  if (action_value >= 3U) return;

  void* const controller = load_pointer(receiver, kControllerOffset);
  if (hooks.lookup_commit_action_dialog_action_selection(controller, nullptr, action_value) == 0xFFU) {
    return;
  }
  if (hooks.count_action_dialog_action_commit_dependencies() >= kRecordLimit) {
    hooks.sound_commit_action_dialog_action(0);
  }
  if (hooks.remove(receiver, nullptr, action_value) == 0U) return;

  hooks.sound_commit_action_dialog_action(1);
  hooks.notify_action_dialog_action_commit_dependencies(receiver, nullptr, action_value);
  hooks.overview(receiver, nullptr);
  hooks.toggle_dispatch_action_sound(hooks.word(controller, nullptr));
  hooks.layout(load_pointer(receiver, kSecondaryOffset), nullptr);
}

}  // namespace caocao::native
