#include <caocao/native/logo_resource_mode.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/configuration_block_access.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdio>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kLogoBlockContainer = 0x004AEB50U;
constexpr std::uint32_t kLogoResourceBlockOffset = 0x0001ABC0U;
constexpr std::uint32_t kLogoResourceFirstIndex = 0U;
constexpr std::uint32_t kLogoResourceCount = 4U;
constexpr std::uint32_t kLogoConfigurationSelector = 0x6BU;
constexpr const char* kLogoResourcePath = "LOGO.E5";

bool default_read_resource(void* holder, const char* path) noexcept {
  return read_lzss_resource(holder, path);
}

std::uint32_t default_locate_block(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(
      container, offset, first_index, count);
}

std::uint32_t default_decode_resource(
    void* holder, std::int32_t index, std::uint8_t* output) noexcept {
  return decode_lzss_resource(holder, nullptr, index, output);
}

std::uint32_t default_close_holder(void* holder) noexcept {
  return close_owned_handle(static_cast<std::uint32_t*>(holder));
}

std::uint32_t default_destroy_holder(void* holder) noexcept {
  return destroy_action_record(static_cast<std::uint32_t*>(holder));
}

std::uint8_t __cdecl default_read_configuration(
    std::uint32_t selector) noexcept {
  return read_configuration_block(selector);
}

void __cdecl default_write_configuration(
    std::uint32_t selector, std::uint8_t value) noexcept {
  write_configuration_block(selector, value);
}

constexpr LogoResourceModeDependencies kDefaultDependencies = {
    &clear_first_u32_and_return,
    &default_read_resource,
    &default_locate_block,
    &default_decode_resource,
    &default_close_holder,
    &default_destroy_holder,
    &default_read_configuration,
    &default_write_configuration,
};

LogoResourceModeDependencies dependencies = kDefaultDependencies;

}  // namespace

LogoResourceModeDependencies& logo_resource_mode_dependencies() noexcept {
  return dependencies;
}

void reset_logo_resource_mode_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __fastcall select_logo_resource_mode(
    void* receiver, void* unused_edx, std::uint32_t requested_mode,
    std::int32_t update_configuration) noexcept {
  return select_logo_resource_mode_with_hooks(
      receiver, unused_edx, requested_mode, update_configuration,
      dependencies);
}

std::uint8_t __fastcall select_logo_resource_mode_with_hooks(
    void* receiver, void*, std::uint32_t requested_mode,
    std::int32_t update_configuration,
    const LogoResourceModeDependencies& hooks) noexcept {
  const auto requested_byte = static_cast<std::uint8_t>(requested_mode);
  const auto previous = *static_cast<const std::uint8_t*>(receiver);
  const auto diagnostic = readable_runtime_trace_enabled() ||
                          readable_native_diagnostic_enabled();
  if (diagnostic) {
    std::fprintf(stderr,
                 "logo-mode begin receiver=%p requested=%02x previous=%02x "
                 "update=%ld\n",
                 receiver, static_cast<unsigned int>(requested_byte),
                 static_cast<unsigned int>(previous),
                 static_cast<long>(update_configuration));
    std::fflush(stderr);
  }

  std::uint32_t receiver_value = 0;
  std::memcpy(&receiver_value, receiver, sizeof(receiver_value));
  if (receiver_value != static_cast<std::uint32_t>(requested_byte)) {
    const std::uint32_t stored_value = requested_byte;
    std::memcpy(receiver, &stored_value, sizeof(stored_value));

    if (stored_value < 4U) {
      if (diagnostic) {
        std::fprintf(stderr, "logo-mode stage=reload index=%02x\n",
                     static_cast<unsigned int>(stored_value + 8U));
        std::fflush(stderr);
      }
      std::array<std::uint8_t, 0x100> holder;
      (void)hooks.clear_holder(holder.data());
      if (diagnostic) std::fprintf(stderr, "logo-mode stage=holder-cleared\n");
      (void)hooks.read_resource(holder.data(), kLogoResourcePath);
      if (diagnostic) std::fprintf(stderr, "logo-mode stage=resource-read\n");
      const auto block = hooks.locate_block(
          reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(kLogoBlockContainer)),
          kLogoResourceBlockOffset, kLogoResourceFirstIndex,
          kLogoResourceCount);
      if (diagnostic) {
        std::fprintf(stderr, "logo-mode stage=block=%08x\n",
                     static_cast<unsigned int>(block));
        std::fflush(stderr);
      }
      (void)hooks.decode_resource(
          holder.data(), static_cast<std::int32_t>(stored_value + 8U),
          reinterpret_cast<std::uint8_t*>(
              static_cast<std::uintptr_t>(block)));
      if (diagnostic) std::fprintf(stderr, "logo-mode stage=decoded\n");
      (void)hooks.close_holder(holder.data());
      if (diagnostic) std::fprintf(stderr, "logo-mode stage=holder-closed\n");
      (void)hooks.destroy_holder(holder.data());
      if (diagnostic) std::fprintf(stderr, "logo-mode stage=holder-destroyed\n");
    }
  }

  if (update_configuration != 0) {
    const auto configured = hooks.read_configuration(
        kLogoConfigurationSelector);
    if (requested_byte != configured) {
      hooks.write_configuration(
          kLogoConfigurationSelector, requested_byte);
    }
  }

  if (diagnostic) {
    std::fprintf(stderr, "logo-mode end result=%02x\n",
                 static_cast<unsigned int>(previous));
    std::fflush(stderr);
  }

  return previous;
}

}  // namespace caocao::native
