#include <caocao/native/autodll_runtime_queries.hpp>

#include <caocao/native/autodll_locks.hpp>

#include <cstdlib>
#include <cstring>

namespace caocao::native {
namespace {

AutoDllRuntimeQueryState default_state{};

std::uint32_t __cdecl default_exception_status_query(
    std::uint32_t) noexcept {
  return 0;
}

void __cdecl default_cookie_failure_reporter() noexcept {
  std::abort();
}

AutoDllRuntimeQueryDependencies dependencies = {
    &default_state,
    &default_exception_status_query,
    &default_cookie_failure_reporter,
    0,
};

void write_object_word(void* object, std::size_t offset,
                       std::uint32_t value) noexcept {
  std::memcpy(static_cast<unsigned char*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

AutoDllRuntimeQueryDependencies&
autodll_runtime_query_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_runtime_query_dependencies() noexcept {
  default_state = AutoDllRuntimeQueryState{};
  dependencies = {
      &default_state,
      &default_exception_status_query,
      &default_cookie_failure_reporter,
      0,
  };
}

std::uint32_t __cdecl select_autodll_startup_mode() noexcept {
  const auto& state = *dependencies.state;
  return state.startup_mode == 2 && state.runtime_version >= 5 ? 1U : 3U;
}

void __cdecl initialize_autodll_object(void* object) noexcept {
  write_object_word(object, 0x54, dependencies.object_vtable);
  write_object_word(object, 0x14, 1);
}

AutoDllRuntimeRecord* __cdecl find_autodll_containing_record(
    std::uint32_t address) noexcept {
  const auto& state = *dependencies.state;
  for (std::uint32_t index = 0; index < state.record_count; ++index) {
    auto& record = state.records[index];
    if (address - record.base_address < 0x100000U) return &record;
  }
  return nullptr;
}

void __fastcall verify_autodll_security_cookie(
    const void* cookie) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(cookie));
  if (value != dependencies.state->expected_cookie) {
    dependencies.report_cookie_failure();
  }
}

std::uint32_t __cdecl convert_autodll_exception_status(
    std::uint32_t exception_code) noexcept {
  return query_autodll_exception_status_under_lock(exception_code) == 0
             ? 0xFFFFFFFFU
             : 0U;
}

std::uint32_t __cdecl query_autodll_exception_status_under_lock(
    std::uint32_t exception_code) noexcept {
  acquire_autodll_lock_8();
  const auto result = dependencies.query_exception_status(exception_code);
  release_autodll_lock_8();
  return result;
}

}  // namespace caocao::native
