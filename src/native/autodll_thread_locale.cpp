#include <caocao/native/autodll_thread_locale.hpp>

#include <caocao/native/autodll_locale_release.hpp>
#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

namespace caocao::native {
namespace {

AutoDllLocaleTimeData default_time_storage{};
AutoDllLocaleInfo default_locale_storage{};
constexpr std::uintptr_t kStaticLocaleInformationPreferredAddress = 0x100092E8U;
constexpr std::uintptr_t kDefaultLocaleInformationPreferredAddress = 0x1000933CU;

struct DefaultLocaleStateInitializer {
  DefaultLocaleStateInitializer() noexcept {
    default_locale_storage.time_reference = &default_time_storage;
  }
};

DefaultLocaleStateInitializer default_locale_state_initializer{};

AutoDllThreadLocaleDependencies make_default_dependencies() noexcept {
  return {
      &get_or_create_autodll_thread_record,
      &release_autodll_locale_information,
      nullptr,
      nullptr,
  };
}

AutoDllThreadLocaleDependencies dependencies = make_default_dependencies();

void increment_if_present(std::uint32_t* pointer) noexcept {
  if (pointer != nullptr) ++*pointer;
}

void decrement_if_present(std::uint32_t* pointer) noexcept {
  if (pointer != nullptr) --*pointer;
}

void decrement_locale_references(AutoDllLocaleInfo* locale) noexcept {
  --locale->reference_count;
  decrement_if_present(locale->marker);
  decrement_if_present(locale->monetary_marker);
  decrement_if_present(locale->numeric_marker);
  decrement_if_present(locale->category_marker);
  --locale->time_reference->reference_marker;
}

void increment_locale_references(AutoDllLocaleInfo* locale) noexcept {
  ++locale->reference_count;
  increment_if_present(locale->marker);
  increment_if_present(locale->monetary_marker);
  increment_if_present(locale->numeric_marker);
  increment_if_present(locale->category_marker);
  ++locale->time_reference->reference_marker;
}

AutoDllLocaleInfo* default_locale_information(
    const AutoDllThreadLocaleDependencies& hooks) noexcept {
  if (hooks.default_locale_information == nullptr &&
      native_image_is_mapped()) {
    return *reinterpret_cast<AutoDllLocaleInfo**>(autodll_native_address(
        kDefaultLocaleInformationPreferredAddress));
  }
  return hooks.default_locale_information;
}

AutoDllLocaleInfo* static_locale_information(
    const AutoDllThreadLocaleDependencies& hooks) noexcept {
  if (hooks.static_locale_information == nullptr &&
      native_image_is_mapped()) {
    return reinterpret_cast<AutoDllLocaleInfo*>(autodll_native_address(
        kStaticLocaleInformationPreferredAddress));
  }
  return hooks.static_locale_information;
}

}  // namespace

AutoDllThreadLocaleDependencies&
autodll_thread_locale_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_thread_locale_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

AutoDllLocaleInfo* __cdecl restore_autodll_thread_locale() noexcept {
  auto* record = dependencies.get_thread_record();
  auto* old_locale = record->locale_information;
  auto* const replacement = default_locale_information(dependencies);
  if (old_locale == replacement) {
    return record->locale_information;
  }

  if (old_locale != nullptr) decrement_locale_references(old_locale);

  record->locale_information = replacement;
  increment_locale_references(replacement);

  if (old_locale != nullptr && old_locale->reference_count == 0U &&
      old_locale != static_locale_information(dependencies)) {
    dependencies.release_locale(old_locale);
  }
  return record->locale_information;
}

}  // namespace caocao::native
