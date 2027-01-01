#include <caocao/native/autodll_locale_cleanup.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_free.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstring>

namespace caocao::native {
namespace {

constexpr char kLocaleNumericDot[] = ".";
constexpr char kLocaleEmptyString[] = "";

AutoDllLocaleCleanupState make_default_state() noexcept {
  AutoDllLocaleCleanupState state{};
  state.default_numeric = {
      kLocaleNumericDot, kLocaleEmptyString, kLocaleEmptyString};
  state.static_numeric = state.default_numeric;
  state.default_monetary.fill(kLocaleEmptyString);
  state.static_monetary = state.default_monetary;
  return state;
}

AutoDllLocaleCleanupState default_state = make_default_state();

constexpr std::uintptr_t kNativeDefaultLocalePreferredAddress = 0x100097ECU;
constexpr std::uintptr_t kNativeStaticNumericPreferredAddress = 0x100097BCU;
constexpr std::uintptr_t kNativeStaticMonetaryPreferredAddress = 0x100097C8U;
const AutoDllLocaleCleanupDependencies kDefaultDependencies = {
    &default_state,
    &free_autodll_block,
};

AutoDllLocaleCleanupDependencies dependencies = kDefaultDependencies;

struct LocaleCleanupDefaults {
  const void* const* numeric;
  const void* const* static_numeric;
  const void* const* monetary;
  const void* const* static_monetary;
};

LocaleCleanupDefaults cleanup_defaults() noexcept {
  const auto* const state = dependencies.state;
  if (state != &default_state || !native_image_is_mapped()) {
    return {state->default_numeric.data(), state->static_numeric.data(),
            state->default_monetary.data(), state->static_monetary.data()};
  }

  auto* default_locale =
      *reinterpret_cast<const std::uint8_t* const*>(autodll_native_address(kNativeDefaultLocalePreferredAddress));
  return {
      reinterpret_cast<const void* const*>(default_locale),
      reinterpret_cast<const void* const*>(autodll_native_address(kNativeStaticNumericPreferredAddress)),
      reinterpret_cast<const void* const*>(default_locale + 0x0CU),
      reinterpret_cast<const void* const*>(autodll_native_address(kNativeStaticMonetaryPreferredAddress)),
  };
}

}  // namespace

AutoDllLocaleCleanupDependencies&
autodll_locale_cleanup_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_locale_cleanup_dependencies() noexcept {
  default_state = make_default_state();
  dependencies = kDefaultDependencies;
}

void __cdecl release_autodll_locale_time_data(
    const std::uint8_t* data) noexcept {
  if (data == nullptr) return;
  constexpr std::array<std::uint32_t, 43> kOrder = {
      1, 2, 3, 4, 5, 6, 0, 8, 9, 10, 11, 12, 13, 7, 14, 15, 16,
      17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31,
      32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42};
  for (const auto index : kOrder) {
    void* value = nullptr;
    std::memcpy(&value, data + index * sizeof(void*), sizeof(value));
    dependencies.free_memory(value);
  }
}

void __cdecl release_autodll_locale_numeric_data(
    const void* const* data) noexcept {
  if (data == nullptr) return;
  const auto defaults = cleanup_defaults();
  for (std::size_t index = 0; index < 3; ++index) {
    const void* value = data[index];
    if (value != defaults.numeric[index] &&
        value != defaults.static_numeric[index]) {
      dependencies.free_memory(const_cast<void*>(value));
    }
  }
}

void __cdecl release_autodll_locale_monetary_data(
    const std::uint8_t* data) noexcept {
  if (data == nullptr) return;
  const auto defaults = cleanup_defaults();
  for (std::size_t index = 0; index < 7; ++index) {
    const void* value = nullptr;
    std::memcpy(&value, data + 0x0CU + index * sizeof(void*),
                sizeof(value));
    if (value != defaults.monetary[index] &&
        value != defaults.static_monetary[index]) {
      dependencies.free_memory(const_cast<void*>(value));
    }
  }
}

}  // namespace caocao::native
