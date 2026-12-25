#pragma once

#include <caocao/native/wrapper_helpers.hpp>

namespace caocao::native {

// Build the native executable's first static-initializer table.
StartupCallbackTable make_native_startup_initializer_table() noexcept;

}  // namespace caocao::native
