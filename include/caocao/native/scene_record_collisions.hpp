#pragma once

namespace caocao::native {

// Native function 0x004018BD. Rebuild the one-dword collision flags at
// +0xA5C for every counted scene record, comparing signed 32-bit X/Y bounds
// against the current record and every earlier record.
void __fastcall mark_scene_record_collisions_4018bd(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
