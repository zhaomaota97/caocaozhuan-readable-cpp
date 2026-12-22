#pragma once

#include <cstdint>

namespace caocao::native {

struct WindowModuleMetrics {
  std::uint32_t value_window_module_metrics_slot_1;
  std::uint32_t value_window_module_metrics_slot_2;
  std::uint32_t value_window_module_metrics_slot_3;
  std::uint32_t value_window_module_metrics_slot_4;
  std::uint32_t value_window_module_metrics_slot_5;
  std::uint32_t value_window_module_metrics_slot_6;
  std::uint32_t value_window_module_metrics_slot_7;
  std::uint32_t value_window_module_metrics_slot_8;
  std::uint32_t value_window_module_metrics_slot_9;
  std::uint32_t value_window_module_metrics_slot_10;
};

std::uintptr_t auxiliary_window_handle() noexcept;
void set_auxiliary_window_handle(std::uintptr_t handle) noexcept;
std::uintptr_t repaint_window_handle_construct_session_window_slot_1() noexcept;
void set_repaint_window_handle_run_slot_1(std::uintptr_t handle) noexcept;
std::uintptr_t repaint_window_handle_construct_session_window_slot_2() noexcept;
void set_repaint_window_handle_run_slot_2(std::uintptr_t handle) noexcept;
std::uintptr_t program_instance_handle() noexcept;
void set_program_instance_handle(std::uintptr_t handle) noexcept;
WindowModuleMetrics window_module_metrics() noexcept;
void set_window_module_metrics(const WindowModuleMetrics& metrics) noexcept;

}  // namespace caocao::native
