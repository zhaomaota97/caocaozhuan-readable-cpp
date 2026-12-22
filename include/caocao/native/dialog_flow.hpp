#pragma once

#include <cstdint>

namespace caocao::native {

using DialogFlowContainerEntry = std::uint32_t (__fastcall*)(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using DialogFlowFillEntry = void (__cdecl*)(
    std::uint8_t* output, std::uint32_t count,
    std::uint32_t value) noexcept;
using DialogFlowNoArgEntry = void (__cdecl*)() noexcept;
using DialogFlowCheckEntry = std::uint32_t (__cdecl*)() noexcept;
using DialogFlowErrorEntry = void (__cdecl*)(const char* format) noexcept;
using DialogFlowActionRecordEntry = void (__fastcall*)(void* object) noexcept;
using DialogFlowWindowEntry = void (__fastcall*)(
    void* object, void*, std::uint32_t mode) noexcept;

struct DialogFlowDependencies {
  DialogFlowContainerEntry container_extent;
  DialogFlowFillEntry fill_bytes;
  DialogFlowNoArgEntry initialize_modules;
  DialogFlowActionRecordEntry initialize_action_record;
  DialogFlowWindowEntry initialize_window;
  DialogFlowNoArgEntry choose_new_game;
  DialogFlowNoArgEntry open_kankyou;
  DialogFlowCheckEntry check_selection;
  DialogFlowErrorEntry show_error;
  DialogFlowNoArgEntry hide_windows;
  DialogFlowNoArgEntry reset_status;
};

struct DialogFlowState {
  std::int32_t status_48b4c8 = 0;
  std::uint32_t selected_option_49773c = 0;
  std::uint32_t save_marker_497740 = 0;
  std::uint32_t end_marker_48bad8 = 0;
  std::uint32_t container_result_496f60 = 0;
};

DialogFlowDependencies& dialog_flow_dependencies() noexcept;
void reset_dialog_flow_dependencies() noexcept;
DialogFlowState& dialog_flow_state() noexcept;

std::int32_t __cdecl run_start_dialog_flow_41bf67() noexcept;

}  // namespace caocao::native
