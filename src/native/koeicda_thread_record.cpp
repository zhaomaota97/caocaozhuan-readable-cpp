#include <caocao/native/koeicda_thread_record.hpp>

#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/koeicda_runtime.hpp>
#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kDefaultInitializerPreferredAddress = 0x10008070U;
constexpr std::uintptr_t kStaticTemporaryReferencePreferredAddress = 0x10008DD0U;
constexpr std::uintptr_t kStaticLocaleInformationPreferredAddress = 0x100082B8U;

void* default_initializer_address() noexcept {
  return reinterpret_cast<void*>(
      koeicda_native_address(kDefaultInitializerPreferredAddress));
}

void* static_temporary_reference() noexcept {
  return *reinterpret_cast<void**>(
      koeicda_native_address(kStaticTemporaryReferencePreferredAddress));
}

auto static_locale_address() noexcept {
  return reinterpret_cast<KoeicdaLocaleInfo*>(
      koeicda_native_address(kStaticLocaleInformationPreferredAddress));
}

void release_owned_pointer(void* pointer) noexcept {
  if (pointer != nullptr) {
    koeicda_thread_record_dependencies().free_memory(pointer);
  }
}

KoeicdaThreadRecordDependencies make_default_dependencies() noexcept {
  auto& crt = koeicda_crt_dependencies();
  auto& runtime = koeicda_runtime_dependencies();
  return {
      crt.free_memory,
      runtime.lock,
      runtime.unlock,
      &release_locale_information,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
  };
}

KoeicdaThreadRecordDependencies dependencies = make_default_dependencies();

KoeicdaLocaleInfo* resolved_default_locale(
    const KoeicdaThreadRecordDependencies& hooks) noexcept {
  if (hooks.default_locale_information == nullptr &&
      native_image_is_mapped()) {
    return static_cast<KoeicdaLocaleInfo*>(
        const_cast<void*>(koeicda_locale_defaults().thread));
  }
  return hooks.default_locale_information;
}

void* resolved_default_initializer(
    const KoeicdaThreadRecordDependencies& hooks) noexcept {
  if (hooks.default_initializer_address == nullptr &&
      native_image_is_mapped()) {
    return default_initializer_address();
  }
  return hooks.default_initializer_address;
}

void* resolved_static_temporary_reference(
    const KoeicdaThreadRecordDependencies& hooks) noexcept {
  if (hooks.static_temporary_reference == nullptr) {
    return native_image_is_mapped()
               ? static_temporary_reference()
               : static_cast<void*>(koeicda_multibyte_cache_block_value());
  }
  return hooks.static_temporary_reference;
}

KoeicdaLocaleInfo* resolved_static_locale(
    const KoeicdaThreadRecordDependencies& hooks) noexcept {
  if (hooks.static_locale_information == nullptr &&
      native_image_is_mapped()) {
    return static_locale_address();
  }
  return hooks.static_locale_information;
}

void decrement_if_present(std::uint32_t* pointer) noexcept {
  if (pointer != nullptr) --*pointer;
}

void release_temporary_reference(KoeicdaThreadRecord* record) noexcept {
  auto* reference = record->temporary_reference;
  if (reference == nullptr) return;
  if (--*reference != 0U) return;
  if (reference == resolved_static_temporary_reference(dependencies)) return;
  dependencies.free_memory(reference);
}

void release_locale_reference(KoeicdaThreadRecord* record) noexcept {
  auto* locale = record->locale_information;
  if (locale == nullptr) return;

  --locale->reference_count;
  decrement_if_present(locale->marker);
  decrement_if_present(reinterpret_cast<std::uint32_t*>(locale->monetary));
  decrement_if_present(reinterpret_cast<std::uint32_t*>(locale->numeric));
  decrement_if_present(reinterpret_cast<std::uint32_t*>(locale->category));
  --locale->time_reference->reference_marker;

  if (locale == resolved_default_locale(dependencies)) return;
  if (locale == resolved_static_locale(dependencies)) return;
  if (locale->reference_count != 0U) return;
  dependencies.release_locale_information(locale);
}

}  // namespace

KoeicdaThreadRecordDependencies&
koeicda_thread_record_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_thread_record_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

void __stdcall release_thread_record(KoeicdaThreadRecord* record) noexcept {
  if (record == nullptr) return;

  release_owned_pointer(record->owned_24);
  release_owned_pointer(record->owned_2c);
  release_owned_pointer(record->owned_34);
  release_owned_pointer(record->owned_3c);
  release_owned_pointer(record->owned_44);
  release_owned_pointer(record->owned_48);
  if (record->initializer_address !=
      resolved_default_initializer(dependencies)) {
    dependencies.free_memory(record->initializer_address);
  }

  dependencies.lock(13);
  release_temporary_reference(record);
  dependencies.unlock(13);

  dependencies.lock(12);
  release_locale_reference(record);
  dependencies.unlock(12);

  dependencies.free_memory(record);
}

}  // namespace caocao::native
