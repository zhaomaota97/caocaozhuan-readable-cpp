#pragma once

namespace caocao::native {

// Parse the Koeicda command line into optional argv and output buffers. The
// two counters must be valid. This CRT revision has its own first-argument
// quote handling and therefore is not interchangeable with the Main module
// tokenizer. Character counts include every emitted byte, including NULs, and
// DBCS lead/trail pairs are retained as two bytes.
void __cdecl parse_koeicda_command_line(
    char* command, char** argv, char* output, int* argument_count,
    int* character_count) noexcept;

}  // namespace caocao::native
