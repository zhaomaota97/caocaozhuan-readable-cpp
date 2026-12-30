#include <caocao/native/runtime_exit_notice.hpp>

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/runtime_error_report.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeExitMode = 0x004BCCA0U;
constexpr std::uintptr_t kNativeDiagnosticMode = 0x0048F324U;
constexpr std::uintptr_t kNativeCallback = 0x004BD008U;

std::uint32_t exit_mode_storage = 0U;
std::uint32_t diagnostic_mode_storage = 0U;
RuntimeExitCallback callback_storage = nullptr;

std::uint32_t& exit_mode_value(std::uint32_t* configured) noexcept {
  if (configured == &exit_mode_storage && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeExitMode);
  }
  return *configured;
}

std::uint32_t& diagnostic_mode_value(
    std::uint32_t* configured) noexcept {
  if (configured == &diagnostic_mode_storage &&
      native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeDiagnosticMode);
  }
  return *configured;
}

RuntimeExitCallback& callback_value(
    RuntimeExitCallback* configured) noexcept {
  if (configured == &callback_storage && native_image_is_mapped()) {
    return *reinterpret_cast<RuntimeExitCallback*>(kNativeCallback);
  }
  return *configured;
}

void __cdecl default_report_notice(std::uint32_t notice) noexcept {
  report_runtime_error(notice);
}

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
  const std::uint32_t mode = exit_mode_value(hooks.exit_mode);
  const std::uint32_t diagnostic_mode =
      diagnostic_mode_value(hooks.diagnostic_mode);
  if (mode != 1U && (mode != 0U || diagnostic_mode != 1U)) return;
  hooks.report_notice(0xFCU);
  const RuntimeExitCallback callback = callback_value(hooks.callback_slot);
  if (callback != nullptr) callback();
  hooks.report_notice(0xFFU);
}

}  // namespace caocao::native
