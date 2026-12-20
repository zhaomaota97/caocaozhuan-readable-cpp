#include <caocao/native/fixed_receiver_wrappers.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __fastcall unavailable_method(void*, void*) noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_value(std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __fastcall stop_direct_sound_adapter(
    void* receiver, void*) noexcept {
  stop_direct_sound_47463f(static_cast<DirectSoundState*>(receiver));
  return 0;
}

std::uint32_t __fastcall destroy_native_subobject_adapter(
    void* receiver, void*) noexcept {
  destroy_subobject_40e1f0(receiver);
  return 0;
}

constexpr FixedReceiverWrapperDependencies kDefaultDependencies = {
    &unavailable_method,
    &unavailable_method,
    &unavailable_method,
    &unavailable_method,
    &unavailable_method,
    &unavailable_method,
    &unavailable_method,
    &stop_direct_sound_adapter,
    &destroy_native_subobject_adapter,
    &unavailable_value,
};

FixedReceiverWrapperDependencies dependencies = kDefaultDependencies;

void* fixed_receiver(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

}  // namespace

FixedReceiverWrapperDependencies&
fixed_receiver_wrapper_dependencies() noexcept {
  return dependencies;
}

void reset_fixed_receiver_wrapper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl initialize_fixed_492f90_4109bf() noexcept {
  return fixed_receiver_wrapper_dependencies().initialize_492f90_418a30(
      fixed_receiver(0x00492F90U), nullptr);
}

std::uint32_t __cdecl destroy_fixed_492f90_4109e0() noexcept {
  return fixed_receiver_wrapper_dependencies().destroy_492f90_418a10(
      fixed_receiver(0x00492F90U), nullptr);
}

std::uint32_t __cdecl initialize_fixed_4b3d08_449a9f() noexcept {
  return fixed_receiver_wrapper_dependencies().initialize_4b3d08_44f8a0(
      fixed_receiver(0x004B3D08U), nullptr);
}

std::uint32_t __cdecl destroy_fixed_4b3d08_449c9f() noexcept {
  return fixed_receiver_wrapper_dependencies().destroy_4b3d08_44a2fc(
      fixed_receiver(0x004B3D08U), nullptr);
}

std::uint32_t __cdecl initialize_fixed_4b5e98_45e66a() noexcept {
  return fixed_receiver_wrapper_dependencies().initialize_4b5e98_45f6b0(
      fixed_receiver(0x004B5E98U), nullptr);
}

std::uint32_t __cdecl destroy_fixed_4b5e98_45e68b() noexcept {
  return fixed_receiver_wrapper_dependencies().destroy_4b5e98_45f720(
      fixed_receiver(0x004B5E98U), nullptr);
}

std::uint32_t __cdecl initialize_fixed_4b69b8_474380() noexcept {
  return fixed_receiver_wrapper_dependencies().initialize_4b69b8_4743ce(
      fixed_receiver(0x004B69B8U), nullptr);
}

std::uint32_t __cdecl destroy_fixed_4b69b0_4743bf() noexcept {
  return fixed_receiver_wrapper_dependencies().destroy_4b69b0_47463f(
      fixed_receiver(0x004B69B0U), nullptr);
}

std::uint32_t __cdecl destroy_fixed_4b6cc8_479155() noexcept {
  return fixed_receiver_wrapper_dependencies().destroy_4b6cc8_40e1f0(
      fixed_receiver(0x004B6CC8U), nullptr);
}

std::uint32_t __cdecl invoke_fixed_one_42b7b7() noexcept {
  return fixed_receiver_wrapper_dependencies().invoke_42b5f0(1U);
}

}  // namespace caocao::native
