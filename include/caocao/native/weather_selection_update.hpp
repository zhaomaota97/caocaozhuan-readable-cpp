#pragma once

#include <cstdint>

namespace caocao::native {

using WeatherSelectionInitializeEntry =
    void (__fastcall*)(void* resource, void* unused_edx) noexcept;
using WeatherSelectionRandomEntry =
    std::uint32_t (__cdecl*)(std::uint32_t limit) noexcept;
using WeatherSelectionLookupEntry = std::uint32_t (__fastcall*)(
    const void* receiver, void* unused_edx) noexcept;
using WeatherSelectionWindowEntry =
    std::uintptr_t (__cdecl*)() noexcept;
using WeatherSelectionKillTimerEntry = void (__stdcall*)(
    std::uintptr_t window, std::uint32_t timer_id) noexcept;
using WeatherSelectionSetTimerEntry = std::uintptr_t (__stdcall*)(
    std::uintptr_t window, std::uint32_t timer_id,
    std::uint32_t elapsed, std::uintptr_t timer_proc) noexcept;
using WeatherSelectionPaletteEntry = std::uint32_t (__cdecl*)(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using WeatherSelectionLoadSceneEntry = void (__fastcall*)(
    void* scene, void* unused_edx, const char* path,
    std::uint32_t index, std::uint32_t output,
    std::uint32_t limit) noexcept;
using WeatherSelectionAddRecordsEntry = void (__fastcall*)(
    void* scene, void* unused_edx, std::uint32_t requested,
    const std::int32_t* positions) noexcept;
using WeatherSelectionSurfaceEntry =
    void (__cdecl*)(std::int32_t surface) noexcept;
using WeatherSelectionPresentEntry = void (__fastcall*)(
    void* scene, void* unused_edx, void* render_context,
    std::uint32_t finalize_presentation) noexcept;
using WeatherSelectionDestroySceneEntry =
    void (__fastcall*)(void* scene, void* unused_edx) noexcept;
using WeatherSelectionLoadWeatherEntry =
    void (__fastcall*)(void* receiver, void* unused_edx) noexcept;
using WeatherSelectionMetricEntry = std::uint32_t (__cdecl*)() noexcept;

struct WeatherSelectionUpdateDependencies {
  WeatherSelectionInitializeEntry initialize_temporary_4032b0;
  WeatherSelectionRandomEntry random_modulo_47fb13;
  WeatherSelectionLookupEntry weather_index_44a1d4;
  WeatherSelectionMetricEntry read_width_486828;
  WeatherSelectionMetricEntry read_height_48682c;
  WeatherSelectionWindowEntry game_window_4b6a68;
  WeatherSelectionKillTimerEntry kill_timer;
  WeatherSelectionSetTimerEntry set_timer;
  WeatherSelectionPaletteEntry lookup_palette_47fa40;
  WeatherSelectionLoadSceneEntry load_scene_4014f8;
  WeatherSelectionAddRecordsEntry add_records_4019a4;
  WeatherSelectionSurfaceEntry select_surface_47cae3;
  WeatherSelectionPresentEntry present_scene_401e5c;
  WeatherSelectionDestroySceneEntry destroy_scene_4016ab;
  WeatherSelectionLoadWeatherEntry load_weather_449ef0;
  WeatherSelectionInitializeEntry destroy_temporary_4032d0;
};

WeatherSelectionUpdateDependencies&
weather_selection_update_dependencies() noexcept;
void reset_weather_selection_update_dependencies() noexcept;

// Native thiscall function 0x00449F91. Update receiver byte +4 directly for
// requests below six; otherwise advance toward the random 0..7 value, wrapping
// selection zero to five and seven to zero. Only a changed weather table value
// kills timer 999, reloads MEFF.E5 and its centred map record, presents it,
// loads the matching WEATHER.E5 frame and restarts timer 999 after 500 ms.
void __fastcall update_weather_selection_449f91(
    void* receiver, void* unused_edx, std::uint32_t requested) noexcept;

}  // namespace caocao::native
