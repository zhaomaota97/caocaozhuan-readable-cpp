#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRestoreLoadEntry = void(__cdecl*)(
    void* destination, std::uint32_t record_index) noexcept;
using ActionRestoreEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t argument,
    std::uint32_t mode) noexcept;

struct ActionRestoreSequenceDependencies {
  ActionRestoreLoadEntry load_record_40c00d;
  ActionRestoreEntry restore_45965d;
};

ActionRestoreSequenceDependencies&
action_restore_sequence_dependencies() noexcept;
void reset_action_restore_sequence_dependencies() noexcept;

// Native function 0x0044197B. For action indices below 0x1A, load unit-space
// record 0x28A + index into the 0xCC-byte native stack buffer and forward that
// buffer plus the index to the fixed receiver 0x004B5DF0 through 0x0045965D.
void __cdecl restore_disabled_action_44197b(
    std::uint32_t action_index) noexcept;

}  // namespace caocao::native
