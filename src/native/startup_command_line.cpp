#include <caocao/native/startup_command_line.hpp>

#include <caocao/native/command_line_tokenizer.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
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
constexpr std::uintptr_t kNativeCommandLine = 0x004BD888U;
constexpr std::uintptr_t kNativeModulePath = 0x004BCC84U;
constexpr std::uintptr_t kNativeModulePathBuffer = 0x004BCCD8U;
constexpr std::uintptr_t kNativeArgumentVector = 0x004BCC6CU;
constexpr std::uintptr_t kNativeArgumentCount = 0x004BCC68U;

char* private_command_line = nullptr;
std::array<char, kModulePathCapacity> private_module_path{};
char* private_module_path_pointer = nullptr;
char** private_argument_vector = nullptr;
int private_argument_count = 0;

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

char** resolved_command_line(char** configured) noexcept {
  return configured == &private_command_line && native_image_is_mapped()
             ? reinterpret_cast<char**>(kNativeCommandLine)
             : configured;
}

char** resolved_module_path(char** configured) noexcept {
  return configured == &private_module_path_pointer &&
                 native_image_is_mapped()
             ? reinterpret_cast<char**>(kNativeModulePath)
             : configured;
}

char* resolved_module_path_buffer(char* configured) noexcept {
  return configured == private_module_path.data() &&
                 native_image_is_mapped()
             ? reinterpret_cast<char*>(kNativeModulePathBuffer)
             : configured;
}

char*** resolved_argument_vector(char*** configured) noexcept {
  return configured == &private_argument_vector &&
                 native_image_is_mapped()
             ? reinterpret_cast<char***>(kNativeArgumentVector)
             : configured;
}

int* resolved_argument_count(int* configured) noexcept {
  return configured == &private_argument_count &&
                 native_image_is_mapped()
             ? reinterpret_cast<int*>(kNativeArgumentCount)
             : configured;
}

StartupCommandLineDependencies make_default_dependencies() noexcept {
  return {
      &default_get_module_file_name,
      &tokenize_native_command_line,
      &default_allocate,
      &terminate_with_runtime_message,
      &private_command_line,
      &private_module_path_pointer,
      private_module_path.data(),
      kModulePathCapacity,
      &private_argument_vector,
      &private_argument_count,
  };
}

StartupCommandLineDependencies dependencies = make_default_dependencies();

}  // namespace

StartupCommandLineDependencies& startup_command_line_dependencies() noexcept {
  return dependencies;
}

void reset_startup_command_line_dependencies() noexcept {
  private_command_line = nullptr;
  private_module_path.fill('\0');
  private_module_path_pointer = nullptr;
  private_argument_vector = nullptr;
  private_argument_count = 0;
  dependencies = make_default_dependencies();
}

void set_startup_command_line(char* command) noexcept {
  *resolved_command_line(dependencies.command_line) = command;
}

const char* startup_module_path() noexcept {
  return *resolved_module_path(dependencies.module_path);
}

char** startup_argument_vector() noexcept {
  return *resolved_argument_vector(dependencies.argument_vector);
}

int startup_argument_count_without_program() noexcept {
  return *resolved_argument_count(
      dependencies.argument_count_without_program);
}

void __cdecl initialize_startup_command_line() noexcept {
  auto& hooks = dependencies;
  auto* const module_path = resolved_module_path(hooks.module_path);
  auto* const module_buffer =
      resolved_module_path_buffer(hooks.module_path_buffer);
  auto* const command_line = resolved_command_line(hooks.command_line);
  auto* const argument_vector =
      resolved_argument_vector(hooks.argument_vector);
  auto* const argument_count_ptr =
      resolved_argument_count(hooks.argument_count_without_program);
  (void)hooks.get_module_file_name(
      nullptr, module_buffer, hooks.module_path_capacity);
  *module_path = module_buffer;

  auto* source = *command_line;
  if (*source == '\0') source = module_buffer;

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
  *argument_vector = table;
  *argument_count_ptr = argument_count - 1;
}

}  // namespace caocao::native
