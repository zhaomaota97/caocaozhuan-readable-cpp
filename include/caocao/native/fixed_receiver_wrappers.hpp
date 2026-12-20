#pragma once

#include <cstdint>

namespace caocao::native {

using FixedReceiverMethodEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using FixedReceiverValueEntry = std::uint32_t(__cdecl*)(
    std::uint32_t value) noexcept;

struct FixedReceiverWrapperDependencies {
  FixedReceiverMethodEntry initialize_492f90_418a30;
  FixedReceiverMethodEntry destroy_492f90_418a10;
  FixedReceiverMethodEntry initialize_4b3d08_44f8a0;
  FixedReceiverMethodEntry destroy_4b3d08_44a2fc;
  FixedReceiverMethodEntry initialize_4b5e98_45f6b0;
  FixedReceiverMethodEntry destroy_4b5e98_45f720;
  FixedReceiverMethodEntry initialize_4b69b8_4743ce;
  FixedReceiverMethodEntry destroy_4b69b0_47463f;
  FixedReceiverMethodEntry destroy_4b6cc8_40e1f0;
  FixedReceiverValueEntry invoke_42b5f0;
};

FixedReceiverWrapperDependencies&
fixed_receiver_wrapper_dependencies() noexcept;
void reset_fixed_receiver_wrapper_dependencies() noexcept;

// Native function 0x004109BF. Initialize 0x00492F90 through 0x00418A30.
std::uint32_t __cdecl initialize_fixed_492f90_4109bf() noexcept;

// Native function 0x004109E0. Destroy 0x00492F90 through 0x00418A10.
std::uint32_t __cdecl destroy_fixed_492f90_4109e0() noexcept;

// Native function 0x00449A9F. Initialize 0x004B3D08 through 0x0044F8A0.
std::uint32_t __cdecl initialize_fixed_4b3d08_449a9f() noexcept;

// Native function 0x00449C9F. Destroy 0x004B3D08 through 0x0044A2FC.
std::uint32_t __cdecl destroy_fixed_4b3d08_449c9f() noexcept;

// Native function 0x0045E66A. Initialize 0x004B5E98 through 0x0045F6B0.
std::uint32_t __cdecl initialize_fixed_4b5e98_45e66a() noexcept;

// Native function 0x0045E68B. Destroy 0x004B5E98 through 0x0045F720.
std::uint32_t __cdecl destroy_fixed_4b5e98_45e68b() noexcept;

// Native function 0x00474380. Initialize 0x004B69B8 through 0x004743CE.
std::uint32_t __cdecl initialize_fixed_4b69b8_474380() noexcept;

// Native function 0x004743BF. Destroy 0x004B69B0 through 0x0047463F.
std::uint32_t __cdecl destroy_fixed_4b69b0_4743bf() noexcept;

// Native function 0x00479155. Destroy 0x004B6CC8 through 0x0040E1F0.
std::uint32_t __cdecl destroy_fixed_4b6cc8_479155() noexcept;

// Native function 0x0042B7B7. Invoke 0x0042B5F0 with the fixed argument one.
std::uint32_t __cdecl invoke_fixed_one_42b7b7() noexcept;

}  // namespace caocao::native
