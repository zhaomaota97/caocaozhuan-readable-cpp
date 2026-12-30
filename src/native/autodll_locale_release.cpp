#include <caocao/native/autodll_locale_release.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_locale_cleanup.hpp>
#include <caocao/native/autodll_free.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

namespace caocao::native {
namespace {

void __cdecl release_monetary_data(void* shared) noexcept {
  release_autodll_locale_monetary_data(
      static_cast<const std::uint8_t*>(shared));
}

void __cdecl release_numeric_data(void* shared) noexcept {
  release_autodll_locale_numeric_data(
      static_cast<const void* const*>(shared));
}

void __cdecl release_time_data(AutoDllLocaleTimeData* time) noexcept {
  release_autodll_locale_time_data(
      reinterpret_cast<const std::uint8_t*>(time));
}

AutoDllLocaleReleaseDependencies make_default_dependencies() noexcept {
  return {
      &free_autodll_block,
      &release_monetary_data,
      &release_numeric_data,
      &release_time_data,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
  };
}

AutoDllLocaleReleaseDependencies dependencies = make_default_dependencies();

constexpr std::uintptr_t kNativeDefaultTimePreferredAddress = 0x1000A474U;
constexpr std::uintptr_t kNativeDefaultSharedPreferredAddress = 0x1000A478U;
constexpr std::uintptr_t kNativeDefaultCategoryPreferredAddress = 0x1000A5BCU;
constexpr std::uintptr_t kNativeDefaultMonetaryPreferredAddress = 0x1000A5C0U;
constexpr std::uintptr_t kNativeDefaultNumericPreferredAddress = 0x1000A5C4U;
void* resolved_default(
    void* configured, std::uintptr_t native_global) noexcept {
  if (configured != nullptr || !native_image_is_mapped()) return configured;
  return *reinterpret_cast<void**>(native_global);
}

}  // namespace

AutoDllLocaleReleaseDependencies&
autodll_locale_release_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_locale_release_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

void __cdecl release_autodll_locale_information(AutoDllLocaleInfo* info) noexcept {
  auto* const default_shared =
      resolved_default(dependencies.default_shared, autodll_native_address(kNativeDefaultSharedPreferredAddress));
  auto* const default_numeric =
      resolved_default(dependencies.default_numeric, autodll_native_address(kNativeDefaultNumericPreferredAddress));
  auto* const default_monetary =
      resolved_default(dependencies.default_monetary, autodll_native_address(kNativeDefaultMonetaryPreferredAddress));
  auto* const default_category =
      resolved_default(dependencies.default_category, autodll_native_address(kNativeDefaultCategoryPreferredAddress));
  auto* const default_time =
      resolved_default(dependencies.default_time, autodll_native_address(kNativeDefaultTimePreferredAddress));

  if (info->shared != default_shared &&
      info->shared != nullptr && *info->marker == 0U) {
    if (info->monetary_marker != nullptr &&
        *info->monetary_marker == 0U &&
        info->monetary_marker != default_monetary) {
      dependencies.free_memory(info->monetary_marker);
      dependencies.release_monetary(info->shared);
    }
    if (info->numeric_marker != nullptr &&
        *info->numeric_marker == 0U &&
        info->numeric_marker != default_numeric) {
      dependencies.free_memory(info->numeric_marker);
      dependencies.release_numeric(info->shared);
    }
    dependencies.free_memory(info->marker);
    dependencies.free_memory(info->shared);
  }

  if (info->category_marker != default_category &&
      info->category_marker != nullptr && *info->category_marker == 0U) {
    dependencies.free_memory(info->category_marker);
    dependencies.free_memory(
        reinterpret_cast<void*>(info->category_tail - 0xFEU));
  }

  if (info->time != default_time && info->time != nullptr) {
    auto* time = static_cast<AutoDllLocaleTimeData*>(info->time);
    if (time->reference_marker == 0U) {
      dependencies.release_time(time);
      dependencies.free_memory(info->time);
    }
  }

  dependencies.free_memory(info);
}

}  // namespace caocao::native
