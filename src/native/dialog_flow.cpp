#include <caocao/native/dialog_flow.hpp>

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/window_state.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kContainerObject = 0x004aab68U;
constexpr std::uintptr_t kClearBytes = 0x004a1128U;
constexpr std::uintptr_t kActionRecord = 0x004b0770U;
constexpr std::uintptr_t kWindowState = 0x004b69b8U;
constexpr std::uintptr_t kDialogProcedure = 0x0041c069U;
constexpr std::uintptr_t kSelectionError = 0x0048b608U;

std::uint32_t __fastcall default_container_extent(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(
      object, offset, first_index, count);
}

void unresolved_initialize_modules() noexcept {}

void __fastcall unresolved_initialize_window(
    void*, void*, std::uint32_t) noexcept {}

void unresolved_choose_new_game() noexcept {}

std::uint32_t unresolved_check_selection() noexcept { return 0; }

void unresolved_show_error(const char*) noexcept {}

void default_open_kankyou() noexcept {
  static_cast<void>(open_kankyou_dialog());
}

DialogFlowDependencies current_dependencies = {
    &default_container_extent,
    &fill_u32,
    &unresolved_initialize_modules,
    &initialize_action_record,
    &unresolved_initialize_window,
    &unresolved_choose_new_game,
    &default_open_kankyou,
    &unresolved_check_selection,
    &unresolved_show_error,
    &hide_auxiliary_windows,
    &reset_game_status,
};

DialogFlowState current_state;

}  // namespace

DialogFlowDependencies& dialog_flow_dependencies() noexcept {
  return current_dependencies;
}

void reset_dialog_flow_dependencies() noexcept {
  current_dependencies = {
      &default_container_extent,
      &fill_u32,
      &unresolved_initialize_modules,
      &initialize_action_record,
      &unresolved_initialize_window,
      &unresolved_choose_new_game,
      &default_open_kankyou,
      &unresolved_check_selection,
      &unresolved_show_error,
      &hide_auxiliary_windows,
      &reset_game_status,
  };
}

DialogFlowState& dialog_flow_state() noexcept {
  return current_state;
}

std::int32_t __cdecl run_start_dialog_flow() noexcept {
  auto& state = current_state;
  const auto& dependencies = current_dependencies;

  state.status_run_start_dialog_flow = 0xff;
  state.container_result = dependencies.container_extent(
      reinterpret_cast<void*>(kContainerObject), nullptr, 0, 0, 4);
  dependencies.fill_bytes(
      reinterpret_cast<std::uint8_t*>(kClearBytes), 0x16, 0);
  dependencies.initialize_modules();
  dependencies.initialize_action_record(
      reinterpret_cast<void*>(kActionRecord));
  dependencies.initialize_window(
      reinterpret_cast<void*>(kWindowState), nullptr, 0x12);

  for (;;) {
    const auto entry = dialog_box_param_a_entry();
    if (entry != nullptr) {
      entry(dialog_instance(), reinterpret_cast<const char*>(0xc1U),
            dialog_parent(),
            reinterpret_cast<void*>(kDialogProcedure), 0);
    }

    switch (state.selected_option) {
      case 0:
        state.status_run_start_dialog_flow = 0;
        break;
      case 1:
        dependencies.choose_new_game();
        break;
      case 2:
        dependencies.open_kankyou();
        break;
      case 3:
        return 0xffff;
      default:
        break;
    }
    if (state.status_run_start_dialog_flow != 0xff) break;
  }

  if (dependencies.check_selection() == 0) {
    dependencies.show_error(reinterpret_cast<const char*>(kSelectionError));
    dependencies.hide_windows();
    return 0xffff;
  }

  dependencies.reset_status();
  state.end_marker = 0xffff;
  return state.status_run_start_dialog_flow;
}

}  // namespace caocao::native
