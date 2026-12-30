#include "support/autodll_runtime_support_fixture.hpp"

#include <caocao/native/autodll_calloc.hpp>
#include <caocao/native/autodll_free.hpp>
#include <caocao/native/autodll_runtime_allocator.hpp>
#include <caocao/native/autodll_thread_record.hpp>

#include <iostream>

namespace {

bool production_dependency_graph_is_wired() {
  using namespace caocao::native;
  reset_autodll_runtime_dependencies();
  reset_autodll_runtime_allocator_dependencies();
  reset_autodll_thread_record_dependencies();
  reset_autodll_thread_record_release_dependencies();

  const auto& runtime = autodll_runtime_dependencies();
  const auto& allocator = autodll_runtime_allocator_dependencies();
  const auto& thread_record = autodll_thread_record_dependencies();
  const auto& thread_release = autodll_thread_record_release_dependencies();
  const bool wired = runtime.state != nullptr &&
      runtime.allocate_memory == &allocate_autodll_runtime_block &&
      runtime.get_thread_data != nullptr &&
      runtime.initialize_runtime_part != nullptr &&
      runtime.new_handler_mode != nullptr &&
      allocator.enter_lock != nullptr && allocator.special_allocate != nullptr &&
      allocator.heap_allocate != nullptr && allocator.release_lock != nullptr &&
      thread_record.calloc_record == &allocate_autodll_zeroed_block &&
      thread_release.free_memory == &free_autodll_block;
  if (!wired) {
    std::cerr << "production runtime graph is incomplete\n";
    std::cerr << "  runtime allocate=" << (runtime.allocate_memory != nullptr)
              << " thread=" << (runtime.get_thread_data != nullptr)
              << " initialize=" << (runtime.initialize_runtime_part != nullptr)
              << " allocator="
              << (allocator.enter_lock != nullptr &&
                  allocator.special_allocate != nullptr &&
                  allocator.heap_allocate != nullptr &&
                  allocator.release_lock != nullptr)
              << " calloc="
              << (thread_record.calloc_record ==
                  &allocate_autodll_zeroed_block)
              << " release-free="
              << (thread_release.free_memory == &free_autodll_block)
              << '\n';
  }
  return wired;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  if (!production_dependency_graph_is_wired()) return 1;
  using namespace autodll_runtime_support_test_support;
  for (const auto& vector : load_vectors(argv[1])) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << '\n';
      std::cerr << "actual: " << actual << '\n';
      std::cerr << "expected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "AutoDLL runtime support tests passed\n";
  return 0;
}
