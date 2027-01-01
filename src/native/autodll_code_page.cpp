#include <caocao/native/autodll_code_page.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_free.hpp>
#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_locale.hpp>
#include <caocao/native/autodll_runtime_support.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <algorithm>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

AutoDllCodePageState default_state{};

constexpr std::uintptr_t kNativeClassificationPreferredAddress = 0x1000A600U;
constexpr std::uintptr_t kNativeLocalePreferredAddress = 0x1000A5E4U;
constexpr std::uintptr_t kNativeMetadataPreferredAddress = 0x1000A710U;
constexpr std::uintptr_t kNativeUpperLowerMapPreferredAddress = 0x1000A720U;
constexpr std::uintptr_t kNativeMultibytePreferredAddress = 0x1000A5ECU;
constexpr std::uintptr_t kNativeAutomaticCodePagePreferredAddress = 0x1000A3FCU;
constexpr std::uintptr_t kNativeProcessCodePagePreferredAddress = 0x1000A4B8U;
constexpr std::uintptr_t kNativeCacheBlockPreferredAddress = 0x1000A5E8U;
constexpr std::uintptr_t kNativeCodePagePreferredAddress = 0x1000A704U;
bool uses_native_state(AutoDllCodePageState* state) noexcept {
  return state == &default_state && native_image_is_mapped();
}

std::uint8_t* classification_data(AutoDllCodePageState* state) noexcept {
  if (uses_native_state(state)) {
    return reinterpret_cast<std::uint8_t*>(
        autodll_native_address(kNativeClassificationPreferredAddress));
  }
  if (state == &default_state) {
    return autodll_character_classification_fallback();
  }
  return state->classification.data();
}

std::uint8_t* metadata_data(AutoDllCodePageState* state) noexcept {
  if (uses_native_state(state)) {
    return reinterpret_cast<std::uint8_t*>(
        autodll_native_address(kNativeMetadataPreferredAddress));
  }
  if (state == &default_state) {
    return autodll_character_metadata_fallback();
  }
  return state->metadata.data();
}

std::uint8_t* upper_lower_map_data(AutoDllCodePageState* state) noexcept {
  return uses_native_state(state)
             ? reinterpret_cast<std::uint8_t*>(autodll_native_address(kNativeUpperLowerMapPreferredAddress))
             : state->upper_lower_map.data();
}

std::uint32_t& locale_value(AutoDllCodePageState* state) noexcept {
  if (uses_native_state(state)) {
    return *reinterpret_cast<std::uint32_t*>(
        autodll_native_address(kNativeLocalePreferredAddress));
  }
  if (state == &default_state) {
    return autodll_character_locale_fallback();
  }
  return state->locale;
}

std::uint32_t& code_page_value(AutoDllCodePageState* state) noexcept {
  if (uses_native_state(state)) {
    return *reinterpret_cast<std::uint32_t*>(
        autodll_native_address(kNativeCodePagePreferredAddress));
  }
  if (state == &default_state) {
    return autodll_character_code_page_fallback();
  }
  return state->code_page;
}

std::uint32_t& multibyte_value(AutoDllCodePageState* state) noexcept {
  if (uses_native_state(state)) {
    return *reinterpret_cast<std::uint32_t*>(
        autodll_native_address(kNativeMultibytePreferredAddress));
  }
  if (state == &default_state) {
    return autodll_character_multibyte_fallback();
  }
  return state->multibyte;
}

std::uint32_t& automatic_code_page_value(
    AutoDllCodePageState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeAutomaticCodePagePreferredAddress))
             : state->automatic_code_page;
}

std::uint32_t& process_code_page_value(
    AutoDllCodePageState* state) noexcept {
  if (uses_native_state(state)) {
    return *reinterpret_cast<std::uint32_t*>(
        autodll_native_address(kNativeProcessCodePagePreferredAddress));
  }
  if (state == &default_state) {
    return autodll_default_code_page_fallback();
  }
  return state->cache.process_code_page;
}

std::uint8_t*& cache_block_value(AutoDllCodePageState* state) noexcept {
  if (uses_native_state(state)) {
    return *reinterpret_cast<std::uint8_t**>(
        autodll_native_address(kNativeCacheBlockPreferredAddress));
  }
  if (state == &default_state) {
    return reinterpret_cast<std::uint8_t*&>(
        autodll_character_cache_block_fallback());
  }
  return state->cache.block;
}

