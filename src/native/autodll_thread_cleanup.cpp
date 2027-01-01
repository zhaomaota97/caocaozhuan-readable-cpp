#include <caocao/native/autodll_thread_cleanup.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_thread_record.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeFlsIndexPreferredAddress = 0x10009068U;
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
    autodll_fls_index_fallback_storage(),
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
  if (!native_image_is_mapped()) {
    *autodll_fls_index_fallback_storage() = -1;
  }
  dependencies = kDefaultDependencies;
}

std::int32_t* autodll_thread_cleanup_fls_index_storage() noexcept {
  return dependencies.fls_index == autodll_fls_index_fallback_storage() &&
                 native_image_is_mapped()
             ? reinterpret_cast<std::int32_t*>(autodll_native_address(kNativeFlsIndexPreferredAddress))
             : dependencies.fls_index;
}

void __cdecl cleanup_autodll_thread_data(void* data) noexcept {
  const auto index = *autodll_thread_cleanup_fls_index_storage();
  if (index == -1) return;
  if (data == nullptr) {
    data = dependencies.get_value(static_cast<std::uint32_t>(index));
  }
  dependencies.cleanup(data);
  dependencies.set_value(static_cast<std::uint32_t>(index), nullptr);
}

}  // namespace caocao::native
