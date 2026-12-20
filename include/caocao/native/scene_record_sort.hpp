#pragma once

namespace caocao::native {

// Native function 0x004017AF. Insertion-sort the count-delimited sequence of
// adjacent eight-byte records at +0x314 using the native signed cross-field
// comparison, swapping complete record pairs in place.
void __fastcall sort_scene_records_4017af(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
