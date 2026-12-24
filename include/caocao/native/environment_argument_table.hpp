#pragma once

#include <cstdint>

namespace caocao::native {

using EnvironmentArgumentAllocateEntry = std::uint32_t(__cdecl*)(
    std::uint32_t size) noexcept;
using EnvironmentArgumentFreeEntry = void(__cdecl*)(
    std::uint32_t block) noexcept;
using EnvironmentArgumentExitEntry = void(__cdecl*)(
    std::uint32_t message) noexcept;

struct EnvironmentArgumentTableDependencies {
  char** environment_block;
  char*** argument_table;
  EnvironmentArgumentAllocateEntry allocate;
  EnvironmentArgumentFreeEntry release;
  EnvironmentArgumentExitEntry terminate;
};

EnvironmentArgumentTableDependencies&
environment_argument_table_dependencies() noexcept;
void reset_environment_argument_table_dependencies() noexcept;

// Install the raw environment block produced by the startup environment-string
// conversion.
void set_environment_string_block(char* block) noexcept;

// Return the current argument vector built from the environment block.
char** environment_argument_table() noexcept;

// Count visible environment entries, allocate one pointer slot per entry plus
// the terminating null slot, copy each complete visible entry into its own
// allocation, then release the original environment block and clear its global
// pointer. Entries whose first byte is '=' are skipped without allocation.
// Allocation failure requests runtime message 9.
void __cdecl build_environment_argument_table() noexcept;

}  // namespace caocao::native
