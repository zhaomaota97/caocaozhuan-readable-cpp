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
  std::int32_t status_run_start_dialog_flow = 0;
  std::uint32_t selected_option = 0;
  std::uint32_t save_marker = 0;
  std::uint32_t end_marker = 0;
  std::uint32_t container_result = 0;
};

DialogFlowDependencies& dialog_flow_dependencies() noexcept;
void reset_dialog_flow_dependencies() noexcept;
DialogFlowState& dialog_flow_state() noexcept;
std::int32_t& dialog_flow_status() noexcept;
std::uint32_t& dialog_flow_selected_option() noexcept;
std::uint32_t& dialog_flow_save_marker() noexcept;
std::uint32_t& dialog_flow_end_marker() noexcept;
std::uint32_t& dialog_flow_container_result() noexcept;

// Expose the readable replacement for native selection-window procedure
// 0x0041C069 so the dialog entry wrapper can resolve the original pointer.
void* start_dialog_window_procedure() noexcept;

std::int32_t __cdecl run_start_dialog_flow() noexcept;

// Apply the status transition performed after load_state_dialog returns.
// A successful load leaves the title loop cleared so sequence refresh takes
// the shipped runtime's reset path before resuming the restored script.
void choose_load_state_with_status() noexcept;

}  // namespace caocao::native
