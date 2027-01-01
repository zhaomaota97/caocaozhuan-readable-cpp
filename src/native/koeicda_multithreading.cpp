#include <caocao/native/koeicda_multithreading.hpp>

#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/koeicda_thread_record.hpp>
#include <caocao/native/native_module_addresses.hpp>

namespace caocao::native {
namespace {

constexpr auto kThreadRecordSize = 0x8CU;
constexpr std::uintptr_t kDefaultInitializerPreferredAddress = 0x10008070U;

std::uint32_t __stdcall fallback_fls_alloc(
    KoeicdaFlsDestructor) noexcept {
  return koeicda_crt_dependencies().tls_alloc();
}

void* __stdcall fallback_fls_get_value(std::uint32_t index) noexcept {
  return koeicda_crt_dependencies().tls_get(index);
}

int __stdcall fallback_fls_set_value(
    std::uint32_t index, void* value) noexcept {
  return koeicda_crt_dependencies().tls_set(index, value);
}

void __stdcall fallback_fls_free(std::uint32_t index) noexcept {
  koeicda_crt_dependencies().tls_free(index);
}

KoeicdaMultithreadingDependencies make_default_dependencies() noexcept {
  auto& crt = koeicda_crt_dependencies();
  return {
      &initialize_lock_table,
      &terminate_thread_local_state,
      crt.load_runtime_module,
      crt.resolve_runtime_procedure,
      &koeicda_calloc,
      crt.get_current_thread_id,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      &fallback_fls_alloc,
      &fallback_fls_get_value,
      &fallback_fls_set_value,
      &fallback_fls_free,
      &crt.tls_index,
  };
}

KoeicdaMultithreadingDependencies dependencies =
    make_default_dependencies();

}  // namespace

KoeicdaMultithreadingDependencies&
koeicda_multithreading_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_multithreading_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

int __cdecl initialize_multithreading() noexcept {
  if (dependencies.initialize_locks() == 0) {
    dependencies.terminate_thread_state();
    return 0;
  }

  auto* module = dependencies.load_module("kernel32.dll");
  bool resolved_fls = false;
  if (module != nullptr) {
    dependencies.fls_alloc = reinterpret_cast<KoeicdaFlsAllocEntry>(
        dependencies.resolve_procedure(module, "FlsAlloc"));
    dependencies.fls_get_value = reinterpret_cast<KoeicdaFlsGetEntry>(
        dependencies.resolve_procedure(module, "FlsGetValue"));
    dependencies.fls_set_value = reinterpret_cast<KoeicdaFlsSetEntry>(
        dependencies.resolve_procedure(module, "FlsSetValue"));
    dependencies.fls_free = reinterpret_cast<KoeicdaFlsFreeEntry>(
        dependencies.resolve_procedure(module, "FlsFree"));
    if (dependencies.fls_get_value == nullptr) {
      dependencies.fls_alloc = dependencies.tls_alloc_fallback;
      dependencies.fls_get_value = dependencies.tls_get_value_fallback;
      dependencies.fls_set_value = dependencies.tls_set_value_fallback;
      dependencies.fls_free = dependencies.tls_free_fallback;
    } else {
      resolved_fls = true;
    }
  }

  // The original CRT shares 0x10008968/6C/70 between __mtinit and the
  // thread-record helpers. Only successful kernel32 resolution replaces
  // those slots; the no-FLS path leaves their TLS wrappers intact.
  auto& crt = koeicda_crt_dependencies();
  if (resolved_fls) {
    crt.tls_get = dependencies.fls_get_value;
    crt.tls_set = dependencies.fls_set_value;
    crt.tls_free = dependencies.fls_free;
  }

  auto& tls_index = resolve_koeicda_crt_tls_index(
      dependencies.tls_index);
  tls_index = dependencies.fls_alloc(&release_thread_record);
  if (tls_index == 0xFFFFFFFFU) {
    dependencies.terminate_thread_state();
    return 0;
  }

  auto* record = static_cast<KoeicdaThreadRecord*>(
      dependencies.allocate_record(1U, kThreadRecordSize));
  if (record == nullptr ||
      dependencies.fls_set_value(tls_index, record) == 0) {
    dependencies.terminate_thread_state();
    return 0;
  }

  record->initializer_address =
      reinterpret_cast<void*>(
          koeicda_native_address(kDefaultInitializerPreferredAddress));
  record->random_seed = 1U;
  record->thread_handle |= 0xFFFFFFFFU;
  record->thread_id = dependencies.get_current_thread_id();
  return 1;
}

}  // namespace caocao::native
