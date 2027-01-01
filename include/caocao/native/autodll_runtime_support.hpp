#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

struct AutoDllRuntimeState {
  std::uint32_t character_state_word_0;
  std::uint32_t character_state_word_1;
  std::array<std::uint8_t, 0x101> character_state_table;
  std::uint32_t character_state_word_2;
  std::array<std::uint32_t, 3> character_state_words;
  std::uint32_t runtime_initialized;
};

using AutoDllNewHandlerEntry = std::uint32_t(__cdecl*)(std::uint32_t);
using AutoDllAllocateMemoryEntry = void*(__cdecl*)(std::uint32_t);
using AutoDllThreadDataEntry = void*(__cdecl*)();
using AutoDllRuntimeInitializerEntry = void(__cdecl*)(std::int32_t);

struct AutoDllRuntimeDependencies {
  AutoDllRuntimeState* state;
  AutoDllNewHandlerEntry new_handler;
  AutoDllAllocateMemoryEntry allocate_memory;
  AutoDllThreadDataEntry get_thread_data;
  AutoDllRuntimeInitializerEntry initialize_runtime_part;
  std::uint32_t* new_handler_mode;
};

AutoDllRuntimeDependencies& autodll_runtime_dependencies() noexcept;
void reset_autodll_runtime_dependencies() noexcept;
std::uint32_t& autodll_runtime_initialized_fallback() noexcept;
std::uint32_t& autodll_character_locale_fallback() noexcept;
std::uint32_t& autodll_character_multibyte_fallback() noexcept;
std::uint8_t* autodll_character_classification_fallback() noexcept;
std::uint32_t& autodll_character_code_page_fallback() noexcept;
std::uint8_t* autodll_character_metadata_fallback() noexcept;
std::uint32_t*& autodll_character_cache_block_fallback() noexcept;
std::uint32_t& resolve_autodll_new_handler_mode(
    std::uint32_t* configured) noexcept;

void __cdecl reset_autodll_character_state() noexcept;
std::uint32_t __cdecl initialize_autodll_character_state() noexcept;
std::uint32_t __cdecl call_autodll_new_handler(std::uint32_t size) noexcept;
void* __cdecl allocate_autodll_with_new_handler(std::uint32_t size) noexcept;
void* __cdecl autodll_thread_error_record() noexcept;

}  // namespace caocao::native
