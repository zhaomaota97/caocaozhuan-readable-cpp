#pragma once

#include <cstdint>

namespace caocao::native {

using WeatherResourceInitializeEntry =
    void (__fastcall*)(void* resource, void* unused_edx) noexcept;
using WeatherResourceOpenEntry = void (__fastcall*)(
    void* resource, void* unused_edx, const char* path) noexcept;
using WeatherResourcePaletteEntry = std::uint32_t (__cdecl*)(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using WeatherResourceIndexEntry =
    std::uint32_t (__fastcall*)(const void* receiver, void* unused_edx) noexcept;
using WeatherResourceDecodeEntry = void (__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index,
    std::uint8_t* output) noexcept;
using WeatherResourceCloseEntry =
    std::uint32_t (__fastcall*)(void* resource, void* unused_edx) noexcept;

struct WeatherResourceTextDependencies {
  WeatherResourceInitializeEntry initialize_resource_4032b0;
  WeatherResourceOpenEntry open_resource_41fb35;
  WeatherResourcePaletteEntry lookup_palette_47fa40;
  WeatherResourceIndexEntry weather_index_44a1d4;
  WeatherResourceDecodeEntry decode_resource_41fc89;
  WeatherResourceCloseEntry close_resource_4192c5;
  WeatherResourceCloseEntry destroy_resource_4032d0;
};

WeatherResourceTextDependencies&
weather_resource_text_dependencies() noexcept;
void reset_weather_resource_text_dependencies() noexcept;

// Native function 0x00449EF0. Construct the stack resource at WEATHER.E5,
// look up palette block 0x1C7E0, decode the receiver's native six-column
// weather entry, close the file, then destroy the temporary resource in the
// original order. Close and destroy return values do not alter the sequence.
void __fastcall load_weather_resource_449ef0(void* receiver) noexcept;

}  // namespace caocao::native
