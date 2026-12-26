#pragma once

#include <cstdint>

namespace caocao::native {

// Ghidra records these two support libraries at their preferred image base.
// Windows may relocate either library when both preferred ranges are occupied,
// so native field and callback addresses must always be translated through the
// module that actually owns them. When a module is not present, the preferred
// address is returned so isolated translated-function fixtures retain their
// original address model.
std::uintptr_t autodll_native_address(
    std::uintptr_t preferred_address) noexcept;
bool autodll_reference_image_is_mapped() noexcept;
std::uintptr_t koeicda_native_address(
    std::uintptr_t preferred_address) noexcept;

}  // namespace caocao::native
