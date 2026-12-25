#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

using AutoDllArgumentInitializer = std::uint32_t(__cdecl*)(std::uint32_t);
using AutoDllInitializer = std::uint32_t(__cdecl*)();
using AutoDllExceptionStatusConverter =
    std::uint32_t(__cdecl*)(std::uint32_t);

// AutoDLL stores its CRT initializer callbacks in two adjacent pointer ranges.
// The first range stops at the first nonzero result. The second range is run
// unconditionally and its callback results are ignored.
struct AutoDllInitializerTableState {
  AutoDllArgumentInitializer argument_initializer;
  std::array<AutoDllInitializer, 3> first_initializers;
  std::array<AutoDllInitializer, 2> second_initializers;
};

struct AutoDllInitializerTableDependencies {
  AutoDllInitializerTableState* state;
  // 0x10002AA5 is the CRT _onexit wrapper despite its historical recovered
  // name; the initializer table registers 0x1000224A through this callback.
  AutoDllExceptionStatusConverter convert_exception_status;
};

AutoDllInitializerTableDependencies&
autodll_initializer_table_dependencies() noexcept;
void reset_autodll_initializer_table_dependencies() noexcept;

std::uint32_t __cdecl run_autodll_initializer_tables(
    std::uint32_t argument) noexcept;

}  // namespace caocao::native
