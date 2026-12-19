#include <caocao/native/dialog_flow.hpp>

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/window_state.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kContainerObject4aab68 = 0x004aab68U;
constexpr std::uintptr_t kClearBytes4a1128 = 0x004a1128U;
constexpr std::uintptr_t kActionRecord4b0770 = 0x004b0770U;
constexpr std::uintptr_t kWindowState4b69b8 = 0x004b69b8U;
constexpr std::uintptr_t kDialogProcedure41c069 = 0x0041c069U;
constexpr std::uintptr_t kSelectionError48b608 = 0x0048b608U;

std::uint32_t __fastcall default_container_extent(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      object, offset, first_index, count);
}

void unresolved_initialize_modules() noexcept {}

void __fastcall unresolved_initialize_window(
    void*, void*, std::uint32_t) noexcept {}

void unresolved_choose_new_game() noexcept {}

std::uint32_t unresolved_check_selection() noexcept { return 0; }

void unresolved_show_error(const char*) noexcept {}

void default_open_kankyou() noexcept {
  static_cast<void>(open_kankyou_dialog_41bf43());
}

DialogFlowDependencies current_dependencies = {
    &default_container_extent,
    &fill_u32_47fd13,
    &unresolved_initialize_modules,
    &initialize_action_record_40cb81,
    &unresolved_initialize_window,
    &unresolved_choose_new_game,
    &default_open_kankyou,
    &unresolved_check_selection,
    &unresolved_show_error,
    &hide_auxiliary_windows_47c0e9,
    &reset_game_status_426c32,
};

DialogFlowState current_state;

}  // namespace

DialogFlowDependencies& dialog_flow_dependencies() noexcept {
  return current_dependencies;
}

void reset_dialog_flow_dependencies() noexcept {
  current_dependencies = {
      &default_container_extent,
      &fill_u32_47fd13,
      &unresolved_initialize_modules,
      &initialize_action_record_40cb81,
      &unresolved_initialize_window,
      &unresolved_choose_new_game,
      &default_open_kankyou,
      &unresolved_check_selection,
      &unresolved_show_error,
      &hide_auxiliary_windows_47c0e9,
      &reset_game_status_426c32,
  };
}

DialogFlowState& dialog_flow_state() noexcept {
  return current_state;
}

std::int32_t __cdecl run_start_dialog_flow_41bf67() noexcept {
  auto& state = current_state;
  const auto& dependencies = current_dependencies;

  state.status_48b4c8 = 0xff;
  state.container_result_496f60 = dependencies.container_extent(
      reinterpret_cast<void*>(kContainerObject4aab68), nullptr, 0, 0, 4);
  dependencies.fill_bytes(
      reinterpret_cast<std::uint8_t*>(kClearBytes4a1128), 0x16, 0);
  dependencies.initialize_modules();
  dependencies.initialize_action_record(
      reinterpret_cast<void*>(kActionRecord4b0770));
  dependencies.initialize_window(
      reinterpret_cast<void*>(kWindowState4b69b8), nullptr, 0x12);

  for (;;) {
    const auto entry = dialog_box_param_a_entry();
    if (entry != nullptr) {
      entry(dialog_instance(), reinterpret_cast<const char*>(0xc1U),
            dialog_parent(),
            reinterpret_cast<void*>(kDialogProcedure41c069), 0);
    }

    switch (state.selected_option_49773c) {
      case 0:
        state.status_48b4c8 = 0;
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
    if (state.status_48b4c8 != 0xff) break;
  }

  if (dependencies.check_selection() == 0) {
    dependencies.show_error(reinterpret_cast<const char*>(kSelectionError48b608));
    dependencies.hide_windows();
    return 0xffff;
  }

  dependencies.reset_status();
  state.end_marker_48bad8 = 0xffff;
  return state.status_48b4c8;
}

}  // namespace caocao::native
