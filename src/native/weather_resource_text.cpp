#include <caocao/native/weather_resource_text.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kWeatherPath_48bc00 = 0x0048BC00U;
constexpr std::uint32_t kTextureContainer_4aeb50 = 0x004AEB50U;

template <typename T>
T* native_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<T*>(static_cast<std::uintptr_t>(address));
}

void __fastcall default_initialize(
    void* resource, void*) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(resource);
  (void)clear_first_u32_and_return_4032b0(bytes);
}

void __fastcall default_open(
    void* resource, void*, const char* path) noexcept {
  (void)read_lzss_resource_41fb35(resource, path);
}

std::uint32_t __fastcall default_weather_index(
    const void* receiver, void*) noexcept {
  return direction_table_entry_44a1d4(receiver);
}

void __fastcall default_decode(
    void* resource, void*, std::int32_t index,
    std::uint8_t* output) noexcept {
  (void)decompress_lzss_resource_41fc89(resource, index, output);
}

std::uint32_t __fastcall default_close(
    void* resource, void*) noexcept {
  return close_owned_handle_4192c5(
      static_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_destroy(
    void* resource, void*) noexcept {
  return destroy_action_record_4032d0(
      static_cast<std::uint32_t*>(resource));
}

const WeatherResourceTextDependencies kDefaultDependencies = {
    &default_initialize,
    &default_open,
    &container_extent_pointer_47fa40,
    &default_weather_index,
    &default_decode,
    &default_close,
    &default_destroy,
};

WeatherResourceTextDependencies dependencies = kDefaultDependencies;

}  // namespace

WeatherResourceTextDependencies&
weather_resource_text_dependencies() noexcept {
  return dependencies;
}

void reset_weather_resource_text_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall load_weather_resource_449ef0(void* receiver) noexcept {
  auto& hooks = weather_resource_text_dependencies();
  std::array<std::uint8_t, 0x110> resource;
  hooks.initialize_resource_4032b0(resource.data(), nullptr);
  hooks.open_resource_41fb35(
      resource.data(), nullptr,
      native_pointer<const char>(kWeatherPath_48bc00));
  const auto palette = hooks.lookup_palette_47fa40(
      native_pointer<void>(kTextureContainer_4aeb50), 0x1C7E0U, 0U, 4U);
  const auto index = hooks.weather_index_44a1d4(receiver, nullptr);
  hooks.decode_resource_41fc89(
      resource.data(), nullptr, static_cast<std::int32_t>(index),
      native_pointer<std::uint8_t>(palette));
  (void)hooks.close_resource_4192c5(resource.data(), nullptr);
  (void)hooks.destroy_resource_4032d0(resource.data(), nullptr);
}

}  // namespace caocao::native
