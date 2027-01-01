#include <caocao/native/koeicda_command_line.hpp>

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/native_module_addresses.hpp>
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
constexpr std::uintptr_t kNativeMultibyteInitializedPreferredAddress = 0x1000912CU;
constexpr std::uintptr_t kNativeStartupCompatibilityPreferredAddress = 0x10008A7CU;
constexpr std::uintptr_t kNativeProcessCommandLinePreferredAddress = 0x10009134U;
constexpr std::uintptr_t kNativeModulePathPointerPreferredAddress = 0x10008950U;
constexpr std::uintptr_t kNativeModulePathBufferPreferredAddress = 0x10008978U;
constexpr std::uintptr_t kNativeArgumentVectorPreferredAddress = 0x10008938U;
constexpr std::uintptr_t kNativeArgumentCountPreferredAddress = 0x10008934U;

std::uint8_t startup_compatibility_state = 0U;
char* process_command_line_storage = nullptr;
char* module_path_pointer_storage = nullptr;
std::array<char, kModulePathCapacity> module_path_storage{};
char** argument_vector_storage = nullptr;
int argument_count_storage = 0;

template <typename T>
T& mapped_state_value(
    T* configured, T* fallback, std::uintptr_t native_address) noexcept {
  if (configured == fallback && native_image_is_mapped()) {
    return *reinterpret_cast<T*>(native_address);
  }
  return *configured;
}

std::uint32_t& multibyte_initialized_value(
    std::uint32_t* configured) noexcept {
  if (configured == &koeicda_runtime_dependencies().multibyte_initialized &&
      native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(
        koeicda_native_address(kNativeMultibyteInitializedPreferredAddress));
  }
  return *configured;
}

char* module_path_buffer_value(char* configured) noexcept {
  if (configured == module_path_storage.data() && native_image_is_mapped()) {
    return reinterpret_cast<char*>(
        koeicda_native_address(kNativeModulePathBufferPreferredAddress));
  }
  return configured;
}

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
  if (!native_image_is_mapped()) {
    startup_compatibility_state = 0U;
    process_command_line_storage = nullptr;
    module_path_pointer_storage = nullptr;
    module_path_storage.fill('\0');
    argument_vector_storage = nullptr;
    argument_count_storage = 0;
  }
  dependencies = kDefaultDependencies;
}

char** koeicda_command_line_fallback_storage() noexcept {
  return &process_command_line_storage;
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
  auto& multibyte_initialized =
      multibyte_initialized_value(state.multibyte_initialized);
  auto& startup_compatibility = mapped_state_value(
      state.startup_compatibility_state, &startup_compatibility_state,
      koeicda_native_address(kNativeStartupCompatibilityPreferredAddress));
  auto& command_line = mapped_state_value(
      state.process_command_line, &process_command_line_storage,
      koeicda_native_address(kNativeProcessCommandLinePreferredAddress));
  auto& module_path = mapped_state_value(
      state.module_path, &module_path_pointer_storage,
      koeicda_native_address(kNativeModulePathPointerPreferredAddress));
  auto* const module_buffer = module_path_buffer_value(
      state.module_path_buffer);
  auto& arguments = mapped_state_value(
      state.argument_vector, &argument_vector_storage,
      koeicda_native_address(kNativeArgumentVectorPreferredAddress));
  auto& argument_count_result = mapped_state_value(
      state.argument_count_without_program, &argument_count_storage,
      koeicda_native_address(kNativeArgumentCountPreferredAddress));

  if (multibyte_initialized == 0U) {
    (void)initialize_multibyte_table();
  }
  startup_compatibility = 0U;
  (void)hooks.get_module_file_name(
      nullptr, module_buffer, state.module_path_capacity);
  module_path = module_buffer;

  auto* command = command_line;
  if (command == nullptr || *command == '\0') {
    command = module_buffer;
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
  argument_count_result = argument_count - 1;
  arguments = table;
  return 0;
}

}  // namespace caocao::native
