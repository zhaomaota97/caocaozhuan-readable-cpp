#include <caocao/native/autodll_command_line.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_runtime_support.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kModulePathCapacity = 0x104U;
constexpr std::uintptr_t kNativeCharacterStatePreferredAddress = 0x1000A94CU;
constexpr std::uintptr_t kNativeStartupCompatibilityPreferredAddress = 0x1000A294U;
constexpr std::uintptr_t kNativeModulePathPointerPreferredAddress = 0x1000A168U;
constexpr std::uintptr_t kNativeModulePathBufferPreferredAddress = 0x1000A190U;
constexpr std::uintptr_t kNativeProcessCommandLinePreferredAddress = 0x1000A954U;
constexpr std::uintptr_t kNativeArgumentVectorPreferredAddress = 0x1000A150U;
constexpr std::uintptr_t kNativeArgumentCountPreferredAddress = 0x1000A14CU;
bool __cdecl default_is_lead_byte(std::uint8_t value) noexcept {
  return ::IsDBCSLeadByte(static_cast<BYTE>(value)) != FALSE;
}

std::uint32_t __stdcall default_get_module_file_name(
    void* module, char* path, std::uint32_t capacity) noexcept {
  return ::GetModuleFileNameA(static_cast<HMODULE>(module), path, capacity);
}

const AutoDllCommandLineParserDependencies kDefaultParserDependencies = {
    &default_is_lead_byte,
};

AutoDllCommandLineParserDependencies parser_dependencies =
    kDefaultParserDependencies;

std::uint32_t character_state_initialized = 0U;
std::uint8_t startup_compatibility_state = 0U;
char* module_path_pointer = nullptr;
std::array<char, kModulePathCapacity> module_path_buffer{};
char* process_command_line = nullptr;
char** argument_vector = nullptr;
int argument_count_without_program = 0;

template <typename T>
T& mapped_state_value(
    T* configured, T* fallback, std::uintptr_t native_address) noexcept {
  if (configured == fallback && native_image_is_mapped()) {
    return *reinterpret_cast<T*>(native_address);
  }
  return *configured;
}

char* module_path_buffer_value(char* configured) noexcept {
  if (configured == module_path_buffer.data() && native_image_is_mapped()) {
    return reinterpret_cast<char*>(autodll_native_address(kNativeModulePathBufferPreferredAddress));
  }
  return configured;
}

const AutoDllCommandLineState kDefaultState = {
    &character_state_initialized,
    &startup_compatibility_state,
    &module_path_pointer,
    module_path_buffer.data(),
    &process_command_line,
    &argument_vector,
    &argument_count_without_program,
};

const AutoDllCommandLineDependencies kDefaultDependencies = {
    &initialize_autodll_character_state,
    &default_get_module_file_name,
    &allocate_autodll_with_new_handler,
    &parse_autodll_command_line,
    kDefaultState,
};

AutoDllCommandLineDependencies dependencies = kDefaultDependencies;

void append_byte(
    std::uint8_t value, std::uint8_t*& output,
    int* character_count) noexcept {
  ++*character_count;
  if (output != nullptr) *output++ = value;
}

}  // namespace

AutoDllCommandLineParserDependencies&
autodll_command_line_parser_dependencies() noexcept {
  return parser_dependencies;
}

void reset_autodll_command_line_parser_dependencies() noexcept {
  parser_dependencies = kDefaultParserDependencies;
}

