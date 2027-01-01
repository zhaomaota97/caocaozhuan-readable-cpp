#pragma once

#include <cstdint>

namespace caocao::native {

using KoeicdaModulePathEntry = std::uint32_t(__stdcall*)(
    void* module, char* path, std::uint32_t capacity) noexcept;
using KoeicdaMallocEntry = void*(__cdecl*)(std::uint32_t size) noexcept;
using KoeicdaCommandLineParseEntry = void(__cdecl*)(
    char* command, char** argv, char* output, int* argument_count,
    int* character_count) noexcept;

struct KoeicdaCommandLineState {
  std::uint32_t* multibyte_initialized;
  std::uint8_t* startup_compatibility_state;
  char** process_command_line;
  char** module_path;
  char* module_path_buffer;
  std::uint32_t module_path_capacity;
  char*** argument_vector;
  int* argument_count_without_program;
};

struct KoeicdaCommandLineDependencies {
  KoeicdaModulePathEntry get_module_file_name;
  KoeicdaMallocEntry allocate;
  KoeicdaCommandLineParseEntry parse;
  KoeicdaCommandLineState state;
};

KoeicdaCommandLineDependencies& koeicda_command_line_dependencies() noexcept;
void reset_koeicda_command_line_dependencies() noexcept;
char** koeicda_command_line_fallback_storage() noexcept;

// Parse the Koeicda command line into optional argv and output buffers. The
// two counters must be valid. This CRT revision has its own first-argument
// quote handling and therefore is not interchangeable with the Main module
// tokenizer. Character counts include every emitted byte, including NULs, and
// DBCS lead/trail pairs are retained as two bytes.
void __cdecl parse_koeicda_command_line(
    char* command, char** argv, char* output, int* argument_count,
    int* character_count) noexcept;

// Native entry 0x10001E7D. Ensure the multibyte table is initialized, reset
// the startup compatibility byte, capture the module path, choose the process
// command line unless it is null or empty, measure the native tokenization,
// allocate the argv pointer table followed by the string arena in one block,
// tokenize again into that block, and publish the argument table and count.
// Allocation failure returns minus one without publishing either result.
int __cdecl initialize_koeicda_argument_vector() noexcept;

}  // namespace caocao::native