struct AutoDllBuiltInCodePage {
  std::uint32_t code_page;
  std::uint32_t field_04;
  std::uint32_t field_08;
  std::uint32_t field_0c;
  std::array<std::array<std::uint8_t, 8>, 4> ranges;
};

constexpr std::array<AutoDllBuiltInCodePage, 5> kBuiltInCodePages{{
    {932U, 0x82798260U, 0x00000021U, 0U,
     {{{0xA6U, 0xDFU, 0U, 0U, 0U, 0U, 0U, 0U},
       {0xA1U, 0xA5U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x81U, 0x9FU, 0xE0U, 0xFCU, 0U, 0U, 0U, 0U},
       {0x40U, 0x7EU, 0x80U, 0xFCU, 0U, 0U, 0U, 0U}}}},
    {936U, 0xA3DAA3C1U, 0x00000020U, 0U,
     {{{0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x81U, 0xFEU, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x40U, 0xFEU, 0U, 0U, 0U, 0U, 0U, 0U}}}},
    {949U, 0xA3DAA3C1U, 0x00000020U, 0U,
     {{{0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x81U, 0xFEU, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x41U, 0xFEU, 0U, 0U, 0U, 0U, 0U, 0U}}}},
    {950U, 0xA2E4A2CFU, 0xA2E5001AU, 0x005BA2E8U,
     {{{0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x81U, 0xFEU, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x40U, 0x7EU, 0xA1U, 0xFEU, 0U, 0U, 0U, 0U}}}},
    {1361U, 0xDA5EDA51U, 0xDA5F0020U, 0x0032DA6AU,
     {{{0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x81U, 0xD3U, 0xD8U, 0xDEU, 0xE0U, 0xF9U, 0U, 0U},
       {0x31U, 0x7EU, 0x81U, 0xFEU, 0U, 0U, 0U, 0U}}}},
}};

std::uint32_t code_page_to_locale(std::uint32_t code_page) noexcept {
  switch (code_page) {
    case 932U: return 0x411U;
    case 936U: return 0x804U;
    case 949U: return 0x412U;
    case 950U: return 0x404U;
    default: return 0U;
  }
}

int __stdcall default_get_code_page_info(
    std::uint32_t code_page, KoeicdaCodePageInfo* information) noexcept {
  return ::GetCPInfo(code_page, reinterpret_cast<CPINFO*>(information));
}

int __cdecl default_get_string_type(
    std::uint32_t information_type, const char* source, int source_length,
    std::uint16_t* character_types, std::uint32_t code_page,
    std::uint32_t locale, int invalid_character_error) noexcept {
  return get_autodll_string_type_a(
      information_type, source, source_length, character_types, code_page,
      locale, invalid_character_error);
}

int __cdecl default_map_string(
    std::uint32_t locale, std::uint32_t flags, const char* source,
    int source_length, char* destination, int destination_length,
    std::uint32_t code_page, int invalid_character_error) noexcept {
  return map_autodll_string_a(
      locale, flags, source, source_length, destination, destination_length,
      code_page, invalid_character_error);
}

std::uint32_t __stdcall default_get_oem_code_page() noexcept {
  return ::GetOEMCP();
}

std::uint32_t __stdcall default_get_ansi_code_page() noexcept {
  return ::GetACP();
}

AutoDllCodePageDependencies dependencies = {
    &default_state,
    &default_get_code_page_info,
    &default_get_string_type,
    &default_map_string,
    &default_get_oem_code_page,
    &default_get_ansi_code_page,
    &allocate_autodll_with_new_handler,
    &free_autodll_block,
    &acquire_autodll_lock,
    &release_autodll_lock,
};

template <typename T>
T read_value(const void* source) noexcept {
  T value;
  std::memcpy(&value, source, sizeof(value));
  return value;
}

template <typename T>
void write_value(void* destination, T value) noexcept {
  std::memcpy(destination, &value, sizeof(value));
}

}  // namespace

AutoDllCodePageDependencies& autodll_code_page_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_code_page_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    autodll_default_code_page_fallback() = 0U;
  }
  default_state = AutoDllCodePageState{};
  dependencies = {
      &default_state,
      &default_get_code_page_info,
      &default_get_string_type,
      &default_map_string,
      &default_get_oem_code_page,
      &default_get_ansi_code_page,
      &allocate_autodll_with_new_handler,
      &free_autodll_block,
      &acquire_autodll_lock,
      &release_autodll_lock,
  };
}

