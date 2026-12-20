#pragma once

#include <caocao/native/startup_allocation_registration.hpp>

#include <cstdint>

namespace caocao::native {

// Native function 0x004019A4. Add up to the requested number of X/Y records
// from the supplied adjacent dword pairs, first reusing the remaining byte
// capacity and then registering separate allocations when that capacity is
// exhausted.
std::uint8_t add_scene_records_4019a4(
    void* object, std::uint8_t requested, const std::int32_t* positions,
    const StartupAllocationRegistrationDependencies& dependencies) noexcept;

std::uint8_t add_scene_records_4019a4(
    void* object, std::uint8_t requested,
    const std::int32_t* positions) noexcept;

}  // namespace caocao::native
