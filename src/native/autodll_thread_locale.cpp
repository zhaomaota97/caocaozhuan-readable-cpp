#include <caocao/native/autodll_thread_locale.hpp>

#include <caocao/native/autodll_locale_release.hpp>

namespace caocao::native {
namespace {

AutoDllThreadLocaleDependencies make_default_dependencies() noexcept {
  auto* const static_locale = reinterpret_cast<AutoDllLocaleInfo*>(0x100092E8U);
  return {
      &get_or_create_autodll_thread_record,
      &release_autodll_locale_information,
      static_locale,
      static_locale,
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
  if (old_locale == dependencies.default_locale_information) {
    return record->locale_information;
  }

  if (old_locale != nullptr) decrement_locale_references(old_locale);

  auto* replacement = dependencies.default_locale_information;
  record->locale_information = replacement;
  increment_locale_references(replacement);

  if (old_locale != nullptr && old_locale->reference_count == 0U &&
      old_locale != dependencies.static_locale_information) {
    dependencies.release_locale(old_locale);
  }
  return record->locale_information;
}

}  // namespace caocao::native
