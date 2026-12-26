#include <caocao/native/native_module_addresses.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSupportImageBase = 0x10000000U;
constexpr std::uintptr_t kAutoDllDataProbeOffset = 0x9030U;

bool is_writable_mapping(std::uintptr_t address) noexcept {
  MEMORY_BASIC_INFORMATION information{};
  if (::VirtualQuery(reinterpret_cast<const void*>(address), &information,
                     sizeof(information)) != sizeof(information) ||
      information.State != MEM_COMMIT ||
      (information.Protect & (PAGE_GUARD | PAGE_NOACCESS)) != 0U) {
    return false;
  }
  switch (information.Protect & 0xffU) {
    case PAGE_READWRITE:
    case PAGE_WRITECOPY:
    case PAGE_EXECUTE_READWRITE:
    case PAGE_EXECUTE_WRITECOPY:
      return true;
    default:
      return false;
  }
}

std::uintptr_t reference_autodll_base() noexcept {
  const HMODULE reference_module = ::GetModuleHandleA("AutoDLLCore.dll");
  if (reference_module != nullptr) {
    const auto base = reinterpret_cast<std::uintptr_t>(reference_module);
    if (is_writable_mapping(base + kAutoDllDataProbeOffset)) return base;
  }

  const HMODULE canonical_module = ::GetModuleHandleA("AutoDLL.dll");
  if (canonical_module != nullptr) {
    const auto base = reinterpret_cast<std::uintptr_t>(canonical_module);
    if (is_writable_mapping(base + kAutoDllDataProbeOffset)) return base;
  }

  if (is_writable_mapping(kSupportImageBase + kAutoDllDataProbeOffset)) {
    return kSupportImageBase;
  }
  return 0U;
}

std::uintptr_t relocated_module_address(
    const char* module_name, std::uintptr_t preferred_address,
    std::uintptr_t selected_base) noexcept {
  if (preferred_address < kSupportImageBase) return preferred_address;
  if (selected_base != 0U) {
    return selected_base + (preferred_address - kSupportImageBase);
  }
  const HMODULE module = ::GetModuleHandleA(module_name);
  return module == nullptr
             ? preferred_address
             : reinterpret_cast<std::uintptr_t>(module) +
                   (preferred_address - kSupportImageBase);
}

}  // namespace

std::uintptr_t autodll_native_address(
    std::uintptr_t preferred_address) noexcept {
  return relocated_module_address("AutoDLL.dll", preferred_address,
                                  reference_autodll_base());
}

bool autodll_reference_image_is_mapped() noexcept {
  return reference_autodll_base() != 0U;
}

std::uintptr_t koeicda_native_address(
    std::uintptr_t preferred_address) noexcept {
  return relocated_module_address("Koeicda.dll", preferred_address, 0U);
}

}  // namespace caocao::native
