#pragma once

#include <cstdint>

namespace caocao::native {

struct WindowModuleMetrics {
  std::uint32_t value_486828;
  std::uint32_t value_48682c;
  std::uint32_t value_486900;
  std::uint32_t value_486904;
  std::uint32_t value_486908;
  std::uint32_t value_48690c;
  std::uint32_t value_486910;
  std::uint32_t value_486914;
  std::uint32_t value_486918;
  std::uint32_t value_48691c;
};

std::uintptr_t auxiliary_window_handle_4b5fdc() noexcept;
void set_auxiliary_window_handle_4b5fdc(std::uintptr_t handle) noexcept;
std::uintptr_t repaint_window_handle_4b6014() noexcept;
void set_repaint_window_handle_4b6014(std::uintptr_t handle) noexcept;
std::uintptr_t repaint_window_handle_4b6018() noexcept;
void set_repaint_window_handle_4b6018(std::uintptr_t handle) noexcept;
std::uintptr_t program_instance_handle_4b6a60() noexcept;
void set_program_instance_handle_4b6a60(std::uintptr_t handle) noexcept;
WindowModuleMetrics window_module_metrics() noexcept;
void set_window_module_metrics(const WindowModuleMetrics& metrics) noexcept;

}  // namespace caocao::native
