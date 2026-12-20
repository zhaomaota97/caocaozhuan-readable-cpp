#include <caocao/native/startup_resource_helpers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __fastcall unavailable_allocate(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

void __cdecl unavailable_fatal(const char*) noexcept {}

std::uint32_t __fastcall unavailable_load(
    void*, void*, const char*) noexcept {
  return 0;
}

std::uint32_t __fastcall unavailable_message_load(
    void*, void*, const char*, std::uint32_t) noexcept {
  return 0;
}

std::uint16_t __fastcall unavailable_status_word(
    const void*, void*) noexcept {
  return 0;
}

void __cdecl unavailable_audio_control(std::uint32_t) noexcept {}

void __cdecl unavailable_mci_configure(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept {}

std::uint32_t __cdecl unavailable_scene() noexcept {
  return 0;
}

void __cdecl unavailable_action() noexcept {}

void __cdecl unavailable_shutdown(std::uint32_t) noexcept {}

constexpr StartupResourceDependencies kDefaultDependencies = {
    &unavailable_allocate,
    &unavailable_fatal,
    &unavailable_load,
    &unavailable_message_load,
    &unavailable_status_word,
    &unavailable_audio_control,
    &unavailable_mci_configure,
    &unavailable_scene,
    &unavailable_action,
    &unavailable_shutdown,
};

StartupResourceDependencies dependencies = kDefaultDependencies;

void* native_pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

const char* native_text(std::uint32_t value) noexcept {
  return reinterpret_cast<const char*>(static_cast<std::uintptr_t>(value));
}

void allocate_or_fail(
    std::uint32_t receiver, std::uint32_t size,
    std::uint32_t message) noexcept {
  auto& access = startup_resource_dependencies();
  if (access.allocate_47f975(
          native_pointer(receiver), nullptr, size, 1U) == 0U) {
    access.fatal_42b540(native_text(message));
  }
}

bool startup_audio_suppressed() noexcept {
  return (startup_resource_dependencies().status_word_42a910(
              native_pointer(0x004B0770U), nullptr) &
          0x0200U) != 0U;
}

}  // namespace

StartupResourceDependencies& startup_resource_dependencies() noexcept {
  return dependencies;
}

void reset_startup_resource_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl initialize_primary_startup_buffers_42bac8() noexcept {
  allocate_or_fail(0x004AF478U, 0x00012200U, 0x0048C7B0U);
  allocate_or_fail(0x004A1110U, 0x00001400U, 0x0048C7BCU);
  allocate_or_fail(0x004AAB68U, 0x00044C00U, 0x0048C7C8U);
  allocate_or_fail(0x004AF4A8U, 0x00000640U, 0x0048C7D0U);
  allocate_or_fail(0x004AE4C8U, 0x00044C00U, 0x0048C7D8U);
  allocate_or_fail(0x004AEB50U, 0x00027100U, 0x0048C7DCU);
  allocate_or_fail(0x004AF490U, 0x00005000U, 0x0048C7E4U);
  initialize_secondary_startup_buffers_42bbc0();
}

void __cdecl initialize_secondary_startup_buffers_42bbc0() noexcept {
  allocate_or_fail(0x004AE4A8U, 0x00384000U, 0x0048C7ECU);
  allocate_or_fail(0x004AAB80U, 0x002C7900U, 0x0048C7F4U);
  allocate_or_fail(0x004AEB38U, 0x00019000U, 0x0048C800U);
}

void __cdecl bind_startup_resources_42bc2b() noexcept {
  auto& access = startup_resource_dependencies();
  (void)access.load_logo_41fb35(
      native_pointer(0x004AC640U), nullptr, native_text(0x0048BB08U));
  (void)access.load_logo_41fb35(
      native_pointer(0x004AC538U), nullptr, native_text(0x0048BB38U));
  (void)access.load_message_418f5c(
      native_pointer(0x004AE4BCU), nullptr, native_text(0x0048BB68U), 0U);
}

void __cdecl configure_startup_audio_42bf1e() noexcept {
  if (startup_audio_suppressed()) return;
  auto& access = startup_resource_dependencies();
  access.control_audio_4759bc(0U);
  access.configure_mci_41f862(0U, 0U, 1U, 0U, 0U);
}

void __cdecl configure_attract_audio_42bf54() noexcept {
  if (startup_audio_suppressed()) return;
  auto& access = startup_resource_dependencies();
  access.control_audio_4759bc(0U);
  access.configure_mci_41f862(3U, 0U, 0U, 0U, 0x14U);
}

void __cdecl dispatch_startup_scene_42b941() noexcept {
  auto& access = startup_resource_dependencies();
  if (access.startup_scene_42b95e() != 0U) {
    access.startup_attract_42bf8a();
  }
  access.shutdown_42b5f0(1U);
}

}  // namespace caocao::native
