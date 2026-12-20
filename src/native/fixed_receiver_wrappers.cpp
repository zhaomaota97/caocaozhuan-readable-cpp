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

std::uint32_t __cdecl unavailable_no_arg() noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_message(const char*, std::uint32_t) noexcept {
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

std::uint32_t __fastcall release_fixed_memory_adapter(
    void* receiver, void*) noexcept {
  using RawEntry = std::uint32_t(__fastcall*)(void*, void*);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0047F9B6U))(receiver, nullptr);
}

std::uint32_t __cdecl show_native_message_adapter(
    const char* format, std::uint32_t value) noexcept {
  using RawEntry = std::uint32_t(__cdecl*)(const char*, std::uint32_t);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00474BD7U))(format, value);
}

std::uint32_t __cdecl finish_palette_and_input_adapter() noexcept {
  using RawEntry = std::uint32_t(__cdecl*)();
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0041E68FU))();
}

std::uint32_t __cdecl release_renderer_surfaces_adapter() noexcept {
  using RawEntry = std::uint32_t(__cdecl*)();
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0047D107U))();
}

std::uint32_t __fastcall finalize_fixed_4bcbc4_adapter(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  using RawEntry = std::uint32_t(__thiscall*)(
      void*, std::uint32_t, std::uint32_t);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00480538U))(receiver, first, second);
}

std::uint32_t __cdecl exit_process_adapter(std::uint32_t value) noexcept {
  using RawEntry = std::uint32_t(__cdecl*)(std::uint32_t);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0047F304U))(value);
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
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &show_native_message_adapter,
    &finish_palette_and_input_adapter,
    &release_renderer_surfaces_adapter,
    &finalize_fixed_4bcbc4_adapter,
    &exit_process_adapter,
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

std::uint32_t __cdecl release_final_memory_holders_42b5cd() noexcept {
  auto& hooks = fixed_receiver_wrapper_dependencies();
  auto result = hooks.release_4ae4a8_47f9b6(
      fixed_receiver(0x004AE4A8U), nullptr);
  result = hooks.release_4aab80_47f9b6(
      fixed_receiver(0x004AAB80U), nullptr);
  return hooks.release_4aeb38_47f9b6(
      fixed_receiver(0x004AEB38U), nullptr);
}

std::uint32_t __cdecl release_memory_holders_42b57d() noexcept {
  auto& hooks = fixed_receiver_wrapper_dependencies();
  auto result = hooks.release_4af478_47f9b6(
      fixed_receiver(0x004AF478U), nullptr);
  result = hooks.release_4a1110_47f9b6(
      fixed_receiver(0x004A1110U), nullptr);
  result = hooks.release_4aab68_47f9b6(
      fixed_receiver(0x004AAB68U), nullptr);
  result = hooks.release_4af4a8_47f9b6(
      fixed_receiver(0x004AF4A8U), nullptr);
  result = hooks.release_4ae4c8_47f9b6(
      fixed_receiver(0x004AE4C8U), nullptr);
  result = hooks.release_4af490_47f9b6(
      fixed_receiver(0x004AF490U), nullptr);
  result = hooks.release_4aeb50_47f9b6(
      fixed_receiver(0x004AEB50U), nullptr);
  return release_final_memory_holders_42b5cd();
}

std::uint32_t __cdecl release_renderer_state_42b540(
    std::uint32_t message_value) noexcept {
  auto& hooks = fixed_receiver_wrapper_dependencies();
  auto result = hooks.show_message_474bd7(
      reinterpret_cast<const char*>(
          static_cast<std::uintptr_t>(0x0048C778U)),
      message_value);
  result = hooks.finish_palette_and_input_41e68f();
  result = release_memory_holders_42b57d();
  result = hooks.finalize_fixed_4bcbc4_480538(
      fixed_receiver(0x004BCBC4U), nullptr, 0U, 1U);
  result = hooks.release_renderer_surfaces_47d107();
  return hooks.exit_process_47f304(0U);
}

}  // namespace caocao::native
