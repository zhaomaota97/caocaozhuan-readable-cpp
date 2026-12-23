#pragma once

#include <cstdint>

namespace caocao::native {

using PackedEffectSelectEntry = std::uint32_t (__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using PackedEffectDispatchEntry = void (__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept;

struct PackedEffectEventDependencies {
  PackedEffectSelectEntry select_value;
  PackedEffectDispatchEntry update_facing;
};

PackedEffectEventDependencies& packed_effect_event_dependencies() noexcept;
void reset_packed_effect_event_dependencies() noexcept;

std::uint32_t __cdecl dispatch_packed_effect_event(void* command) noexcept;
std::uint32_t __cdecl dispatch_packed_effect_event_with_hooks(
    void* command, const PackedEffectEventDependencies& hooks) noexcept;

}  // namespace caocao::native
