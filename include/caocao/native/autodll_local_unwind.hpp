#pragma once

#include <caocao/native/local_unwind.hpp>

#include <cstdint>

namespace caocao::native {

using AutoDllLocalUnwindCaptureEntry = void(__cdecl*)(
    std::uint32_t selected_value, std::uint32_t cleanup_entry) noexcept;

AutoDllLocalUnwindCaptureEntry&
autodll_local_unwind_capture_dependencies() noexcept;
void reset_autodll_local_unwind_capture_dependencies() noexcept;

// Native entry 0x10004382: walk AutoDLL's exception cleanup chain with the
// module-local registration handler 0x10004360 and capture each enabled
// cleanup through AutoDLL's exception-context primitive.
void __cdecl local_unwind2_autodll(
    LocalUnwindRegistration* registration, std::int32_t stop_index) noexcept;

}  // namespace caocao::native
