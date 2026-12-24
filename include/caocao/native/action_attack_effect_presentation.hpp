#pragma once

#include <cstdint>

namespace caocao::native {

using AttackEffectConstructEntry = void* (__fastcall*)(void*, void*);
using AttackEffectOpenEntry = bool (__fastcall*)(
    void*, void*, const char*);
using AttackEffectDecodeEntry = std::uint32_t (__fastcall*)(
    void*, void*, std::int32_t, void*);
using AttackEffectCloseEntry = std::uint32_t (__fastcall*)(
    std::uint32_t*);
using AttackEffectLookupEntry = std::uint32_t (__fastcall*)(
    void*, std::uint32_t, std::uint32_t, std::uint32_t);
using AttackEffectIconEntry = std::uint8_t (__fastcall*)(
    const void*, void*, std::uint32_t);
using AttackEffectStateEntry = std::uint8_t (__fastcall*)(
    const void*, void*);
using AttackEffectRecordEntry = void (__fastcall*)(
    void*, void*, std::uint32_t);
using AttackEffectMethodEntry = void (__fastcall*)(void*, void*);
using AttackEffectCoordinatesEntry = std::uint8_t* (__fastcall*)(
    const void*, void*);
using AttackEffectCopyCoordinatesEntry = std::uint8_t* (__fastcall*)(
    std::uint8_t*, void*, const std::uint8_t*);
using AttackEffectSetOriginEntry = void (__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t);
using AttackEffectReverseEntry = void (__cdecl*)(
    std::uint16_t, std::int32_t, std::uintptr_t, std::uintptr_t);
using AttackEffectRelativeTileEntry = std::uint16_t* (__cdecl*)(
    std::uint16_t*, std::uint32_t);
using AttackEffectTileOriginEntry = std::uint64_t (__cdecl*)(
    std::uint16_t);
using AttackEffectCaptureEntry = void (__cdecl*)(
    std::int32_t, std::int32_t, std::uint32_t, std::int32_t,
    std::uint8_t*);
using AttackEffectTileDrawEntry = void (__cdecl*)(
    std::int32_t, std::int32_t);
using AttackEffectRenderEntry = void (__cdecl*)(
    std::int32_t, std::int32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, const std::uint8_t*);
using AttackEffectBitmapEntry = void (__cdecl*)(
    std::int32_t, std::int32_t, std::uint32_t, std::int32_t,
    const std::uint8_t*, std::uint32_t);
using AttackEffectFrameEntry = void (__cdecl*)();
using AttackEffectDeadlineEntry = void (__fastcall*)(
    void*, void*, std::uint32_t);
using AttackEffectSoundEntry = void (__fastcall*)(
    void*, std::int32_t, std::int32_t);
using AttackEffectClockEntry = std::uint32_t (__cdecl*)();
using AttackEffectModeEntry = std::uint32_t (__cdecl*)(
    std::uint32_t, const void*, std::uintptr_t);
using AttackEffectPointerEntry = std::uintptr_t (__fastcall*)(
    const void*, void*);
using AttackEffectSelectImageEntry = void (__cdecl*)(
    std::uint8_t, std::uint8_t);

struct AttackEffectPresentationDependencies {
  AttackEffectConstructEntry construct_resource;
  AttackEffectOpenEntry open_resource;
  AttackEffectDecodeEntry decode_resource;
  AttackEffectCloseEntry close_resource;
  AttackEffectLookupEntry lookup_container;
  AttackEffectIconEntry action_icon;
  AttackEffectDeadlineEntry set_deadline;
  AttackEffectSoundEntry play_sound;
  AttackEffectCoordinatesEntry coordinates;
  AttackEffectCopyCoordinatesEntry copy_coordinates;
  AttackEffectSetOriginEntry set_map_origin;
  AttackEffectFrameEntry retain_frame;
  AttackEffectMethodEntry prepare_map_origin;
  AttackEffectRecordEntry store_record_byte_0f;
  AttackEffectSelectImageEntry select_unit_image;
  AttackEffectMethodEntry refresh_action_map;
  AttackEffectStateEntry state_byte;
  AttackEffectReverseEntry reverse_rows;
  AttackEffectRelativeTileEntry camera_relative_tile;
  AttackEffectTileOriginEntry tile_origin;
  AttackEffectCaptureEntry capture_surface;
  AttackEffectTileDrawEntry draw_tile;
  AttackEffectRenderEntry render_unit;
  AttackEffectFrameEntry release_frame;
  AttackEffectFrameEntry wait_for_timing;
  AttackEffectClockEntry clock;
  AttackEffectModeEntry run_title_action;
  AttackEffectPointerEntry pointer_self;
  AttackEffectBitmapEntry draw_offset_bitmap;
  AttackEffectCloseEntry destroy_resource;
  void* image_container;
  void* timing_object;
  void* sound_state;
  void* camera;
  void* action_state_base;
  const char* unit_attack_path;
};

AttackEffectPresentationDependencies&
attack_effect_presentation_dependencies() noexcept;
void reset_attack_effect_presentation_dependencies() noexcept;

// Decode UNIT_ATK.E5 for the acting unit, configure timing/audio and camera,
// select the attacker's facing, arrange the four native attack-image blocks,
// then capture, draw, wait and release the 64x64 attack effect. Action 0x42 or
// 0x43 stores record byte 0x0F as two instead of selecting a facing.
void __fastcall present_action_attack_effect(
    std::uint8_t* object, void* unused_edx) noexcept;

} // namespace caocao::native
