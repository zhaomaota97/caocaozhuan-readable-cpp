#pragma once

#include <cstdint>

namespace caocao::native {

using RuntimeRegisteredCallback = std::uint32_t(__cdecl*)() noexcept;
using RuntimeTerminationContinuation = std::uint32_t(__cdecl*)() noexcept;

struct RuntimeRegisteredTerminationDependencies {
  RuntimeRegisteredCallback* callback_slot;
  RuntimeTerminationContinuation continuation;
};

RuntimeRegisteredTerminationDependencies&
runtime_registered_termination_dependencies() noexcept;
void reset_runtime_registered_termination_dependencies() noexcept;

// Recover 0x00482800: read global 0x0048F344 once, invoke its callback when
// non-null without retaining that callback's result, then return the complete
// 32-bit result of the separate termination entry 0x0048286E.
std::uint32_t __cdecl run_registered_runtime_termination() noexcept;

}  // namespace caocao::native
