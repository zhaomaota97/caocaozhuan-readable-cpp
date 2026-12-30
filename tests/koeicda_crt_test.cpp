#include "support/koeicda_crt_fixture.hpp"

#include <caocao/native/koeicda_runtime.hpp>
#include <array>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <windows.h>

namespace {

bool production_crt_defaults_are_wired() {
  using namespace caocao::native;
  reset_koeicda_crt_dependencies();
  reset_koeicda_runtime_dependencies();
  auto& hooks = koeicda_crt_dependencies();

  if (initialize_runtime_heap(1) == 0) return false;

  CRITICAL_SECTION section{};
  if (hooks.initialize_critical_section(&section, 0xFA0U) == 0) return false;
  hooks.enter_critical_section(&section);
  hooks.leave_critical_section(&section);
  hooks.delete_critical_section(&section);

  CRITICAL_SECTION compatibility_section{};
  if (hooks.initialize_critical_section_without_spin(
          &compatibility_section, 0x12345678U) == 0) {
    return false;
  }
  hooks.enter_critical_section(&compatibility_section);
  hooks.leave_critical_section(&compatibility_section);
  hooks.delete_critical_section(&compatibility_section);

  hooks.set_last_error(0xA1B2C3D4U);
  if (hooks.get_last_error() != 0xA1B2C3D4U) return false;
  hooks.set_last_error(0);
  if (hooks.get_current_thread_id() != ::GetCurrentThreadId()) return false;

  constexpr char module_name[] = {
      'k', 'e', 'r', 'n', 'e', 'l', '3', '2', '.', 'd', 'l', 'l', 0};
  constexpr char procedure_name[] = {'F', 'l', 's', 'A', 'l', 'l', 'o', 'c', 0};
  void* kernel32 = hooks.load_runtime_module(module_name);
  if (kernel32 == nullptr ||
      hooks.resolve_runtime_procedure(kernel32, procedure_name) == nullptr) {
    return false;
  }
  const auto tls_index = hooks.tls_alloc();
  if (tls_index == 0xFFFFFFFFU) return false;
  int tls_value = 1;
  if (hooks.tls_set(tls_index, &tls_value) == 0 ||
      hooks.tls_get(tls_index) != &tls_value) {
    return false;
  }
  if (hooks.tls_set(tls_index, nullptr) == 0) return false;
  hooks.tls_index = tls_index;
  auto* const thread_record = hooks.get_thread_data();
  if (thread_record == nullptr ||
      thread_record->thread_id != ::GetCurrentThreadId() ||
      thread_record->thread_handle != 0xFFFFFFFFU ||
      thread_record->random_seed != 1U ||
      hooks.tls_get(tls_index) != thread_record) {
    return false;
  }
  hooks.tls_set(tls_index, nullptr);
  hooks.free_thread_data(thread_record);
  hooks.tls_index = 0xFFFFFFFFU;
  hooks.tls_free(tls_index);

  const auto private_request = hooks.small_block_heap.region_size + 0x100U;
  void* const private_malloc = hooks.allocate_memory(private_request);
  void* const private_calloc = hooks.calloc_memory(1U, private_request);
  if (private_malloc == nullptr || private_calloc == nullptr ||
      ::HeapValidate(static_cast<HANDLE>(hooks.heap_handle), 0,
                     private_malloc) == FALSE ||
      ::HeapValidate(static_cast<HANDLE>(hooks.heap_handle), 0,
                     private_calloc) == FALSE) {
    return false;
  }
  if (static_cast<unsigned char*>(private_calloc)[0] != 0U ||
      static_cast<unsigned char*>(
          private_calloc)[private_request - 1U] != 0U) {
    return false;
  }
  hooks.free_memory(private_malloc);
  hooks.free_memory(private_calloc);

  alignas(4) std::array<std::uint8_t, 0x14> small_block_descriptor{};
  constexpr std::uint32_t small_block_base = 0x00200000U;
  std::memcpy(small_block_descriptor.data() + 0x0C,
              &small_block_base, sizeof(small_block_base));
  auto& runtime = koeicda_runtime_dependencies();
  const auto previous_small_blocks = runtime.small_blocks;
  runtime.small_blocks = {1U, small_block_descriptor.data()};
  const bool found_descriptor =
      hooks.find_small_block(small_block_base + 0x1234U) ==
      small_block_descriptor.data();
  runtime.small_blocks = previous_small_blocks;
  if (!found_descriptor) {
    return false;
  }

  void* produced_heap = hooks.create_heap(1U, 0x1000U, 0U);
  if (produced_heap == nullptr) return false;
  void* heap_block = hooks.heap_allocate(produced_heap, 0U, 16U);
  if (heap_block == nullptr) return false;
  heap_block = hooks.heap_reallocate(produced_heap, 0U, heap_block, 32U);
  if (heap_block == nullptr ||
      hooks.free_heap(produced_heap, 0U, heap_block) == 0 ||
      hooks.destroy_heap(produced_heap) == 0) {
    return false;
  }

  void* virtual_block = hooks.virtual_allocate(
      nullptr, 0x10000U, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (virtual_block == nullptr ||
      hooks.virtual_free(virtual_block, 0U, MEM_RELEASE) == 0) {
    return false;
  }

  OSVERSIONINFOA version{};
  version.dwOSVersionInfoSize = sizeof(version);
#pragma warning(push)
#pragma warning(disable : 4996)
  const bool version_available = ::GetVersionExA(&version) != 0;
#pragma warning(pop)
  const std::uint32_t expected_heap_type =
      version_available &&
              version.dwPlatformId == VER_PLATFORM_WIN32_NT &&
              version.dwMajorVersion > 4U
          ? 1U
          : 3U;
  if (hooks.select_heap_type() != expected_heap_type) return false;

  terminate_runtime_heap();
  reset_koeicda_crt_dependencies();
  reset_koeicda_runtime_dependencies();
  return true;
}

}  // namespace

int main() {
  using namespace koeicda_crt_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/koeicda_crt.tsv");
  if (vectors.empty()) return 2;
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << "\nactual:   " << actual
                << "\nexpected: " << vector.expected << '\n';
      return 1;
    }
  }
  caocao::native::run_c_initializer_finalizer();
  if (!production_crt_defaults_are_wired()) return 3;
  alignas(8) unsigned char compatibility_section[0x18]{};
  if (caocao::native::initialize_critical_section_without_spin(
          compatibility_section, 0x12345678U) != 1) {
    std::cerr << "FAILED: critical-section compatibility wrapper\n";
    return 4;
  }
  auto& dependencies = caocao::native::koeicda_crt_dependencies();
  if (caocao::native::initialize_runtime_heap(1) == 0) return 5;
  dependencies.tls_index = 0xFFFFFFFFU;
  auto* dynamic_section =
      dependencies.allocate_memory(
          caocao::native::KoeicdaCrtLockStorage::slot_size);
  if (dynamic_section == nullptr ||
      dependencies.initialize_critical_section(dynamic_section, 0xFA0U) == 0) {
    return 5;
  }
  dependencies.lock_table[0] = {dynamic_section, 0U};
  dependencies.lock_table[1] = {compatibility_section, 1U};
  caocao::native::terminate_thread_local_state();
  if (dependencies.lock_table[0].critical_section != nullptr ||
      dependencies.lock_table[1].critical_section != compatibility_section) {
    // Keep the existing teardown assertion separate from the CRT defaults.
    std::cerr << "FAILED: production lock-table teardown wiring\n";
    return 4;
  }
  caocao::native::terminate_runtime_heap();
  caocao::native::reset_koeicda_crt_dependencies();
  caocao::native::reset_koeicda_runtime_dependencies();
  std::cout << "Koeicda CRT wrapper tests passed\n";
  return 0;
}