std::uint32_t& autodll_code_page_process_code_page_value() noexcept {
  return process_code_page_value(dependencies.state);
}

void __cdecl reset_autodll_sbcs_state() noexcept {
  auto& state = *dependencies.state;
  std::memset(classification_data(&state), 0,
              state.classification.size());
  code_page_value(&state) = 0;
  multibyte_value(&state) = 0;
  locale_value(&state) = 0;
  std::memset(metadata_data(&state), 0, state.metadata.size());
}

void __cdecl set_autodll_sbcs_upper_lower() noexcept {
  auto& state = *dependencies.state;

  KoeicdaCodePageInfo information{};
  if (dependencies.get_code_page_info(code_page_value(&state), &information) ==
      1) {
    std::array<char, 0x100> characters{};
    for (std::size_t index = 0; index < characters.size(); ++index) {
      characters[index] = static_cast<char>(index);
    }
    characters[0] = ' ';
    for (std::size_t index = 0;
         index + 1 < information.lead_byte.size() &&
         information.lead_byte[index] != 0;
         index += 2) {
      const std::uint32_t first = information.lead_byte[index];
      const std::uint32_t last = information.lead_byte[index + 1];
      if (last == 0 || first > last) break;
      std::fill(characters.begin() + first, characters.begin() + last + 1,
                ' ');
    }

    std::array<std::uint16_t, 0x100> character_types{};
    std::array<char, 0x100> upper{};
    std::array<char, 0x100> lower{};
    dependencies.get_string_type(
        1U, characters.data(), static_cast<int>(characters.size()),
        character_types.data(), code_page_value(&state),
        locale_value(&state), 0);
    dependencies.map_string(
        locale_value(&state), 0x100U, characters.data(),
        static_cast<int>(characters.size()), upper.data(),
        static_cast<int>(upper.size()), code_page_value(&state), 0);
    dependencies.map_string(
        locale_value(&state), 0x200U, characters.data(),
        static_cast<int>(characters.size()), lower.data(),
        static_cast<int>(lower.size()), code_page_value(&state), 0);

    for (std::size_t index = 0; index < characters.size(); ++index) {
      if ((character_types[index] & 1U) != 0) {
        classification_data(&state)[index + 1] |= 0x10U;
        upper_lower_map_data(&state)[index] =
            static_cast<std::uint8_t>(upper[index]);
      } else if ((character_types[index] & 2U) != 0) {
        classification_data(&state)[index + 1] |= 0x20U;
        upper_lower_map_data(&state)[index] =
            static_cast<std::uint8_t>(lower[index]);
      } else {
        upper_lower_map_data(&state)[index] = 0;
      }
    }
    return;
  }

  for (std::uint32_t index = 0; index < 0x100U; ++index) {
    if (index >= 'A' && index <= 'Z') {
      classification_data(&state)[index + 1] |= 0x10U;
      upper_lower_map_data(&state)[index] =
          static_cast<std::uint8_t>(index + 0x20U);
    } else if (index >= 'a' && index <= 'z') {
      classification_data(&state)[index + 1] |= 0x20U;
      upper_lower_map_data(&state)[index] =
          static_cast<std::uint8_t>(index - 0x20U);
    } else {
      upper_lower_map_data(&state)[index] = 0;
    }
  }
}

