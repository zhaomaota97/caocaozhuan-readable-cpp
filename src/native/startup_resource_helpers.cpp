#include <caocao/native/startup_resource_helpers.hpp>

#include <caocao/native/avi_playback.hpp>
#include <caocao/native/file_open.hpp>
#include <caocao/native/fixed_receiver_wrappers.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_attract_loop.hpp>
#include <caocao/native/startup_scene_sequences.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>
#include <cstdio>

namespace caocao::native {

std::uint32_t __fastcall allocate_memory_holder(
    void* holder, void* unused_edx, std::uintptr_t size,
    std::uint8_t flags) noexcept;

namespace {

void trace_shutdown_step(char step) noexcept {
  if (!readable_runtime_trace_enabled()) return;
  std::fputc('|', stderr);
  std::fputc('D', stderr);
  std::fputc(step, stderr);
  std::fputc('|', stderr);
  std::fflush(stderr);
}

std::uint32_t __fastcall allocate_startup_resource(
    void* receiver, void* edx, std::uint32_t size,
    std::uint32_t mode) noexcept {
  return allocate_memory_holder(
      receiver, edx, size, static_cast<std::uint8_t>(mode));
}

void __cdecl fatal_startup_resource(const char* message) noexcept {
  (void)release_renderer_state(
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(message)));
}

std::uint32_t __fastcall load_startup_logo(
    void* receiver, void*, const char* name) noexcept {
  return read_lzss_resource(receiver, name) ? 1U : 0U;
}

std::uint32_t __fastcall load_startup_message(
    void* receiver, void*, const char* name,
    std::uint32_t mode) noexcept {
  return static_cast<NativeFileHandle*>(receiver)->open_file_with_retry(
      name, static_cast<std::uint16_t>(mode));
}

std::uint16_t __fastcall startup_status_word(
    const void* receiver, void*) noexcept {
  return field_u16_compare_session_mode0(receiver);
}

void __cdecl startup_audio_control(std::uint32_t value) noexcept {
  enable_game_menu(value);
}

void __cdecl startup_configure_mci(
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth, std::uint32_t fifth) noexcept {
  (void)play_avi(
      fixed_string_state().data(),
      reinterpret_cast<void*>(game_window_handle()),
      static_cast<std::uint16_t>(first), static_cast<std::int32_t>(second),
      static_cast<std::int32_t>(third), static_cast<std::int32_t>(fourth),
      0U, fifth);
}

void __cdecl shutdown_startup_runtime(std::uint32_t mode) noexcept {
  (void)destroy_game_runtime(mode);
}

constexpr StartupResourceDependencies kDefaultDependencies = {
    &allocate_startup_resource,
    &fatal_startup_resource,
    &load_startup_logo,
    &load_startup_message,
    &startup_status_word,
    &startup_audio_control,
    &startup_configure_mci,
    &initialize_startup_scene_run,
    &run_startup_attract_loop,
    &shutdown_startup_runtime,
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
  if (access.allocate_startup_resource_dependencies(
          native_pointer(receiver), nullptr, size, 1U) == 0U) {
    access.fatal(native_text(message));
  }
}

bool startup_audio_suppressed() noexcept {
  return (startup_resource_dependencies().status_word(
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

void __cdecl initialize_primary_startup_buffers() noexcept {
  allocate_or_fail(0x004AF478U, 0x00012200U, 0x0048C7B0U);
  allocate_or_fail(0x004A1110U, 0x00001400U, 0x0048C7BCU);
  allocate_or_fail(0x004AAB68U, 0x00044C00U, 0x0048C7C8U);
  allocate_or_fail(0x004AF4A8U, 0x00000640U, 0x0048C7D0U);
  allocate_or_fail(0x004AE4C8U, 0x00044C00U, 0x0048C7D8U);
  allocate_or_fail(0x004AEB50U, 0x00027100U, 0x0048C7DCU);
  allocate_or_fail(0x004AF490U, 0x00005000U, 0x0048C7E4U);
  initialize_secondary_startup_buffers();
}

void __cdecl initialize_secondary_startup_buffers() noexcept {
  allocate_or_fail(0x004AE4A8U, 0x00384000U, 0x0048C7ECU);
  allocate_or_fail(0x004AAB80U, 0x002C7900U, 0x0048C7F4U);
  allocate_or_fail(0x004AEB38U, 0x00019000U, 0x0048C800U);
}

void __cdecl bind_startup_resources() noexcept {
  auto& access = startup_resource_dependencies();
  (void)access.load_logo(
      native_pointer(0x004AC640U), nullptr, native_text(0x0048BB08U));
  (void)access.load_logo(
      native_pointer(0x004AC538U), nullptr, native_text(0x0048BB38U));
  (void)access.load_message(
      native_pointer(0x004AE4BCU), nullptr, native_text(0x0048BB68U), 0U);
}

void __cdecl configure_startup_audio() noexcept {
  if (startup_audio_suppressed()) return;
  auto& access = startup_resource_dependencies();
  access.control_audio(0U);
  access.configure_mci(0U, 0U, 1U, 0U, 0U);
}

void __cdecl configure_attract_audio() noexcept {
  if (startup_audio_suppressed()) return;
  auto& access = startup_resource_dependencies();
  access.control_audio(0U);
  access.configure_mci(3U, 0U, 0U, 0U, 0x14U);
}

void __cdecl dispatch_startup_scene() noexcept {
  auto& access = startup_resource_dependencies();
  if (access.startup_scene() != 0U) {
    trace_shutdown_step('A');
    access.startup_attract();
    trace_shutdown_step('B');
  }
  trace_shutdown_step('C');
  access.shutdown(1U);
  trace_shutdown_step('D');
}

}  // namespace caocao::native
