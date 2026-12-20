#pragma once

#include <cstdint>

namespace caocao::native {

using StartupAllocationSwapRetryEntry = std::uint32_t (__cdecl*)(
    std::uint32_t value) noexcept;
using StartupAllocationAllocateEntry = std::uint32_t (__cdecl*)(
    std::uint32_t size) noexcept;

struct StartupAllocationRegistrationDependencies {
  StartupAllocationSwapRetryEntry swap_retry;
  StartupAllocationAllocateEntry allocate;
};

// Native function 0x00401386. Register a private-heap allocation in the scene
// table at +0xDFC while temporarily disabling retry, then increment the byte
// count at +0x319 only when the stored allocation is non-null.
std::uint32_t register_scene_allocation_401386(
    void* object, std::uint32_t size,
    const StartupAllocationRegistrationDependencies& dependencies) noexcept;

std::uint32_t register_scene_allocation_401386(
    void* object, std::uint32_t size) noexcept;

const StartupAllocationRegistrationDependencies&
default_startup_allocation_registration_dependencies_401386() noexcept;

}  // namespace caocao::native
