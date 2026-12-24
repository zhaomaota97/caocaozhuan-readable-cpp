#include <caocao/native/koeicda_command_line.hpp>

#include <caocao/native/koeicda_runtime.hpp>

#include <array>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kModulePathCapacity = 0x104U;

std::uint8_t startup_compatibility_state = 0U;
char* process_command_line_storage = nullptr;
char* module_path_pointer_storage = nullptr;
std::array<char, kModulePathCapacity> module_path_storage{};
char** argument_vector_storage = nullptr;
int argument_count_storage = 0;

std::uint32_t __stdcall default_get_module_file_name(
    void* module, char* path, std::uint32_t capacity) noexcept {
  return ::GetModuleFileNameA(static_cast<HMODULE>(module), path, capacity);
}

void* __cdecl default_allocate(std::uint32_t size) noexcept {
  return malloc_with_runtime_new_mode(size);
}

const KoeicdaCommandLineState kDefaultState = {
    &koeicda_runtime_dependencies().multibyte_initialized,
    &startup_compatibility_state,
    &process_command_line_storage,
    &module_path_pointer_storage,
    module_path_storage.data(),
    kModulePathCapacity,
    &argument_vector_storage,
    &argument_count_storage,
};

const KoeicdaCommandLineDependencies kDefaultDependencies = {
    &default_get_module_file_name,
    &default_allocate,
    &parse_koeicda_command_line,
    kDefaultState,
};

KoeicdaCommandLineDependencies dependencies = kDefaultDependencies;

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

KoeicdaCommandLineDependencies& koeicda_command_line_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_command_line_dependencies() noexcept {
  startup_compatibility_state = 0U;
  process_command_line_storage = nullptr;
  module_path_pointer_storage = nullptr;
  module_path_storage.fill('\0');
  argument_vector_storage = nullptr;
  argument_count_storage = 0;
  dependencies = kDefaultDependencies;
}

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

int __cdecl initialize_koeicda_argument_vector() noexcept {
  auto& hooks = dependencies;
  auto& state = hooks.state;
  if (*state.multibyte_initialized == 0U) {
    (void)initialize_multibyte_table();
  }
  *state.startup_compatibility_state = 0U;
  (void)hooks.get_module_file_name(
      nullptr, state.module_path_buffer, state.module_path_capacity);
  *state.module_path = state.module_path_buffer;

  auto* command = *state.process_command_line;
  if (command == nullptr || *command == '\0') {
    command = state.module_path_buffer;
  }

  int argument_count = 0;
  int character_count = 0;
  hooks.parse(command, nullptr, nullptr, &argument_count, &character_count);

  const auto table_bytes = static_cast<std::uint32_t>(argument_count) * 4U;
  auto* table = static_cast<char**>(hooks.allocate(
      static_cast<std::uint32_t>(character_count) + table_bytes));
  if (table == nullptr) {
    return -1;
  }

  auto* output = reinterpret_cast<char*>(table) + table_bytes;
  hooks.parse(command, table, output, &argument_count, &character_count);
  *state.argument_count_without_program = argument_count - 1;
  *state.argument_vector = table;
  return 0;
}

}  // namespace caocao::native