int __cdecl install_autodll_multibyte_code_page(
    std::uint32_t code_page) noexcept {
  auto& state = *dependencies.state;
  constexpr std::array<std::uint8_t, 4> kCategoryMasks{1U, 2U, 4U, 8U};

  if (code_page != 0U) {
    const auto built_in = std::find_if(
        kBuiltInCodePages.begin(), kBuiltInCodePages.end(),
        [code_page](const AutoDllBuiltInCodePage& entry) {
          return entry.code_page == code_page;
        });
    if (built_in != kBuiltInCodePages.end()) {
      std::memset(classification_data(&state), 0,
                  state.classification.size());
      for (std::size_t group = 0; group < built_in->ranges.size(); ++group) {
        for (std::size_t index = 0;
             index + 1 < built_in->ranges[group].size() &&
             built_in->ranges[group][index] != 0;
             index += 2) {
          const std::uint32_t first = built_in->ranges[group][index];
          const std::uint32_t last = built_in->ranges[group][index + 1];
          if (last == 0) break;
          for (std::uint32_t value = first; value <= last; ++value) {
            classification_data(&state)[value + 1] |=
                kCategoryMasks[group];
          }
        }
      }
      code_page_value(&state) = code_page;
      locale_value(&state) = code_page_to_locale(code_page);
      multibyte_value(&state) = 1U;
      write_value(metadata_data(&state), built_in->field_04);
      write_value(metadata_data(&state) + 4, built_in->field_08);
      write_value(metadata_data(&state) + 8, built_in->field_0c);
      set_autodll_sbcs_upper_lower();
      return 0;
    }

    KoeicdaCodePageInfo information{};
    if (dependencies.get_code_page_info(code_page, &information) == 1) {
      std::memset(classification_data(&state), 0,
                  state.classification.size());
      code_page_value(&state) = code_page;
      locale_value(&state) = 0U;
      if (information.maximum_character_size < 2U) {
        multibyte_value(&state) = 0U;
      } else {
        for (std::size_t index = 0;
             index + 1 < information.lead_byte.size() &&
             information.lead_byte[index] != 0;
             index += 2) {
          const std::uint32_t first = information.lead_byte[index];
          const std::uint32_t last = information.lead_byte[index + 1];
          if (last == 0) break;
          for (std::uint32_t value = first; value <= last; ++value) {
            classification_data(&state)[value + 1] |= 0x04U;
          }
        }
        for (std::uint32_t value = 1; value < 0xFFU; ++value) {
          classification_data(&state)[value + 1] |= 0x08U;
        }
        locale_value(&state) = code_page_to_locale(code_page);
        multibyte_value(&state) = 1U;
      }
      std::memset(metadata_data(&state), 0, state.metadata.size());
      set_autodll_sbcs_upper_lower();
      return 0;
    }

    if (automatic_code_page_value(&state) == 0U) return -1;
  }

  reset_autodll_sbcs_state();
  set_autodll_sbcs_upper_lower();
  return 0;
}

int __cdecl set_autodll_multibyte_code_page(
    int requested_code_page) noexcept {
  constexpr std::uint32_t kMultibyteLock = 13U;
  constexpr std::uint32_t kCacheSize = 0x220U;

  int result = -1;
  dependencies.acquire_lock(kMultibyteLock);

  auto& state = *dependencies.state;
  automatic_code_page_value(&state) = 0U;
  std::uint32_t code_page = static_cast<std::uint32_t>(requested_code_page);
  if (requested_code_page == -2) {
    automatic_code_page_value(&state) = 1U;
    code_page = dependencies.get_oem_code_page();
  } else if (requested_code_page == -3) {
    automatic_code_page_value(&state) = 1U;
    code_page = dependencies.get_ansi_code_page();
  } else if (requested_code_page == -4) {
    automatic_code_page_value(&state) = 1U;
    code_page = process_code_page_value(&state);
  }

  if (code_page == code_page_value(&state)) {
    result = 0;
  } else {
    std::uint8_t* previous = cache_block_value(&state);
    std::uint8_t* cache = previous;
    const std::uint32_t cache_state =
        previous == nullptr ? 0U : read_value<std::uint32_t>(previous);
    if (previous == nullptr || cache_state != 0U) {
      cache = static_cast<std::uint8_t*>(
          dependencies.allocate_memory(kCacheSize));
    }

    if (cache != nullptr) {
      result = install_autodll_multibyte_code_page(code_page);
      if (result == 0) {
        write_value(cache, std::uint32_t{0});
        write_value(cache + 0x04, code_page_value(&state));
        write_value(cache + 0x08, multibyte_value(&state));
        write_value(cache + 0x0C, locale_value(&state));
        std::memcpy(cache + 0x10, metadata_data(&state), 10);
        std::memcpy(cache + 0x1C, classification_data(&state), 0x101);
        std::memcpy(cache + 0x11D, upper_lower_map_data(&state), 0x100);
        cache_block_value(&state) = cache;
      }
    }
    if (result == -1 && cache != cache_block_value(&state)) {
      dependencies.free_memory(cache);
    }
  }

  dependencies.release_lock(kMultibyteLock);
  return result;
}

}  // namespace caocao::native
