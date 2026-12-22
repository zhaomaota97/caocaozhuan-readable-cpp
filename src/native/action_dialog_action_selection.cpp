#include <caocao/native/action_dialog_action_selection.hpp>

#include <caocao/native/dialog_stack.hpp>
#include <caocao/native/game_record.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kWindowOffset = 0x04U;
constexpr std::size_t kControllerOffset = 0x20U;

void* load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return reinterpret_cast<void*>(value);
}

std::uint32_t __fastcall default_lookup(
    void* controller, void*, std::uint32_t selection) noexcept {
  return record_triple_2e(static_cast<const std::uint8_t*>(controller),
                          selection);
}

std::uint32_t __fastcall default_read_2f(
    void* controller, void*, std::uint32_t selection) noexcept {
  return record_triple_2f(static_cast<const std::uint8_t*>(controller),
                          selection);
}

std::uint32_t __fastcall default_read_30(
    void* controller, void*, std::uint32_t selection) noexcept {
  return record_triple_30(static_cast<const std::uint8_t*>(controller),
                          selection);
}

void __cdecl default_commit(
    void* window, std::uint32_t lookup, std::uint32_t value_2f,
    std::uint32_t value_30) noexcept {
  open_row_dialog(window, lookup, value_2f, value_30);
}

constexpr ActionDialogActionSelectionDependencies kDefaultDependencies = {
    &default_lookup,
    &default_read_2f,
    &default_read_30,
    &default_commit,
};

ActionDialogActionSelectionDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionDialogActionSelectionDependencies&
action_dialog_action_selection_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_action_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall commit_action_dialog_action_selection(
    void* receiver, void*, std::uint32_t selection) noexcept {
  selection &= 0xffU;
  if (selection >= 3U) return;

  auto& hooks = dependencies;
  void* const controller = load_pointer(receiver, kControllerOffset);
  const std::uint32_t lookup = hooks.lookup_commit_action_dialog_action_selection(
      controller, nullptr, selection);
  if ((lookup & 0xffU) == 0xffU) return;

  const std::uint32_t value_30 = hooks.read_action_dialog_action_selection_dependencies_slot_2(
      controller, nullptr, selection);
  const std::uint32_t value_2f = hooks.read_action_dialog_action_selection_dependencies_slot_1(
      controller, nullptr, selection);
  const std::uint32_t committed_lookup = hooks.lookup_commit_action_dialog_action_selection(
      controller, nullptr, selection);
  hooks.commit_action_dialog_action_selection_dependencies(
      load_pointer(receiver, kWindowOffset), committed_lookup & 0xffU,
      value_2f & 0xffU, value_30 & 0xffU);
}

}  // namespace caocao::native
