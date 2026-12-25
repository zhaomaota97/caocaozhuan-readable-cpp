#include "support/autodll_thread_cleanup_fixture.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <caocao/native/autodll_thread_record.hpp>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

int released_records = 0;

void __cdecl record_free(void*) noexcept {
  ++released_records;
}

void __cdecl ignore_lock(int) noexcept {}

bool production_cleanup_is_wired() {
  using namespace caocao::native;

  const auto index = ::FlsAlloc(nullptr);
  if (index == FLS_OUT_OF_INDEXES) return false;
  auto* const record = static_cast<AutoDllThreadRecord*>(
      std::calloc(1U, sizeof(AutoDllThreadRecord)));
  if (record == nullptr || ::FlsSetValue(index, record) == FALSE) {
    std::free(record);
    ::FlsFree(index);
    return false;
  }

  reset_autodll_thread_cleanup_dependencies();
  auto& cleanup = autodll_thread_cleanup_dependencies();
  std::int32_t cleanup_index = static_cast<std::int32_t>(index);
  cleanup.fls_index = &cleanup_index;

  reset_autodll_thread_record_release_dependencies();
  auto& release = autodll_thread_record_release_dependencies();
  release.free_memory = &record_free;
  release.lock = &ignore_lock;
  release.unlock = &ignore_lock;

  released_records = 0;
  cleanup_autodll_thread_data(record);
  const bool cleared = ::FlsGetValue(index) == nullptr;
  std::free(record);
  ::FlsFree(index);
  reset_autodll_thread_cleanup_dependencies();
  reset_autodll_thread_record_release_dependencies();
  return cleared && released_records != 0;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_thread_cleanup_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 5U) return 3;
  const std::array<std::string, 5> expected = {
      "name=disabled trace= index=-1",
      "name=implicit-current trace=get:4;cleanup:implicit;set:4:null; index=4",
      "name=explicit-current trace=cleanup:explicit;set:9:null; index=9",
      "name=implicit-empty trace=get:2;cleanup:null;set:2:null; index=2",
      "name=disabled-explicit trace= index=-1",
  };
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    if (actual != expected[index]) {
      std::cerr << "vector " << vectors[index].name << "\nexpected: "
                << expected[index] << "\nactual:   " << actual << '\n';
      return 4;
    }
  }
  if (!production_cleanup_is_wired()) return 5;
  return 0;
}
