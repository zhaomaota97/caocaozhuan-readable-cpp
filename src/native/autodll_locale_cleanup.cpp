#include <caocao/native/autodll_locale_cleanup.hpp>

#include <cstdlib>
#include <cstring>

namespace caocao::native {
namespace {

AutoDllLocaleCleanupState default_state{};

void __cdecl default_free(void* memory) noexcept {
  std::free(memory);
}

const AutoDllLocaleCleanupDependencies kDefaultDependencies = {
    &default_state,
    &default_free,
};

AutoDllLocaleCleanupDependencies dependencies = kDefaultDependencies;

}  // namespace

AutoDllLocaleCleanupDependencies&
autodll_locale_cleanup_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_locale_cleanup_dependencies() noexcept {
  default_state = AutoDllLocaleCleanupState{};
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
  for (std::size_t index = 0; index < 3; ++index) {
    const void* value = data[index];
    if (value != dependencies.state->default_numeric[index] &&
        value != dependencies.state->static_numeric[index]) {
      dependencies.free_memory(const_cast<void*>(value));
    }
  }
}

void __cdecl release_autodll_locale_monetary_data(
    const std::uint8_t* data) noexcept {
  if (data == nullptr) return;
  for (std::size_t index = 0; index < 7; ++index) {
    const void* value = nullptr;
    std::memcpy(&value, data + 0x0CU + index * sizeof(void*),
                sizeof(value));
    if (value != dependencies.state->default_monetary[index] &&
        value != dependencies.state->static_monetary[index]) {
      dependencies.free_memory(const_cast<void*>(value));
    }
  }
}

}  // namespace caocao::native
