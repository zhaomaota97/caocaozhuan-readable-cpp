#pragma once

#include <cstdint>

namespace caocao::native {

struct AutoDllRuntimeRecord {
  std::uint32_t field_0;
  std::uint32_t field_1;
  std::uint32_t field_2;
  std::uint32_t base_address;
  std::uint32_t field_4;
};

using AutoDllExceptionStatusQuery = std::uint32_t(__cdecl*)(std::uint32_t);
using AutoDllCookieFailureReporter = void(__cdecl*)();

struct AutoDllRuntimeQueryState {
  std::uint32_t startup_mode;
  std::uint32_t runtime_version;
  std::uint32_t record_count;
  AutoDllRuntimeRecord* records;
  std::uint32_t expected_cookie;
};

struct AutoDllRuntimeQueryDependencies {
  AutoDllRuntimeQueryState* state;
  AutoDllExceptionStatusQuery query_exception_status;
  AutoDllCookieFailureReporter report_cookie_failure;
  std::uint32_t object_vtable;
};

AutoDllRuntimeQueryDependencies& autodll_runtime_query_dependencies() noexcept;
void reset_autodll_runtime_query_dependencies() noexcept;
std::uint32_t& autodll_expected_cookie_fallback() noexcept;
std::uint32_t __cdecl initialize_autodll_security_cookie() noexcept;

std::uint32_t __cdecl select_autodll_startup_mode() noexcept;
void __cdecl initialize_autodll_object(void* object) noexcept;
AutoDllRuntimeRecord* __cdecl find_autodll_containing_record(
    std::uint32_t address) noexcept;
void __fastcall verify_autodll_security_cookie(
    const void* cookie) noexcept;
// Historical recovery names retained for manifest compatibility. Assembly
// 0x10002AA5 wraps 0x10002A6D/0x100029C5: it locks slot 8, appends the handler
// to the CRT exit chain and returns zero on success or 0xFFFFFFFF on failure.
std::uint32_t __cdecl convert_autodll_exception_status(
    std::uint32_t exception_code) noexcept;
std::uint32_t __cdecl query_autodll_exception_status_under_lock(
    std::uint32_t exception_code) noexcept;

}  // namespace caocao::native
