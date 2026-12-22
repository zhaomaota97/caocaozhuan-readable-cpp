#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

using DialogIconLookupEntry = std::uintptr_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using DialogIconClearEntry = void*(__cdecl*)(
    void* destination, std::int32_t value, std::uint32_t bytes) noexcept;
using DialogIconMagnifyEntry = void(__cdecl*)(
    const std::uint8_t* pixels, std::uint8_t* output, std::uint32_t width,
    std::uint32_t height) noexcept;
using DialogIconSoundEntry = void(__fastcall*)(
    void* sound_state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using DialogIconFrameEntry = void(__cdecl*)() noexcept;
using DialogIconDrawEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, const void* bitmap,
    std::uint32_t include_backdrop) noexcept;
using DialogIconBlitEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint32_t width, std::int32_t height, const std::uint8_t* pixels,
    void* bitmap_header) noexcept;
using DialogIconActionEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, void* state,
    const void* overlay_bitmap) noexcept;
using DialogIconRefreshEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t state) noexcept;
using DialogIconDeadlineEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using DialogIconWaitEntry = void(__cdecl*)() noexcept;
using DialogIconClassEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using DialogIconActionSoundEntry = void(__cdecl*)(
    std::uint32_t selector) noexcept;
using DialogIconRecordEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t ignored) noexcept;
using DialogIconResourceResetEntry = void*(__fastcall*)(
    void* resource, void* unused_edx) noexcept;
using DialogIconResourceOpenEntry = bool(__fastcall*)(
    void* resource, void* unused_edx, const char* path) noexcept;
using DialogIconResourceDecodeEntry = std::uint32_t(__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index,
    void* output) noexcept;
using DialogIconResourceResultEntry = std::uint32_t(__fastcall*)(
    void* resource, void* unused_edx) noexcept;
