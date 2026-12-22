#pragma once

#include <cstdint>

namespace caocao::native {

using ActionCommandPackedValueEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t selector) noexcept;
using ActionCommandGlobalStatusEntry = std::uint8_t(__cdecl*)() noexcept;
using ActionCommandIdentityEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionCommandDirectEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint8_t command, std::uint8_t value,
    std::int32_t prepare_visual) noexcept;
using ActionCommandPostEntry = void(__cdecl*)(
    std::uint32_t action_index) noexcept;
using ActionCommandAreaEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint8_t x_begin,
    std::uint8_t y_begin, std::uint8_t x_end, std::uint8_t y_end,
    std::uint8_t action_group, std::uint8_t command,
    std::uint8_t value) noexcept;

struct ActionCommandDispatchDependencies {
  ActionCommandPackedValueEntry select_packed_value;
  ActionCommandGlobalStatusEntry global_status;
  ActionCommandIdentityEntry validate_configured_identity;
  ActionCommandIdentityEntry unit_configuration;
  ActionCommandIdentityEntry unit_identity;
  ActionCommandDirectEntry apply_direct;
  ActionCommandPostEntry post_update;
  ActionCommandAreaEntry apply_area;
};

ActionCommandDispatchDependencies&
action_command_dispatch_dependencies() noexcept;
void reset_action_command_dispatch_dependencies() noexcept;

// Native function 0x004150E7. Parse the packed command record in its fixed
// selector order, resolve the direct or area target, and dispatch commands
// 0..8. Parsing is sequential, so every failed selector leaves the captured
// command cursor immediately after the rejected word.
std::uint32_t __cdecl dispatch_action_command_4150e7(
    void* packed_command) noexcept;

}  // namespace caocao::native
