#pragma once

#include <cstdint>

namespace caocao::native {

using CallSettingFrameEntry =
    std::uint32_t(__stdcall*)(void* callback, void* frame_object,
                              std::int32_t call_type) noexcept;

CallSettingFrameEntry& call_setting_frame_dependencies() noexcept;
void reset_call_setting_frame_dependencies() noexcept;

// Install a native one-shot exception registration around the recovered
// CallSettingFrame operation. The frame stores the handler, frame object,
// callback object and state seed plus one, then the previous registration is
// restored before the CallSettingFrame result is returned.
std::uint32_t __cdecl call_frame_with_exception_handler(
    void* frame_object, void* handler_data, void* callback,
    std::uint32_t state_seed, std::int32_t call_type) noexcept;

}  // namespace caocao::native
