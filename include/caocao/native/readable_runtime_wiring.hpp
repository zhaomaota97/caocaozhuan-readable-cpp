#pragma once

namespace caocao::native {

void install_readable_runtime_dependencies() noexcept;

void set_readable_runtime_trace(bool enabled) noexcept;
bool readable_runtime_trace_enabled() noexcept;
void set_readable_native_diagnostic(bool enabled) noexcept;
bool readable_native_diagnostic_enabled() noexcept;

// Map restored native dialog-procedure addresses to their readable
// implementations before passing them to Win32. Dialog templates still
// contain the original image's fixed addresses, while restored functions
// execute from the host module. Unknown addresses are preserved unchanged.
void* resolve_readable_dialog_procedure(void* procedure) noexcept;

}  // namespace caocao::native