void __cdecl parse_autodll_command_line(
    char* command, char** argv, char* output, int* argument_count,
    int* character_count) noexcept {
  auto& hooks = parser_dependencies;
  auto* cursor = reinterpret_cast<std::uint8_t*>(command);
  auto* out = reinterpret_cast<std::uint8_t*>(output);
  char** argv_cursor = argv;

  *character_count = 0;
  *argument_count = 1;
  if (argv_cursor != nullptr) *argv_cursor++ = output;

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
      if (hooks.is_lead_byte(value)) {
        append_byte(*cursor, out, character_count);
        ++cursor;
      }
      if (value == 0U) {
        --cursor;
        break;
      }
    }
    if (!in_quotes && (value == ' ' || value == '\t')) {
      if (out != nullptr) out[-1] = 0U;
      break;
    }
  }

  in_quotes = false;
  for (;;) {
    while (*cursor == ' ' || *cursor == '\t') ++cursor;
    if (*cursor == 0U) break;

    if (argv_cursor != nullptr) {
      *argv_cursor++ = reinterpret_cast<char*>(out);
    }
    ++*argument_count;

    for (;;) {
      bool copy_character = true;
      std::uint32_t backslashes = 0U;
      while (*cursor == '\\') {
        ++cursor;
        ++backslashes;
      }

      if (*cursor == '"') {
        if ((backslashes & 1U) == 0U) {
          if (in_quotes) {
            if (cursor[1] == '"') {
              ++cursor;
            } else {
              copy_character = false;
            }
          } else {
            copy_character = false;
          }
          in_quotes = !in_quotes;
        }
        backslashes >>= 1U;
      }

      while (backslashes-- != 0U) {
        append_byte(static_cast<std::uint8_t>('\\'), out, character_count);
      }

      const auto value = *cursor;
      if (value == 0U ||
          (!in_quotes && (value == ' ' || value == '\t'))) {
        break;
      }
      if (copy_character) {
        if (hooks.is_lead_byte(value)) {
          append_byte(value, out, character_count);
          ++cursor;
        }
        append_byte(*cursor, out, character_count);
      }
      ++cursor;
    }
    append_byte(0U, out, character_count);
  }

  if (argv_cursor != nullptr) *argv_cursor = nullptr;
  ++*argument_count;
}

AutoDllCommandLineDependencies&
autodll_command_line_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_command_line_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    character_state_initialized = 0U;
    startup_compatibility_state = 0U;
    module_path_pointer = nullptr;
    module_path_buffer.fill(static_cast<char>(0));
    process_command_line = nullptr;
    argument_vector = nullptr;
    argument_count_without_program = 0;
  }
  dependencies = kDefaultDependencies;
}

int __cdecl initialize_autodll_command_line() noexcept {
  auto& hooks = dependencies;
  auto& state = hooks.state;
  auto& character_state = mapped_state_value(
      state.character_state_initialized, &character_state_initialized,
      autodll_native_address(kNativeCharacterStatePreferredAddress));
  auto& startup_compatibility = mapped_state_value(
      state.startup_compatibility_state, &startup_compatibility_state,
      autodll_native_address(kNativeStartupCompatibilityPreferredAddress));
  auto& module_path = mapped_state_value(
      state.module_path, &module_path_pointer, autodll_native_address(kNativeModulePathPointerPreferredAddress));
  auto* const module_buffer = module_path_buffer_value(
      state.module_path_buffer);
  auto& process_line = mapped_state_value(
      state.process_command_line, &process_command_line,
      autodll_native_address(kNativeProcessCommandLinePreferredAddress));
  auto& arguments = mapped_state_value(
      state.argument_vector, &argument_vector, autodll_native_address(kNativeArgumentVectorPreferredAddress));
  auto& argument_count = mapped_state_value(
      state.argument_count_without_program,
      &argument_count_without_program, autodll_native_address(kNativeArgumentCountPreferredAddress));

  if (character_state == 0U) {
    hooks.initialize_character_state();
  }

  startup_compatibility = 0U;
  (void)hooks.get_module_file_name(nullptr, module_buffer,
                                   kModulePathCapacity);
  module_path = module_buffer;

  auto* source = process_line;
  if (source == nullptr || *source == '\0') source = module_buffer;

  int measured_argument_count = 0;
  int measured_character_count = 0;
  hooks.tokenize(source, nullptr, nullptr, &measured_argument_count,
                 &measured_character_count);

  const auto table_bytes = static_cast<std::uint32_t>(
      measured_argument_count) * 4U;
  auto* table = static_cast<char**>(hooks.allocate(
      static_cast<std::uint32_t>(measured_character_count) + table_bytes));
  if (table == nullptr) return -1;

  auto* output = reinterpret_cast<char*>(
      reinterpret_cast<std::uintptr_t>(table) + table_bytes);
  hooks.tokenize(source, table, output, &measured_argument_count,
                 &measured_character_count);

  argument_count = measured_argument_count - 1;
  arguments = table;
  return 0;
}

}  // namespace caocao::native
