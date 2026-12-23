#pragma once

#include <cstdint>

namespace caocao::native {

struct CampaignTransitionUnit {
  std::uint8_t index = 0xffU;
  std::uint8_t* record = nullptr;
};

using CampaignTransitionFindUnitEntry = CampaignTransitionUnit (__cdecl*)(
    std::uint32_t identity) noexcept;
using CampaignTransitionInitializeResourceEntry = void (__cdecl*)(
    void* resource) noexcept;
using CampaignTransitionDestroyResourceEntry = void (__fastcall*)(
    void* resource, void* unused_edx) noexcept;
using CampaignTransitionLoadSpriteEntry = void (__cdecl*)(
    void* resource, const char* archive, std::int32_t index,
    std::uint8_t* pixels) noexcept;
using CampaignTransitionCopyCoordinatesEntry = std::uint8_t* (__cdecl*)(
    std::uint8_t* destination, const std::uint8_t* source) noexcept;
using CampaignTransitionSetOriginEntry = void (__fastcall*)(
    void* map, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept;
using CampaignTransitionU32FieldEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CampaignTransitionI32FieldEntry = std::int32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CampaignTransitionU8FieldEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CampaignTransitionScoreEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CampaignTransitionCoordinatesEntry = std::uintptr_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CampaignTransitionLookupEntry = std::uint8_t* (__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using CampaignTransitionCopyEntry = void (__cdecl*)(
    void* destination, const void* source, std::uint32_t bytes) noexcept;
using CampaignTransitionReverseEntry = void (__cdecl*)(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept;
using CampaignTransitionSoundEntry = void (__fastcall*)(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using CampaignTransitionDeadlineEntry = void (__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t ticks) noexcept;
using CampaignTransitionWaitEntry = void (__cdecl*)() noexcept;
using CampaignTransitionFrameEntry = void (__cdecl*)() noexcept;
using CampaignTransitionDrawTileEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y) noexcept;
using CampaignTransitionRenderUnitEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) noexcept;
using CampaignTransitionDrawBitmapEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* pixels,
    std::uint32_t surface_state) noexcept;
using CampaignTransitionCaptureEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* pixels) noexcept;
using CampaignTransitionDrawMapUnitEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t unit_index) noexcept;
using CampaignTransitionRenderMapEntry = void (__fastcall*)(
    void* map, void* unused_edx, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept;
using CampaignTransitionRefreshMapEntry = void (__fastcall*)(
    void* record, void* unused_edx) noexcept;

struct CampaignTransitionEventDependencies {
  void* map = nullptr;
  void* container = nullptr;
  void* sound_state = nullptr;
  void* timing_state = nullptr;
  CampaignTransitionFindUnitEntry find_unit = nullptr;
  CampaignTransitionInitializeResourceEntry initialize_resource = nullptr;
  CampaignTransitionDestroyResourceEntry destroy_resource = nullptr;
  CampaignTransitionLoadSpriteEntry load_sprite = nullptr;
  CampaignTransitionCoordinatesEntry coordinates = nullptr;
  CampaignTransitionCopyCoordinatesEntry copy_coordinates = nullptr;
  CampaignTransitionSetOriginEntry set_origin = nullptr;
  CampaignTransitionI32FieldEntry camera_x = nullptr;
  CampaignTransitionI32FieldEntry camera_y = nullptr;
  CampaignTransitionScoreEntry score = nullptr;
  CampaignTransitionU8FieldEntry variant = nullptr;
  CampaignTransitionLookupEntry lookup = nullptr;
  CampaignTransitionCopyEntry copy = nullptr;
  CampaignTransitionReverseEntry reverse_rows = nullptr;
  CampaignTransitionSoundEntry play_sound = nullptr;
  CampaignTransitionFrameEntry retain_frame = nullptr;
  CampaignTransitionFrameEntry release_frame = nullptr;
  CampaignTransitionDeadlineEntry set_deadline = nullptr;
  CampaignTransitionWaitEntry wait = nullptr;
  CampaignTransitionDrawTileEntry draw_tile = nullptr;
  CampaignTransitionRenderUnitEntry render_unit = nullptr;
  CampaignTransitionDrawBitmapEntry draw_bitmap = nullptr;
  CampaignTransitionCaptureEntry capture = nullptr;
  CampaignTransitionDrawMapUnitEntry draw_map_unit = nullptr;
  CampaignTransitionRenderMapEntry render_map = nullptr;
  CampaignTransitionRefreshMapEntry refresh_map = nullptr;
};

CampaignTransitionEventDependencies&
campaign_transition_event_dependencies() noexcept;
void reset_campaign_transition_event_dependencies() noexcept;

// Render one interface-transition unit event. Event zero updates the local
// three-by-three map neighbourhood; events one through twelve play the native
// space, attack, movement, special and death animation frame programs. A
// nonzero start_delay waits eight ticks before animation, while finish_delay
// waits eight ticks after non-map events.
void __cdecl play_campaign_transition_action_event(
    std::uint32_t action, std::uint32_t event_code,
    std::uint32_t start_delay, std::uint32_t finish_delay) noexcept;

}  // namespace caocao::native
