#include <caocao/native/environment_argument_table.hpp>

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/runtime_message_exit.hpp>
#include <caocao/native/startup_heap.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeEnvironmentBlock = 0x004BCC98U;
constexpr std::uintptr_t kNativeArgumentTable = 0x004BCC74U;

char* environment_block_storage = nullptr;
char** argument_table_storage = nullptr;

char** environment_block_slot(
    EnvironmentArgumentTableDependencies& hooks) noexcept {
  if (hooks.environment_block == &environment_block_storage &&
      native_image_is_mapped()) {
    return reinterpret_cast<char**>(kNativeEnvironmentBlock);
  }
  return hooks.environment_block;
}

char*** argument_table_slot(
    EnvironmentArgumentTableDependencies& hooks) noexcept {
  if (hooks.argument_table == &argument_table_storage &&
      native_image_is_mapped()) {
    return reinterpret_cast<char***>(kNativeArgumentTable);
  }
  return hooks.argument_table;
}

char* native_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<char*>(static_cast<std::uintptr_t>(address));
}

std::uint32_t native_address(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

std::uint32_t __cdecl default_allocate(std::uint32_t size) noexcept {
  return allocate_heap_block_main(size);
}

void __cdecl default_release(std::uint32_t block) noexcept {
  free_heap_block_main(block);
}

const EnvironmentArgumentTableDependencies kDefaultDependencies = {
    &environment_block_storage,
    &argument_table_storage,
    &default_allocate,
    &default_release,
    &terminate_with_runtime_message,
};

EnvironmentArgumentTableDependencies dependencies = kDefaultDependencies;

std::uint32_t count_visible_entries(const char* environment) noexcept {
  std::uint32_t count = 0U;
  while (*environment != '\0') {
    if (*environment != '=') ++count;
    environment += std::strlen(environment) + 1U;
  }
  return count;
}

}  // namespace

EnvironmentArgumentTableDependencies&
environment_argument_table_dependencies() noexcept {
  return dependencies;
}

void reset_environment_argument_table_dependencies() noexcept {
  environment_block_storage = nullptr;
  argument_table_storage = nullptr;
  dependencies = kDefaultDependencies;
}

void set_environment_string_block(char* block) noexcept {
  *environment_block_slot(dependencies) = block;
}

char** environment_argument_table() noexcept {
  return *argument_table_slot(dependencies);
}

void __cdecl build_environment_argument_table() noexcept {
  auto& hooks = dependencies;
  auto* const environment_slot = environment_block_slot(hooks);
  auto* const argument_table = argument_table_slot(hooks);
  auto* environment = *environment_slot;
  const auto visible_count = count_visible_entries(environment);

  auto* table = reinterpret_cast<char**>(
      native_pointer(hooks.allocate(visible_count * 4U + 4U)));
  *argument_table = table;
  if (table == nullptr) {
    hooks.terminate(9U);
    return;
  }

  auto* output = table;
  while (*environment != '\0') {
    const auto entry_size = static_cast<std::uint32_t>(
        std::strlen(environment) + 1U);
    if (*environment != '=') {
      auto* copy = native_pointer(hooks.allocate(entry_size));
      *output = copy;
      if (copy == nullptr) {
        hooks.terminate(9U);
        return;
      }
      std::memcpy(copy, environment, entry_size);
      ++output;
    }
    environment += entry_size;
  }

  hooks.release(native_address(*environment_slot));
  *environment_slot = nullptr;
  *output = nullptr;
}

}  // namespace caocao::native
