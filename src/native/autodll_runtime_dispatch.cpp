#include <caocao/native/autodll_runtime_dispatch.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

AutoDllRuntimeDispatchDependencies dependencies{};

}  // namespace

AutoDllRuntimeDispatchDependencies&
autodll_runtime_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_runtime_dispatch_dependencies() noexcept {
  dependencies = {};
}

std::uint32_t __cdecl notify_autodll_thread_with_payload(
    void* payload) noexcept {
  return dependencies.notify_thread_event(payload, 1, 0);
}

std::uint32_t __cdecl notify_autodll_empty_thread() noexcept {
  return dependencies.notify_thread_event(nullptr, 0, 1);
}

std::uint32_t invoke_autodll_callback_range(
    AutoDllCallback* begin, AutoDllCallback* end) noexcept {
  auto current = reinterpret_cast<std::uintptr_t>(begin);
  const auto limit = reinterpret_cast<std::uintptr_t>(end);
  std::uint32_t result = static_cast<std::uint32_t>(current);
  while (current < limit) {
    const auto callback = *reinterpret_cast<AutoDllCallback*>(current);
    result = callback == nullptr ? 0U : callback();
    current += sizeof(AutoDllCallback);
  }
  return result;
}

std::uint32_t __cdecl classify_autodll_cxx_exception(
    std::uint32_t exception_code, void* exception_record) noexcept {
  if (exception_code != 0xE06D7363U) return 0;
  return dependencies.handle_cxx_exception(exception_code, exception_record);
}

std::uint32_t translate_autodll_exception_code(
    std::uint32_t exception_code) noexcept {
  switch (exception_code) {
    case 0x3A4U: return 0x411U;
    case 0x3A8U: return 0x804U;
    case 0x3B5U: return 0x412U;
    case 0x3B6U: return 0x404U;
    default: return 0;
  }
}

}  // namespace caocao::native
