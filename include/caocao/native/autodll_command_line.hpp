#pragma once

#include <cstdint>

namespace caocao::native {

using AutoDllLeadByteEntry = bool(__cdecl*)(std::uint8_t value) noexcept;

struct AutoDllCommandLineParserDependencies {
  AutoDllLeadByteEntry is_lead_byte;
};

AutoDllCommandLineParserDependencies&
autodll_command_line_parser_dependencies() noexcept;
void reset_autodll_command_line_parser_dependencies() noexcept;

// Native entry 0x10001ED6. The shipped function receives the command in EAX,
// the output cursor in ECX and the character-count pointer in ESI; argv and the
// argument-count pointer follow on the stack. This readable entry takes all
// five values explicitly. The first argument omits quotes without processing
// backslashes. Later arguments use the CRT backslash/quoted-quote rules. Every
// emitted byte, including NUL terminators, increments character_count.
void __cdecl parse_autodll_command_line(
    char* command, char** argv, char* output, int* argument_count,
    int* character_count) noexcept;

using AutoDllCharacterStateEntry = std::uint32_t(__cdecl*)() noexcept;
using AutoDllModulePathEntry = std::uint32_t(__stdcall*)(
    void* module, char* path, std::uint32_t capacity) noexcept;
using AutoDllCommandAllocateEntry = void*(__cdecl*)(
    std::uint32_t size) noexcept;
using AutoDllCommandTokenizerEntry = void(__cdecl*)(
    char* command, char** argv, char* output, int* argument_count,
    int* character_count) noexcept;

struct AutoDllCommandLineState {
  std::uint32_t* character_state_initialized;
  std::uint8_t* startup_compatibility_state;
  char** module_path;
  char* module_path_buffer;
  char** process_command_line;
  char*** argument_vector;
  int* argument_count_without_program;
};

struct AutoDllCommandLineDependencies {
  AutoDllCharacterStateEntry initialize_character_state;
  AutoDllModulePathEntry get_module_file_name;
  AutoDllCommandAllocateEntry allocate;
  AutoDllCommandTokenizerEntry tokenize;
  AutoDllCommandLineState state;
};

AutoDllCommandLineDependencies& autodll_command_line_dependencies() noexcept;
void reset_autodll_command_line_dependencies() noexcept;

// Native entry 0x10002042. Initialize the character tables on first use, clear
// the startup compatibility byte, write the current executable path into the
// 0x104-byte module-path buffer, point the module-path global at that buffer,
// and choose the process command line unless it is null or empty. Measure the
// tokenizer result, allocate one block
// containing argv followed by the character arena, tokenize into it, publish
// the table and count excluding the program name, and return zero. Allocation
// failure returns minus one without publishing either result.
int __cdecl initialize_autodll_command_line() noexcept;

}  // namespace caocao::native
