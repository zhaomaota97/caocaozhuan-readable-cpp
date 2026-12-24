#include <caocao/native/startup_command_line.hpp>

#include <caocao/native/command_line_tokenizer.hpp>
#include <caocao/native/runtime_message_exit.hpp>
#include <caocao/native/startup_heap.hpp>

#include <array>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kModulePathCapacity = 0x104U;

char* command_line_storage = nullptr;
std::array<char, kModulePathCapacity> module_path_storage{};
char* module_path_pointer_storage = nullptr;
char** argument_vector_storage = nullptr;
int argument_count_storage = 0;

char* native_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<char*>(static_cast<std::uintptr_t>(address));
}

std::uint32_t __stdcall default_get_module_file_name(
    void* module, char* path, std::uint32_t capacity) noexcept {
  return ::GetModuleFileNameA(static_cast<HMODULE>(module),
                              path, capacity);
}

std::uint32_t __cdecl default_allocate(std::uint32_t size) noexcept {
  return allocate_heap_block_main(size);
}

const StartupCommandLineDependencies kDefaultDependencies = {
    &default_get_module_file_name,
    &tokenize_native_command_line,
    &default_allocate,
    &terminate_with_runtime_message,
    &command_line_storage,
    &module_path_pointer_storage,
    module_path_storage.data(),
    kModulePathCapacity,
    &argument_vector_storage,
    &argument_count_storage,
};

StartupCommandLineDependencies dependencies = kDefaultDependencies;

}  // namespace

StartupCommandLineDependencies& startup_command_line_dependencies() noexcept {
  return dependencies;
}

void reset_startup_command_line_dependencies() noexcept {
  command_line_storage = nullptr;
  module_path_storage.fill('\0');
  module_path_pointer_storage = nullptr;
  argument_vector_storage = nullptr;
  argument_count_storage = 0;
  dependencies = kDefaultDependencies;
}

void set_startup_command_line(char* command) noexcept {
  *dependencies.command_line = command;
}

const char* startup_module_path() noexcept {
  return *dependencies.module_path;
}

char** startup_argument_vector() noexcept {
  return *dependencies.argument_vector;
}

int startup_argument_count_without_program() noexcept {
  return *dependencies.argument_count_without_program;
}

void __cdecl initialize_startup_command_line() noexcept {
  auto& hooks = dependencies;
  (void)hooks.get_module_file_name(
      nullptr, hooks.module_path_buffer, hooks.module_path_capacity);
  *hooks.module_path = hooks.module_path_buffer;

  auto* source = *hooks.command_line;
  if (*source == '\0') source = hooks.module_path_buffer;

  int argument_count = 0;
  int character_count = 0;
  hooks.tokenize(source, nullptr, nullptr, &argument_count, &character_count);

  auto* table = reinterpret_cast<char**>(native_pointer(hooks.allocate(
      static_cast<std::uint32_t>(character_count) +
      static_cast<std::uint32_t>(argument_count) * 4U)));
  if (table == nullptr) {
    hooks.terminate(8U);
    return;
  }

  auto* output = reinterpret_cast<char*>(table) +
                 static_cast<std::uint32_t>(argument_count) * 4U;
  hooks.tokenize(source, table, output, &argument_count, &character_count);
  *hooks.argument_vector = table;
  *hooks.argument_count_without_program = argument_count - 1;
}

}  // namespace caocao::native
