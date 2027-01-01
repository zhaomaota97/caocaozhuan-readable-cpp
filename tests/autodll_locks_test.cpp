#include "support/autodll_locks_fixture.hpp"

#include <caocao/native/autodll_runtime_diagnostics.hpp>
#include <caocao/native/autodll_runtime_error.hpp>
#include <caocao/native/autodll_free.hpp>
#include <caocao/native/autodll_runtime_support.hpp>

#include <iostream>

namespace {

bool invalid_parameter_banner = false;
std::uint32_t invalid_parameter_message = 0U;
std::uint32_t invalid_parameter_exit = 0U;

void __cdecl record_invalid_banner() noexcept {
  invalid_parameter_banner = true;
}

void __cdecl record_invalid_message(std::uint32_t message) noexcept {
  invalid_parameter_message = message;
}

void __cdecl record_invalid_exit(std::uint32_t code) noexcept {
  invalid_parameter_exit = code;
}

bool production_lock_defaults_are_wired() {
  using namespace caocao::native;

  reset_autodll_lock_dependencies();
  auto& hooks = autodll_lock_dependencies();
  CRITICAL_SECTION section{};
  if (hooks.initialize_critical_section(&section, 0xFA0U) == 0U) {
    return false;
  }
  hooks.enter_critical_section(&section);
  hooks.leave_critical_section(&section);
  hooks.delete_critical_section(&section);

  CRITICAL_SECTION compatibility_section{};
  if (initialize_autodll_critical_section_without_spin(
          &compatibility_section, 0x12345678U) != 1U) {
    return false;
  }
  hooks.delete_critical_section(&compatibility_section);

  reset_autodll_lock_dependencies();
  const auto& lock_defaults = autodll_lock_dependencies();
  if (lock_defaults.allocate_lock_storage !=
          &allocate_autodll_with_new_handler ||
      lock_defaults.free_lock_storage != &free_autodll_block) {
    return false;
  }

  reset_autodll_runtime_diagnostics_dependencies();
  reset_autodll_runtime_error_dependencies();
  auto& errors = autodll_runtime_error_dependencies();
  autodll_shutdown_mode_fallback() = 1U;
  errors.display_banner = &record_invalid_banner;
  errors.write_message = &record_invalid_message;
  errors.exit_process = &record_invalid_exit;
  hooks.invalid_parameter(17U);
  reset_autodll_runtime_diagnostics_dependencies();
  reset_autodll_runtime_error_dependencies();
  if (!invalid_parameter_banner || invalid_parameter_message != 17U ||
      invalid_parameter_exit != 0xFFU) {
    return false;
  }
  reset_autodll_lock_dependencies();
  return true;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_lock_test_support;
  for (const auto& vector : load_vectors(argv[1])) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << '\n';
      std::cerr << "actual: " << actual << '\n';
      std::cerr << "expected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "AutoDLL lock tests passed\n";
  if (!production_lock_defaults_are_wired()) return 3;
  return 0;
}
