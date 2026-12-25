#include <caocao/native/autodll_thread_cleanup.hpp>

#include <caocao/native/autodll_thread_record.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

std::int32_t default_fls_index = -1;

void* __stdcall default_get_value(std::uint32_t index) noexcept {
  return ::FlsGetValue(index);
}

void __stdcall default_cleanup(void* data) noexcept {
  release_autodll_thread_record(static_cast<AutoDllThreadRecord*>(data));
}

std::uint32_t __stdcall default_set_value(
    std::uint32_t index, void* value) noexcept {
  return ::FlsSetValue(index, value);
}

const AutoDllThreadCleanupDependencies kDefaultDependencies = {
    &default_fls_index,
    &default_get_value,
    &default_cleanup,
    &default_set_value,
};

AutoDllThreadCleanupDependencies dependencies = kDefaultDependencies;

}  // namespace

AutoDllThreadCleanupDependencies&
autodll_thread_cleanup_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_thread_cleanup_dependencies() noexcept {
  default_fls_index = -1;
  dependencies = kDefaultDependencies;
}

void __cdecl cleanup_autodll_thread_data(void* data) noexcept {
  const auto index = *dependencies.fls_index;
  if (index == -1) return;
  if (data == nullptr) {
    data = dependencies.get_value(static_cast<std::uint32_t>(index));
  }
  dependencies.cleanup(data);
  dependencies.set_value(static_cast<std::uint32_t>(index), nullptr);
}

}  // namespace caocao::native
