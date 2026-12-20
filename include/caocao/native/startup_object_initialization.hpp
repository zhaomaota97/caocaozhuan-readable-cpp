#pragma once

namespace caocao::native {

// Native function 0x004033B0. Initialize the first render block, clear three
// 0xA0-byte arrays and the dword at +0x294, then return the receiver unchanged.
void* initialize_scene_storage_4033b0(void* object) noexcept;

// Native function 0x00401265. Initialize the complete 0x004917B0 scene object
// through the verified storage initializer and clear every remaining member.
void* initialize_large_scene_401265(void* object) noexcept;

// Native function 0x00403510. Initialize the fixed 0x00492788 registry object
// through the verified scalar initializers and clear the remaining members.
void* initialize_registry_state_403510(void* object) noexcept;

}  // namespace caocao::native
