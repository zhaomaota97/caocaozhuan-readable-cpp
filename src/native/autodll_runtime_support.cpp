#include <caocao/native/autodll_runtime_support.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_code_page.hpp>
#include <caocao/native/autodll_runtime_allocator.hpp>
#include <caocao/native/autodll_thread_record.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeNewHandlerPreferredAddress = 0x1000A400U;
constexpr std::uintptr_t kNativeNewHandlerModePreferredAddress = 0x1000A404U;
constexpr std::uintptr_t kNativeCharacterWord0PreferredAddress = 0x1000A5E4U;
constexpr std::uintptr_t kNativeCharacterWord1PreferredAddress = 0x1000A5ECU;
constexpr std::uintptr_t kNativeCharacterTablePreferredAddress = 0x1000A600U;
constexpr std::uintptr_t kNativeCharacterWord2PreferredAddress = 0x1000A704U;
constexpr std::uintptr_t kNativeCharacterWordsPreferredAddress = 0x1000A710U;
constexpr std::uintptr_t kNativeRuntimeInitializedPreferredAddress = 0x1000A94CU;
AutoDllRuntimeState default_state{};
std::uint32_t default_new_handler_mode = 0;
std::uint32_t* default_character_cache_block = nullptr;

template <typename T>
T& runtime_state_value(
    AutoDllRuntimeState* state, T* fallback, std::uintptr_t native_address) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return *reinterpret_cast<T*>(native_address);
  }
  return *fallback;
}

std::uint32_t& character_word_0_value(AutoDllRuntimeState* state) noexcept {
  return runtime_state_value(state, &state->character_state_word_0,
                             autodll_native_address(kNativeCharacterWord0PreferredAddress));
}

std::uint32_t& character_word_1_value(AutoDllRuntimeState* state) noexcept {
  return runtime_state_value(state, &state->character_state_word_1,
                             autodll_native_address(kNativeCharacterWord1PreferredAddress));
}

std::uint8_t* character_table_value(AutoDllRuntimeState* state) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(autodll_native_address(kNativeCharacterTablePreferredAddress));
  }
  return state->character_state_table.data();
}

std::uint32_t& character_word_2_value(AutoDllRuntimeState* state) noexcept {
  return runtime_state_value(state, &state->character_state_word_2,
                             autodll_native_address(kNativeCharacterWord2PreferredAddress));
}

std::uint32_t* character_words_value(AutoDllRuntimeState* state) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeCharacterWordsPreferredAddress));
  }
  return state->character_state_words.data();
}

std::uint32_t& runtime_initialized_value(AutoDllRuntimeState* state) noexcept {
  return runtime_state_value(state, &state->runtime_initialized,
                             autodll_native_address(kNativeRuntimeInitializedPreferredAddress));
}

AutoDllNewHandlerEntry new_handler_value(
    AutoDllNewHandlerEntry configured) noexcept {
  if (configured == nullptr && native_image_is_mapped()) {
    return *reinterpret_cast<AutoDllNewHandlerEntry*>(autodll_native_address(kNativeNewHandlerPreferredAddress));
  }
  return configured;
}

std::uint32_t& new_handler_mode_value(std::uint32_t* configured) noexcept {
  if (configured == &default_new_handler_mode && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeNewHandlerModePreferredAddress));
  }
  return *configured;
}

void __cdecl default_initialize_runtime_part(std::int32_t code_page) noexcept {
  (void)set_autodll_multibyte_code_page(static_cast<int>(code_page));
}

void* __cdecl default_get_thread_data() noexcept {
  return get_or_create_autodll_thread_record();
}

AutoDllRuntimeDependencies make_default_dependencies() noexcept {
  return {
      &default_state,
      nullptr,
      &allocate_autodll_runtime_block,
      &default_get_thread_data,
      &default_initialize_runtime_part,
      &default_new_handler_mode,
  };
}

AutoDllRuntimeDependencies dependencies = make_default_dependencies();

}  // namespace

AutoDllRuntimeDependencies& autodll_runtime_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_runtime_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    default_state = AutoDllRuntimeState{};
    default_new_handler_mode = 0U;
    default_character_cache_block = nullptr;
  }
  dependencies = make_default_dependencies();
}

std::uint32_t& autodll_runtime_initialized_fallback() noexcept {
  return default_state.runtime_initialized;
}

std::uint32_t& autodll_character_locale_fallback() noexcept {
  return default_state.character_state_word_0;
}

std::uint32_t& autodll_character_multibyte_fallback() noexcept {
  return default_state.character_state_word_1;
}

std::uint8_t* autodll_character_classification_fallback() noexcept {
  return default_state.character_state_table.data();
}

std::uint32_t& autodll_character_code_page_fallback() noexcept {
  return default_state.character_state_word_2;
}

std::uint8_t* autodll_character_metadata_fallback() noexcept {
  return reinterpret_cast<std::uint8_t*>(
      default_state.character_state_words.data());
}

std::uint32_t*& autodll_character_cache_block_fallback() noexcept {
  return default_character_cache_block;
}

std::uint32_t& resolve_autodll_new_handler_mode(
    std::uint32_t* configured) noexcept {
  return new_handler_mode_value(configured);
}

void __cdecl reset_autodll_character_state() noexcept {
  auto* const state = dependencies.state;
  character_word_0_value(state) = 0U;
  character_word_1_value(state) = 0U;
  auto* const table = character_table_value(state);
  for (std::size_t index = 0; index < state->character_state_table.size();
       ++index) {
    table[index] = 0U;
  }
  character_word_2_value(state) = 0U;
  auto* const words = character_words_value(state);
  for (std::size_t index = 0; index < state->character_state_words.size();
       ++index) {
    words[index] = 0U;
  }
}

std::uint32_t __cdecl initialize_autodll_character_state() noexcept {
  auto* const state = dependencies.state;
  auto& runtime_initialized = runtime_initialized_value(state);
  if (runtime_initialized == 0U) {
    dependencies.initialize_runtime_part(-3);
    runtime_initialized = 1U;
  }
  return 0;
}

std::uint32_t __cdecl call_autodll_new_handler(std::uint32_t size) noexcept {
  const auto new_handler = new_handler_value(dependencies.new_handler);
  if (new_handler == nullptr) return 0;
  return new_handler(size) == 0 ? 0U : 1U;
}

void* __cdecl allocate_autodll_with_new_handler(std::uint32_t size) noexcept {
  if (size > 0xFFFFFFE0U) return nullptr;
  for (;;) {
    void* allocation = dependencies.allocate_memory(size);
    if (allocation != nullptr ||
        new_handler_mode_value(dependencies.new_handler_mode) == 0U) {
      return allocation;
    }
    if (call_autodll_new_handler(size) == 0) return nullptr;
  }
}

void* __cdecl autodll_thread_error_record() noexcept {
  return static_cast<std::uint8_t*>(dependencies.get_thread_data()) + 8;
}

}  // namespace caocao::native
