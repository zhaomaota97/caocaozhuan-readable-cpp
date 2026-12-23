#pragma once

namespace caocao::native {

// Tokenize a native command line using the shipped CRT rules. The command is
// read as bytes and never modified. argv and output are optional, but both
// counters must be valid. Every emitted byte, including each terminating NUL,
// increments character_count. argument_count starts at one for the program
// name and is incremented once more at completion. A null argv receives no
// pointer list; a null output receives no bytes but the same counts.
void __cdecl tokenize_native_command_line(
    char* command, char** argv, char* output, int* argument_count,
    int* character_count) noexcept;

}  // namespace caocao::native
