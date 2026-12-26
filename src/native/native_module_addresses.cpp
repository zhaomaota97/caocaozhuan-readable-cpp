#include <caocao/native/native_module_addresses.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSupportImageBase = 0x10000000U;

std::uintptr_t relocated_module_address(
    const char* module_name, std::uintptr_t preferred_address) noexcept {
  if (preferred_address < kSupportImageBase) return preferred_address;
  const HMODULE module = ::GetModuleHandleA(module_name);
  if (module == nullptr) return preferred_address;
  const auto actual_base = reinterpret_cast<std::uintptr_t>(module);
  return actual_base + (preferred_address - kSupportImageBase);
}

}  // namespace

std::uintptr_t autodll_native_address(
    std::uintptr_t preferred_address) noexcept {
  return relocated_module_address("AutoDLL.dll", preferred_address);
}

std::uintptr_t koeicda_native_address(
    std::uintptr_t preferred_address) noexcept {
  return relocated_module_address("Koeicda.dll", preferred_address);
}

}  // namespace caocao::native
