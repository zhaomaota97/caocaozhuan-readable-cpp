#include <caocao/native/koeicda_command_line.hpp>

#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

bool is_lead_byte(std::uint8_t value) noexcept {
  return ::IsDBCSLeadByte(static_cast<BYTE>(value)) != FALSE;
}

void append_byte(
    std::uint8_t value, std::uint8_t*& output,
    int* character_count) noexcept {
  ++*character_count;
  if (output != nullptr) {
    *output++ = value;
  }
}

}  // namespace

void __cdecl parse_koeicda_command_line(
    char* command, char** argv, char* output, int* argument_count,
    int* character_count) noexcept {
  auto* cursor = reinterpret_cast<std::uint8_t*>(command);
  auto* out = reinterpret_cast<std::uint8_t*>(output);
  char** argv_cursor = argv;

  *character_count = 0;
  *argument_count = 1;
  if (argv_cursor != nullptr) {
    *argv_cursor++ = output;
  }

  // The first argument is not tokenized with the backslash processing used
  // after the first delimiter. Every unescaped quote simply toggles the quote
  // state and is omitted from this CRT revision's output.
  bool in_quotes = false;
  for (;;) {
    std::uint8_t value;
    if (*cursor == '"') {
      in_quotes = !in_quotes;
      ++cursor;
      value = '"';
    } else {
      append_byte(*cursor, out, character_count);
      value = *cursor++;
      if (is_lead_byte(value)) {
        append_byte(*cursor, out, character_count);
        ++cursor;
      }
      if (value == 0U) {
        --cursor;
        break;
      }
    }
    if (!in_quotes && (value == ' ' || value == '\t')) {
      if (out != nullptr) {
        out[-1] = 0U;
      }
      break;
    }
  }

  in_quotes = false;
  for (;;) {
    while (*cursor == ' ' || *cursor == '\t') {
      ++cursor;
    }
    if (*cursor == 0U) {
      break;
    }

    if (argv_cursor != nullptr) {
      *argv_cursor++ = reinterpret_cast<char*>(out);
    }
    ++*argument_count;

    for (;;) {
      bool copy_character = true;
      std::uint32_t backslashes = 0;
      while (*cursor == '\\') {
        ++cursor;
        ++backslashes;
      }

      if (*cursor == '"') {
        if ((backslashes & 1U) == 0U) {
          if (!in_quotes) {
            copy_character = false;
          } else if (cursor[1] == '"') {
            ++cursor;
          } else {
            copy_character = false;
          }
          in_quotes = !in_quotes;
        }
        backslashes >>= 1U;
      }

      while (backslashes-- != 0U) {
        append_byte('\\', out, character_count);
      }

      const auto value = *cursor;
      if (value == 0U ||
          (!in_quotes && (value == ' ' || value == '\t'))) {
        break;
      }

      if (copy_character) {
        if (is_lead_byte(value)) {
          append_byte(value, out, character_count);
          ++cursor;
        }
        append_byte(*cursor, out, character_count);
      }
      ++cursor;
    }
    append_byte(0U, out, character_count);
  }

  if (argv_cursor != nullptr) {
    *argv_cursor = nullptr;
  }
  ++*argument_count;
}

}  // namespace caocao::native
