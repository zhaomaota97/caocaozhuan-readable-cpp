#include "support/koeicda_runtime_fixture.hpp"

#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/koeicda_runtime.hpp>
#include <caocao/native/koeicda_realloc.hpp>

#include <iostream>
#include <string>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

bool verify_default_dependency_wiring() {
  using namespace caocao::native;
  reset_koeicda_crt_dependencies();
  reset_koeicda_runtime_dependencies();
  reset_koeicda_realloc_dependencies();
  if (initialize_runtime_heap(1) == 0) return false;

  if (set_multibyte_code_page(936) != 0) return false;

  constexpr std::uint32_t allocation_size = 0x40U;
  void* const allocation = malloc_with_runtime_new_mode(allocation_size);
  if (allocation == nullptr) return false;
  if (koeicda_memory_size(allocation) < allocation_size) {
    koeicda_runtime_dependencies().free(allocation);
    return false;
  }
  koeicda_runtime_dependencies().free(allocation);

  auto& heap_dependencies = koeicda_runtime_dependencies();
  void* resized = heap_dependencies.reallocate(nullptr, allocation_size);
  const HANDLE private_heap =
      static_cast<HANDLE>(koeicda_crt_dependencies().heap_handle);
  if (resized == nullptr ||
      ::HeapValidate(private_heap, 0, resized) == FALSE) {
    heap_dependencies.free(resized);
    return false;
  }
  resized = heap_dependencies.reallocate(resized, allocation_size * 4U);
  if (resized == nullptr ||
      ::HeapValidate(private_heap, 0, resized) == FALSE) {
    heap_dependencies.free(resized);
    return false;
  }
  heap_dependencies.free(resized);

  if (initialize_onexit_storage() != 0) return false;
  for (std::uint32_t index = 1; index <= 96; ++index) {
    if (append_onexit_handler(index) != index) return false;
  }
  auto& runtime = koeicda_runtime_dependencies();
  koeicda_free(runtime.multibyte_cache.block);
  runtime.multibyte_cache.block = nullptr;
  terminate_runtime_heap();
  reset_koeicda_crt_dependencies();
  reset_koeicda_runtime_dependencies();
  reset_koeicda_realloc_dependencies();
  return true;
}

}  // namespace

int main() {
  using namespace koeicda_runtime_test_support;
  const auto vectors = load_vectors(
      std::string(CAOCAO_SOURCE_DIR) + "/tests/vectors/koeicda_runtime.tsv");
  if (vectors.empty()) return 2;
  if (!verify_default_dependency_wiring()) return 1;
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << std::endl;
      std::cerr << "actual: " << actual << std::endl;
      std::cerr << "expected: " << vector.expected << std::endl;
      return 1;
    }
  }
  std::cout << "Koeicda runtime wrapper tests passed" << std::endl;
  return 0;
}
