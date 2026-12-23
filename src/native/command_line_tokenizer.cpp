#include <caocao/native/command_line_tokenizer.hpp>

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

void __cdecl tokenize_native_command_line(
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

  if (*cursor == '"') {
    ++cursor;
    while (*cursor != '"' && *cursor != 0U) {
      if (is_lead_byte(*cursor)) {
        append_byte(*cursor++, out, character_count);
      }
      append_byte(*cursor++, out, character_count);
    }
    append_byte(0U, out, character_count);
    if (*cursor == '"') {
      ++cursor;
    }
  } else {
    for (;;) {
      const auto value = *cursor;
      append_byte(value, out, character_count);
      if (is_lead_byte(value)) {
        append_byte(*++cursor, out, character_count);
      }
      ++cursor;
      if (value == ' ' || value == 0U || value == '\t') {
        break;
      }
    }

    if (cursor[-1] == 0U) {
      --cursor;
    } else if (out != nullptr) {
      out[-1] = 0U;
    }
  }

  bool in_quotes = false;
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
          if (in_quotes && cursor[1] == '"') {
            ++cursor;
          } else {
            copy_character = false;
          }
          in_quotes = !in_quotes;
        }
        backslashes >>= 1U;
      }

      while (backslashes-- != 0U) {
        ++*character_count;
        if (out != nullptr) {
          *out++ = '\\';
        }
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
