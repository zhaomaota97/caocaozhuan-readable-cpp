#include <caocao/native/runtime_exit_notice.hpp>

namespace caocao::native {
namespace {

std::uint32_t exit_mode_storage = 0U;
std::uint32_t diagnostic_mode_storage = 0U;
RuntimeExitCallback callback_storage = nullptr;

void __cdecl default_report_notice(std::uint32_t) noexcept {}

const RuntimeExitNoticeDependencies kDefaultDependencies = {
    &exit_mode_storage,
    &diagnostic_mode_storage,
    &default_report_notice,
    &callback_storage,
};

RuntimeExitNoticeDependencies dependencies = kDefaultDependencies;

}  // namespace

RuntimeExitNoticeDependencies& runtime_exit_notice_dependencies() noexcept {
  return dependencies;
}

void reset_runtime_exit_notice_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl publish_runtime_exit_notices() noexcept {
  auto& hooks = runtime_exit_notice_dependencies();
  const std::uint32_t mode = *hooks.exit_mode;
  if (mode != 1U && (mode != 0U || *hooks.diagnostic_mode != 1U)) return;
  hooks.report_notice(0xFCU);
  const RuntimeExitCallback callback = *hooks.callback_slot;
  if (callback != nullptr) callback();
  hooks.report_notice(0xFFU);
}

}  // namespace caocao::native
