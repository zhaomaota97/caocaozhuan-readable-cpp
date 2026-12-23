#pragma once

#include <cstdint>

namespace caocao::native {

using LogoResourceClearEntry = void* (*)(void* holder) noexcept;
using LogoResourceReadEntry = bool (*)(void* holder,
                                       const char* path) noexcept;
using LogoResourceBlockEntry = std::uint32_t (*)(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using LogoResourceDecodeEntry = std::uint32_t (*)(
    void* holder, std::int32_t index, std::uint8_t* output) noexcept;
using LogoResourceCloseEntry = std::uint32_t (*)(void* holder) noexcept;
using LogoResourceConfigurationReadEntry = std::uint8_t (__cdecl*)(
    std::uint32_t selector) noexcept;
using LogoResourceConfigurationWriteEntry = void (__cdecl*)(
    std::uint32_t selector, std::uint8_t value) noexcept;

struct LogoResourceModeDependencies {
  LogoResourceClearEntry clear_holder;
  LogoResourceReadEntry read_resource;
  LogoResourceBlockEntry locate_block;
  LogoResourceDecodeEntry decode_resource;
  LogoResourceCloseEntry close_holder;
  LogoResourceCloseEntry destroy_holder;
  LogoResourceConfigurationReadEntry read_configuration;
  LogoResourceConfigurationWriteEntry write_configuration;
};

LogoResourceModeDependencies& logo_resource_mode_dependencies() noexcept;
void reset_logo_resource_mode_dependencies() noexcept;

// Select a startup logo resource mode. The complete receiver dword is compared
// with the low byte of requested_mode, then the low byte is stored. Modes below
// four reload LOGO.E5 from the fixed block container and decode resource
// mode + 8. A nonzero update flag refreshes configuration byte 0x6B when its
// low byte differs. The returned byte is the receiver's byte zero before any
// store; the native routine writes AL only and has no contract for EAX's high
// 24 bits.
std::uint8_t __fastcall select_logo_resource_mode(
    void* receiver, void* unused_edx, std::uint32_t requested_mode,
    std::int32_t update_configuration) noexcept;

std::uint8_t __fastcall select_logo_resource_mode_with_hooks(
    void* receiver, void* unused_edx, std::uint32_t requested_mode,
    std::int32_t update_configuration,
    const LogoResourceModeDependencies& dependencies) noexcept;

}  // namespace caocao::native
