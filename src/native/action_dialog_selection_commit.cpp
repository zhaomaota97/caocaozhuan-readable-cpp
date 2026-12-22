#include <caocao/native/action_dialog_selection_commit.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/action_record_commit.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_control_helpers.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kDialogWindowOffset = 0x10U;
constexpr std::size_t kControllerOffset = 0x50U;
constexpr std::size_t kSelectedIndexOffset = 0x54U;
constexpr std::uintptr_t kConditionState = 0x004B0770U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uint32_t kCountMessage = 0x1028U;

void* __fastcall default_select(
    void* receiver, void* unused_edx, std::int32_t index) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      lookup_action_record(receiver, unused_edx, index)));
}

std::uint32_t __fastcall default_field(
    const void* object, void*) noexcept {
  return read_object_controller_field(object);
}

std::uint32_t __fastcall default_validate(
    const void* source, void*, std::uint32_t action) noexcept {
  return evaluate_action_condition_value(
      source, static_cast<std::uint8_t>(action));
}

void __fastcall default_fill(
    void* object, void*, std::uint32_t index) noexcept {
  fill_indexed_triplet_ff(object, index);
}

void __fastcall default_sound(
    void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(state), sound, restart);
}

void __fastcall default_begin_update(void* receiver, void*) noexcept {
  begin_action_panel_update(receiver, nullptr);
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

std::intptr_t __fastcall default_count(void* receiver, void*) noexcept {
  return notify_window_control_1004(receiver);
}

std::uint32_t __fastcall default_commit(
    void* receiver, void*, const std::uint8_t* record) noexcept {
  return commit_action_record(receiver, nullptr, record);
}

bool __fastcall default_delete(
    void* receiver, void*, std::uint32_t value) noexcept {
  return delete_action_item_by_value(receiver, nullptr, value);
}

void __fastcall default_end_update(void* receiver, void*) noexcept {
  end_action_panel_update(receiver, nullptr);
}

void __fastcall default_layout(void* receiver, void*) noexcept {
  relayout_action_panel(receiver, nullptr);
}

std::uint32_t __fastcall default_virtual_10(void* receiver, void*) noexcept {
  std::uintptr_t table = 0;
  std::memcpy(&table, receiver, sizeof(table));
  std::uintptr_t method = 0;
  std::memcpy(&method,
      reinterpret_cast<const void*>(table + 0x10U), sizeof(method));
#if defined(_M_IX86)
  using Entry = std::uint32_t(__fastcall*)(void*, void*);
  return reinterpret_cast<Entry>(method)(receiver, nullptr);
#else
  using Entry = std::uint32_t (*)(void*);
  return reinterpret_cast<Entry>(method)(receiver);
#endif
}

void __fastcall default_virtual_30(
    void* receiver, void*, std::uint32_t value) noexcept {
  std::uintptr_t table = 0;
  std::memcpy(&table, receiver, sizeof(table));
  std::uintptr_t method = 0;
  std::memcpy(&method,
      reinterpret_cast<const void*>(table + 0x30U), sizeof(method));
#if defined(_M_IX86)
  using Entry = void(__fastcall*)(void*, void*, std::uint32_t);
  reinterpret_cast<Entry>(method)(receiver, nullptr, value);
#else
  using Entry = void (*)(void*, std::uint32_t);
  reinterpret_cast<Entry>(method)(receiver, value);
#endif
}

constexpr ActionDialogSelectionCommitDependencies kDefaultDependencies = {
    &default_select,
    &default_field,
    &default_validate,
    &default_fill,
    &default_sound,
    &default_begin_update,
    &default_send_message,
    &default_count,
    &default_commit,
    &default_delete,
    &default_end_update,
    &default_layout,
    &default_virtual_10,
    &default_virtual_30,
};

ActionDialogSelectionCommitDependencies dependencies = kDefaultDependencies;

template <typename T>
T load(const void* pointer) noexcept {
  T value{};
  std::memcpy(&value, pointer, sizeof(value));
  return value;
}

template <typename T>
T load_field(const void* object, std::size_t offset) noexcept {
  return load<T>(static_cast<const std::uint8_t*>(object) + offset);
}

template <typename T>
void store_field(void* object, std::size_t offset, T value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset,
              &value, sizeof(value));
}

}  // namespace

ActionDialogSelectionCommitDependencies&
action_dialog_selection_commit_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_selection_commit_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall commit_action_dialog_selection(
    void* receiver, void* unused_edx, std::int32_t index) noexcept {
  if (index < 0) return;
  auto& hooks = dependencies;
  auto* const selected = static_cast<std::uint8_t*>(
      hooks.select_action_dialog_entry_dependencies(receiver, unused_edx, index));
  const auto action = selected[0];
  auto* const controller = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      load_field<std::uint32_t>(receiver, kControllerOffset)));
  const auto* const source = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(
          hooks.field_action_dialog_record_refresh_dependencies(controller, nullptr)));
  if (hooks.validate_action_dialog_selection_commit_dependencies(source, nullptr, action) == 0U) return;

  hooks.fill_action_dialog_selection_commit_dependencies(reinterpret_cast<void*>(kConditionState), nullptr,
                    selected[1]);
  store_field<std::uint32_t>(receiver, kSelectedIndexOffset,
                             static_cast<std::uint32_t>(index));

  std::uint8_t record[8];
  std::memcpy(record, selected, sizeof(record));
  selected[0] = 0xffU;
  selected[2] = 0U;
  selected[3] = 0U;

  hooks.sound_render_campaign_transition_third_page(reinterpret_cast<void*>(kSoundState), nullptr, 9, 1);
  hooks.begin_update(receiver, nullptr);
  const auto primary_count = static_cast<std::int32_t>(static_cast<
      std::uint32_t>(hooks.send_message(
          load_field<void*>(receiver, kDialogWindowOffset), kCountMessage, 0, 0)));
  const auto secondary_count = static_cast<std::int32_t>(static_cast<
      std::uint32_t>(hooks.count_action_dialog_selection_commit_dependencies(receiver, nullptr)));
  const auto deletion_value = load<std::uint32_t>(selected);
  if (primary_count < secondary_count) {
    auto* const current_controller = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(
            load_field<std::uint32_t>(receiver, kControllerOffset)));
    (void)hooks.commit_commit_action_dialog_selection(current_controller, nullptr, record);
    (void)hooks.delete_entry(receiver, nullptr, deletion_value);
  } else {
    (void)hooks.delete_entry(receiver, nullptr, deletion_value);
    auto* const current_controller = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(
            load_field<std::uint32_t>(receiver, kControllerOffset)));
    (void)hooks.commit_commit_action_dialog_selection(current_controller, nullptr, record);
  }
  hooks.end_update(receiver, nullptr);
  hooks.layout(receiver, nullptr);
  const auto value = hooks.virtual_10(receiver, nullptr);
  hooks.virtual_30(receiver, nullptr, value);
}

}  // namespace caocao::native