using DialogIconReverseRowsEntry = void(__cdecl*)(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept;
using DialogIconTrackSelectEntry = std::uint32_t(__fastcall*)(
    void* bridge_state, void* unused_edx, std::uint32_t track) noexcept;

struct DialogIconRenderDependencies {
  DialogIconLookupEntry lookup_container;
  DialogIconClearEntry clear_buffer;
  DialogIconMagnifyEntry magnify_bitmap;
  DialogIconSoundEntry play_sound;
  DialogIconFrameEntry retain_frame;
  DialogIconFrameEntry release_frame;
  DialogIconDrawEntry draw_bitmap;
  DialogIconBlitEntry blit_bitmap;
};

struct DialogIconActionDependencies {
  DialogIconLookupEntry lookup_container;
  DialogIconMagnifyEntry magnify_bitmap;
  DialogIconSoundEntry play_sound;
  DialogIconFrameEntry retain_frame;
  DialogIconFrameEntry release_frame;
  DialogIconDrawEntry draw_bitmap;
  DialogIconBlitEntry blit_bitmap;
  DialogIconRefreshEntry refresh_action_image;
  DialogIconDeadlineEntry set_deadline;
  DialogIconWaitEntry wait_for_deadline;
  DialogIconClassEntry action_class;
  DialogIconActionSoundEntry play_action_sound;
  DialogIconRecordEntry linked_record_icon;
  DialogIconResourceResetEntry reset_resource;
  DialogIconResourceOpenEntry open_resource;
  DialogIconResourceDecodeEntry decode_resource;
  DialogIconResourceResultEntry close_resource;
  DialogIconResourceResultEntry destroy_resource;
  DialogIconReverseRowsEntry reverse_rows;
  DialogIconTrackSelectEntry select_track;
  const char* unit_special_path;
  const char* unit_attack_path;
  std::array<DialogIconActionEntry, 16> dispatch;
};

DialogIconRenderDependencies& dialog_icon_render_dependencies() noexcept;
void reset_dialog_icon_render_dependencies() noexcept;
DialogIconActionDependencies& dialog_icon_action_dependencies() noexcept;
void reset_dialog_icon_action_dependencies() noexcept;

// Native function 0x00443D8D. Clear the shared 0x4000-byte icon buffer, retain
// a render frame, draw the supplied overlay state, blit the empty 0x60-by-0x60
// icon at the record position, and release the frame.
void __fastcall draw_empty_dialog_icon(
    void* receiver, void* unused_edx, void* bitmap_header,
    const void* overlay_bitmap) noexcept;

// Native function 0x00443CE6. Magnify the selected 0x30-by-0x30 unit icon from
// resource slice 0x4800 into the shared 0x4000-byte buffer, play sound 8 with
// restart 1, then draw the 0x60-by-0x60 icon and release the frame.
void __fastcall draw_dialog_icon_variant_zero(
    void* receiver, void* unused_edx, void* bitmap_header,
    const void* overlay_bitmap) noexcept;

// Native function 0x00444243. Use the same unit-icon path as variant zero but
// read the source slice at resource offset 0x5100.
void __fastcall draw_dialog_icon_variant_eleven(
    void* receiver, void* unused_edx, void* bitmap_header,
    const void* overlay_bitmap) noexcept;

// Native function 0x00444CCF. Toggle the action image between states one and
// three, refresh the linked record, then draw the normal unit icon with sound
// six. The toggle is based on record byte 0x0E and preserves both refresh paths.
void __fastcall toggle_dialog_icon_state_record(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept;

// Native function 0x00444BBF. Magnify two consecutive 0x30-by-0x30 frames into
// the two 0x4000-byte shared icon slots, play sound eight, and alternate the
// frames six times with an eight-tick wait after each draw.
void __fastcall animate_alternating_dialog_icon(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept;

// Native function 0x00444DAD. Magnify two action frames, play sound six, then
// move the icon by one pixel in the direction selected by record byte 0x0E for
// four one-tick frames, holding each magnified frame for two updates.
void __fastcall animate_dialog_icon_short_step(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept;

// Native function 0x00444939. Begin with the linked record's action class and
// corresponding action sound, then animate four one-pixel steps with the
// opposite direction rule and two updates per magnified frame.
void __fastcall animate_dialog_icon_action_short_step(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept;

// Native function 0x00444A7C. Repeat action-class lookup and sound for each of
// four larger 0x18-pixel steps, with two updates per magnified frame.
void __fastcall animate_dialog_icon_action_long_step(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept;

// Native function 0x00443DFF. Load UNIT_SPC.E5 at the linked record's icon
// index, magnify image base 0x39C00, play sound eight, draw once, and destroy
// the temporary resource.
void __fastcall draw_loaded_unit_special_icon(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept;

// Native function 0x00443F51. Load the same special resource but use image base
// 0x38A00, conditionally reverse its 0x30-square rows into 0x43800 when state
// byte 0x0E is one, then magnify, sound and draw once.
void __fastcall draw_reversed_loaded_unit_special_icon(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept;

// Native function 0x004440F1. Load UNIT_SPC.E5 at the linked record's icon
// index and draw image base 0x39300 with sound eight, then destroy the resource.
void __fastcall draw_overlay_loaded_unit_special_icon(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept;

// Native function 0x004442EA. Load UNIT_ATK.E5 at the linked icon index, use
// the 0x40-square image at 0x3F800 (optionally row-reversed into 0x43800), and
// draw an 0x80-square icon offset by negative 0x10 on both axes.
void __fastcall draw_large_unit_attack_icon(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept;

// Native function 0x00444496. Decode four 0x40-square attack frames, play
// sound seven, and draw each frame once with a one-tick wait through the large
// icon path.
void __fastcall animate_unit_attack_frames(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept;

// Native function 0x004446D1. Load and magnify four UNIT_ATK.E5 frames, then
// play the attack sound and draw the complete four-frame sequence twice, with a
// two-tick wait after every frame.
void __fastcall animate_repeated_unit_attack_sequence(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept;

// Native function 0x00444EEA. Play the complete special-move sequence, request
// CD track 0x15, then reload UNIT_ATK.E5 and play the large attack sequence.
void __fastcall animate_detailed_unit_special_attack_sequence(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept;

// Native function 0x00445943. Build four alternating unit-icon frames, play
// both moving groups, reverse two more source frames, then play the final pair.
void __fastcall animate_mixed_unit_icon_sequence(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept;

// Native function 0x00448524. Select the front or back state record from the
// caller's side argument, swap the overlay object to the other slot, and invoke
// the action entry selected by the low byte of the action argument.
void __fastcall dispatch_dialog_icon_action(
    void* receiver, void* unused_edx, std::uint32_t side,
    std::uint32_t action) noexcept;

}  // namespace caocao::native
