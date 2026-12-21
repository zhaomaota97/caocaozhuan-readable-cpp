#pragma once

#include <cstdint>

namespace caocao::native {

using SequenceStatusSelectorEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t selector) noexcept;
using SequenceStatusByteEntry = void(__cdecl*)(
    std::uint8_t* record, std::uint32_t value) noexcept;
using SequenceStatusTrackEntry = std::uint32_t(__fastcall*)(
    void* holder, void* unused_edx, std::uint32_t track) noexcept;
using SequenceStatusDestroyEntry = std::uint32_t(__fastcall*)(
    void* holder, void* unused_edx) noexcept;

struct SequenceStatusDependencies {
  SequenceStatusSelectorEntry select_value;
  SequenceStatusByteEntry set_status_byte;
  SequenceStatusTrackEntry select_track;
  SequenceStatusDestroyEntry destroy_track;
};

SequenceStatusDependencies& sequence_status_dependencies() noexcept;
void reset_sequence_status_dependencies() noexcept;

// Native function 0x0041581C, sequence command 0x24. Select packed value 9;
// the low-word sentinel 0x8000 returns 5. A low word of 0xFF publishes that
// byte to the fixed status record and destroys the fixed CD-audio holder.
// Every other low word selects that unsigned 16-bit value plus two on the
// fixed CD-audio holder. Both non-sentinel paths return 1.
std::uint32_t __cdecl select_sequence_status_41581c(void* object) noexcept;

}  // namespace caocao::native
