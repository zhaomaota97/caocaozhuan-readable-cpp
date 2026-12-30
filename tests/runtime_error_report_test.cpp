#include "support/runtime_error_report_fixture.hpp"
#include <caocao/native/runtime_exit_notice.hpp>

#include <iostream>

int main() {
  using namespace runtime_error_report_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/runtime_error_report.tsv");
  if (vectors.empty()) {
    std::cerr << "FAILED: runtime error report vectors are empty\n";
    return 1;
  }
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << "\nC++:    " << actual
                << "\nexpected: " << vector.expected << '\n';
      return 1;
    }
  }
  Vector notice_vector{};
  notice_vector.path_result = 1U;
  notice_vector.path = "C:\\game\\Ekd5.exe";
  notice_vector.box_result = 1;
  active_vector = &notice_vector;
  trace.clear();
  auto& report_hooks = caocao::native::runtime_error_report_dependencies();
  caocao::native::reset_runtime_error_report_dependencies();
  std::uint32_t report_shutdown_mode = 0U;
  std::uint32_t report_diagnostic_mode = 0U;
  report_hooks.shutdown_mode = &report_shutdown_mode;
  report_hooks.diagnostic_mode = &report_diagnostic_mode;
  report_hooks.get_standard_handle = &get_standard_handle;
  report_hooks.write_file = &write_file;
  report_hooks.get_module_file_name = &get_module_file_name;
  report_hooks.message_box = &message_box;
  report_hooks.standard_error_entry = &standard_error_entry;

  caocao::native::reset_runtime_exit_notice_dependencies();
  auto& notice_hooks = caocao::native::runtime_exit_notice_dependencies();
  std::uint32_t exit_mode = 1U;
  std::uint32_t diagnostic_mode = 0U;
  caocao::native::RuntimeExitCallback callback = nullptr;
  notice_hooks.exit_mode = &exit_mode;
  notice_hooks.diagnostic_mode = &diagnostic_mode;
  notice_hooks.callback_slot = &callback;
  caocao::native::publish_runtime_exit_notices();
  caocao::native::reset_runtime_exit_notice_dependencies();
  caocao::native::reset_runtime_error_report_dependencies();
  active_vector = nullptr;
  if (trace.find("box:") == std::string::npos ||
      trace.find("box:") != trace.rfind("box:")) {
    std::cerr << "FAILED: runtime exit notices are not wired to the CRT report\n";
    return 2;
  }
  std::cout << "Runtime error report tests passed\n";
  return 0;
}
