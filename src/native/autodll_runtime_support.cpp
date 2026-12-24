#include <caocao/native/autodll_runtime_support.hpp>

namespace caocao::native {
namespace {

AutoDllRuntimeState default_state{};
std::uint32_t default_new_handler_mode = 0;

AutoDllRuntimeDependencies dependencies = {
    &default_state, nullptr, nullptr, nullptr, nullptr,
    &default_new_handler_mode};

}  // namespace

AutoDllRuntimeDependencies& autodll_runtime_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_runtime_dependencies() noexcept {
  default_state = AutoDllRuntimeState{};
  dependencies = {&default_state, nullptr, nullptr, nullptr, nullptr,
                  &default_new_handler_mode};
}

void __cdecl reset_autodll_character_state() noexcept {
  auto& state = *dependencies.state;
  state.character_state_word_0 = 0;
  state.character_state_word_1 = 0;
  state.character_state_table.fill(0);
  state.character_state_word_2 = 0;
  state.character_state_words.fill(0);
}

std::uint32_t __cdecl initialize_autodll_character_state() noexcept {
  auto& state = *dependencies.state;
  if (state.runtime_initialized == 0) {
    dependencies.initialize_runtime_part(-3);
    state.runtime_initialized = 1;
  }
  return 0;
}

std::uint32_t __cdecl call_autodll_new_handler(std::uint32_t size) noexcept {
  if (dependencies.new_handler == nullptr) return 0;
  return dependencies.new_handler(size) == 0 ? 0U : 1U;
}

void* __cdecl allocate_autodll_with_new_handler(std::uint32_t size) noexcept {
  if (size > 0xFFFFFFE0U) return nullptr;
  for (;;) {
    void* allocation = dependencies.allocate_memory(size);
    if (allocation != nullptr || *dependencies.new_handler_mode == 0) {
      return allocation;
    }
    if (call_autodll_new_handler(size) == 0) return nullptr;
  }
}

void* __cdecl autodll_thread_error_record() noexcept {
  return static_cast<std::uint8_t*>(dependencies.get_thread_data()) + 8;
}

}  // namespace caocao::native
