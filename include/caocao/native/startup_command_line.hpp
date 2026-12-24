#pragma once

#include <cstdint>

namespace caocao::native {

using StartupModulePathEntry = std::uint32_t(__stdcall*)(
    void* module, char* path, std::uint32_t capacity) noexcept;
using StartupCommandTokenizerEntry = void(__cdecl*)(
    char* command, char** argv, char* output,
    int* argument_count, int* character_count) noexcept;
using StartupCommandAllocateEntry = std::uint32_t(__cdecl*)(
    std::uint32_t size) noexcept;
using StartupCommandExitEntry = void(__cdecl*)(
    std::uint32_t message) noexcept;

struct StartupCommandLineDependencies {
  StartupModulePathEntry get_module_file_name;
  StartupCommandTokenizerEntry tokenize;
  StartupCommandAllocateEntry allocate;
  StartupCommandExitEntry terminate;
  char** command_line;
  char** module_path;
  char* module_path_buffer;
  std::uint32_t module_path_capacity;
  char*** argument_vector;
  int* argument_count_without_program;
};

StartupCommandLineDependencies& startup_command_line_dependencies() noexcept;
void reset_startup_command_line_dependencies() noexcept;

// Install the raw command line supplied by the process entry.
void set_startup_command_line(char* command) noexcept;

const char* startup_module_path() noexcept;
char** startup_argument_vector() noexcept;
int startup_argument_count_without_program() noexcept;

// Capture the current executable path, use the process command line when it is
// nonempty and otherwise fall back to that path, measure the tokenized output,
// allocate the argv pointer table followed by the byte arena in one block, and
// tokenize the same source into that block. Publish the pointer table and the
// argument count excluding the program name. Allocation failure requests
// runtime message 8.
void __cdecl initialize_startup_command_line() noexcept;

}  // namespace caocao::native
