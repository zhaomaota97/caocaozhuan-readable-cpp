#include <caocao/native/koeicda_stack_overflow.hpp>

#include <caocao/native/koeicda_runtime.hpp>
#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeHeapModePreferredAddress = 0x10008920U;

std::uint32_t& heap_mode_value(std::uint32_t* configured) noexcept {
  if (configured == &koeicda_runtime_dependencies().heap_state.type &&
      native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(
        koeicda_native_address(kNativeHeapModePreferredAddress));
  }
  return *configured;
}

std::size_t __stdcall default_query(
    const void* address, KoeicdaMemoryBasicInformation* information,
    std::size_t length) noexcept {
  return ::VirtualQuery(
      address, reinterpret_cast<PMEMORY_BASIC_INFORMATION>(information),
      length);
}

void __stdcall default_get_system_info(void* information) noexcept {
  ::GetSystemInfo(reinterpret_cast<LPSYSTEM_INFO>(information));
}

void* __stdcall default_allocate(
    void* address, std::size_t size, std::uint32_t allocation_type,
    std::uint32_t protection) noexcept {
  return ::VirtualAlloc(address, size, allocation_type, protection);
}

int __stdcall default_protect(
    void* address, std::size_t size, std::uint32_t protection,
    std::uint32_t* old_protection) noexcept {
  DWORD previous = 0;
  const int result = ::VirtualProtect(
      address, size, protection, &previous);
  if (old_protection != nullptr) *old_protection = previous;
  return result;
}

const KoeicdaStackOverflowDependencies kDefaultDependencies = {
    &default_query,
    &default_get_system_info,
    &default_allocate,
    &default_protect,
    &koeicda_runtime_dependencies().heap_state.type,
};

KoeicdaStackOverflowDependencies dependencies = kDefaultDependencies;

}  // namespace

KoeicdaStackOverflowDependencies&
koeicda_stack_overflow_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_stack_overflow_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

int __cdecl reset_stack_overflow_guard() noexcept {
  auto& hooks = dependencies;
  std::uint8_t stack_anchor = 0U;
  KoeicdaMemoryBasicInformation information{};
  if (hooks.query(&stack_anchor, &information, sizeof(information)) == 0U) {
    return 0;
  }

  struct SystemInfoStorage {
    std::uint8_t bytes[0x24];
  } system_info{};
  hooks.get_system_info(&system_info);
  std::uint32_t page_size = 0;
  for (std::size_t index = 0; index < sizeof(page_size); ++index) {
    page_size |= static_cast<std::uint32_t>(system_info.bytes[4U + index])
                 << (index * 8U);
  }

  const auto stack = reinterpret_cast<std::uintptr_t>(&stack_anchor);
  const auto target_page_value =
      (~(static_cast<std::uintptr_t>(page_size) - 1U) & stack) - page_size;
  const std::uint32_t mode = heap_mode_value(hooks.heap_mode);
  const auto reserved_limit_value =
      reinterpret_cast<std::uintptr_t>(information.allocation_base) +
      static_cast<std::uintptr_t>(mode != 1U ? 2U : 17U) * page_size;
  if (target_page_value < reserved_limit_value) return 0;

  auto protect_address = target_page_value;
  if (mode != 1U) {
    auto* cursor = static_cast<void*>(information.allocation_base);
    for (;;) {
      if (hooks.query(cursor, &information, sizeof(information)) == 0U) {
        return 0;
      }
      cursor = reinterpret_cast<void*>(
          reinterpret_cast<std::uintptr_t>(cursor) + information.region_size);
      if ((information.state & 0x1000U) != 0U) break;
    }

    protect_address =
        reinterpret_cast<std::uintptr_t>(information.base_address);
    if ((information.protect & 0x100U) != 0U) return 1;
    if (target_page_value < protect_address) return 0;
    if (protect_address < reserved_limit_value) {
      protect_address = reserved_limit_value;
    }
    (void)hooks.allocate(
        reinterpret_cast<void*>(protect_address), page_size, 0x1000U, 4U);
  }

  std::uint32_t old_protection = 0;
  return hooks.protect(
      reinterpret_cast<void*>(protect_address), page_size,
      mode != 1U ? 0x104U : 1U,
      &old_protection);
}

}  // namespace caocao::native
