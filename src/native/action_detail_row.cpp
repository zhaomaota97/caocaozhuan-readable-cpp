#include <caocao/native/action_detail_row.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <caocao/native/dialog_stack.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/game_record.hpp>

namespace caocao::native {
namespace {

std::uint8_t __fastcall default_record_byte_30(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_triple_30(
      static_cast<const std::uint8_t*>(record), index);
}

std::uint8_t __fastcall default_record_byte_2f(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_triple_2f(
      static_cast<const std::uint8_t*>(record), index);
}

std::uint8_t __fastcall default_record_byte_2e(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_triple_2e(
      static_cast<const std::uint8_t*>(record), index);
}

void* __stdcall default_get_parent(void* control) noexcept {
  return static_cast<void*>(::GetParent(static_cast<HWND>(control)));
}

std::uint32_t __cdecl default_selected_action_index() noexcept {
  return selected_action_list_index_4b7504();
}

std::uint32_t __cdecl default_action_table_word(
    std::uint32_t index) noexcept {
  return action_identity_table_word_at_index(index);
}

void* __cdecl default_resolve_action_record(
    std::uint32_t index) noexcept {
  return differential_action_record_4a1b68(index);
}

void __cdecl default_open_row_dialog(
    void* parent, std::uint32_t value_2e, std::uint32_t value_2f,
    std::uint32_t value_30) noexcept {
  open_row_dialog_40bef7(parent, value_2e, value_2f, value_30);
}

constexpr ActionDetailRowDependencies kDefaultDependencies = {
    &default_record_byte_30,
    &default_record_byte_2f,
    &default_record_byte_2e,
    &default_get_parent,
    &default_selected_action_index,
    &default_action_table_word,
    &default_resolve_action_record,
    &default_open_row_dialog,
};

ActionDetailRowDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionDetailRowDependencies& action_detail_row_dependencies() noexcept {
  return dependencies;
}

void reset_action_detail_row_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall open_action_detail_row_47753d(
    void*, void*, void* control, std::uint32_t row) noexcept {
  if ((row & 0xFFU) >= 3U) return;

  auto& hooks = action_detail_row_dependencies();
  const auto selected = hooks.selected_action_index();
  const auto action_index = hooks.action_table_word(selected);
  void* const action_record = hooks.resolve_action_record(action_index);
  const auto value_30 = hooks.record_byte_30(
      action_record, nullptr, row);
  const auto value_2f = hooks.record_byte_2f(
      action_record, nullptr, row);
  const auto value_2e = hooks.record_byte_2e(
      action_record, nullptr, row);
  void* const parent = hooks.get_parent(control);
  hooks.open_row_dialog(parent, value_2e, value_2f, value_30);
}

}  // namespace caocao::native
