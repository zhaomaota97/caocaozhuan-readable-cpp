#include <caocao/native/weather_selection_update.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/scene_lifecycle_members.hpp>
#include <caocao/native/scene_record_addition.hpp>
#include <caocao/native/scene_resource_loading.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_allocation_layout.hpp>
#include <caocao/native/wrapper_helpers.hpp>
#include <caocao/native/window_module_state.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/weather_resource_text.hpp>

#include <Windows.h>

#include <array>
#include <bit>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kEffectScene_4917b0 = 0x004917B0U;
constexpr std::uint32_t kEffectContainer_4ae4c8 = 0x004AE4C8U;
constexpr std::uint32_t kEffectPath_48bbf8 = 0x0048BBF8U;
constexpr std::uint32_t kEffectOutputLimit = 0x44C00U;
constexpr std::uint32_t kWeatherTimerId = 999U;

template <typename T>
T* native_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<T*>(static_cast<std::uintptr_t>(address));
}

void __fastcall default_initialize(
    void* resource, void*) noexcept {
  (void)clear_first_u32_and_return_4032b0(resource);
}

void __fastcall default_destroy_temporary(
    void* resource, void*) noexcept {
  (void)destroy_action_record_4032d0(
      static_cast<std::uint32_t*>(resource));
}

std::uint32_t __cdecl default_width() noexcept {
  return window_module_metrics().value_486828;
}

std::uint32_t __cdecl default_height() noexcept {
  return window_module_metrics().value_48682c;
}

std::uintptr_t __cdecl default_game_window() noexcept {
  return game_window_handle_4b6a68();
}

std::uint32_t __fastcall default_weather_index(
    const void* receiver, void*) noexcept {
  return direction_table_entry_44a1d4(receiver);
}

void __fastcall default_load_weather(void* receiver, void*) noexcept {
  load_weather_resource_449ef0(receiver);
}

void __stdcall default_kill_timer(
    std::uintptr_t window, std::uint32_t timer_id) noexcept {
  (void)::KillTimer(reinterpret_cast<HWND>(window), timer_id);
}

std::uintptr_t __stdcall default_set_timer(
    std::uintptr_t window, std::uint32_t timer_id,
    std::uint32_t elapsed, std::uintptr_t timer_proc) noexcept {
  return ::SetTimer(reinterpret_cast<HWND>(window), timer_id, elapsed,
                    reinterpret_cast<TIMERPROC>(timer_proc));
}

void __fastcall default_destroy_scene(void* scene, void*) noexcept {
  destroy_scene_members_4016ab(scene, nullptr);
}

void* __fastcall default_initialize_record(
    SceneResourceRecord* resource, void*) noexcept {
  return clear_first_u32_and_return_4032b0(resource);
}

std::uint32_t __fastcall default_open_record(
    SceneResourceRecord* resource, void*, const char* path) noexcept {
  return read_lzss_resource_41fb35(resource, path) ? 1U : 0U;
}

std::uint32_t __fastcall default_decode_record(
    SceneResourceRecord* resource, void*, std::uint32_t index,
    std::uint32_t output) noexcept {
  return decompress_lzss_resource_41fc89(
      resource, static_cast<std::int32_t>(index),
      native_pointer<std::uint8_t>(output));
}

std::uint32_t __fastcall default_close_record(
    SceneResourceRecord* resource, void*) noexcept {
  return close_owned_handle_4192c5(
      reinterpret_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_initialize_layout(
    void* scene, void*, const void* output) noexcept {
  return initialize_allocation_layout_401000(scene, output);
}

void __fastcall default_destroy_record(
    SceneResourceRecord* resource, void*) noexcept {
  (void)destroy_action_record_4032d0(
      reinterpret_cast<std::uint32_t*>(resource));
}

constexpr SceneResourceLoadDependencies kSceneLoadDependencies = {
    &default_destroy_scene,
    &default_initialize_record,
    &default_open_record,
    &default_decode_record,
    &default_close_record,
    &default_initialize_layout,
    &default_destroy_record,
};

void __fastcall default_load_scene(
    void* scene, void*, const char* path, std::uint32_t index,
    std::uint32_t output, std::uint32_t limit) noexcept {
  (void)load_scene_resource_4014f8(
      scene, path, index, output, limit, kSceneLoadDependencies);
}

void __fastcall default_add_records(
    void* scene, void*, std::uint32_t requested,
    const std::int32_t* positions) noexcept {
  (void)add_scene_records_4019a4(
      scene, static_cast<std::uint8_t>(requested), positions);
}

void __fastcall default_present_scene(
    void* scene, void*, void* render_context,
    std::uint32_t finalize_presentation) noexcept {
  using RawEntry = void (__fastcall*)(
      void*, void*, void*, std::uint32_t);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00401E5CU))(
      scene, nullptr, render_context, finalize_presentation);
}

const WeatherSelectionUpdateDependencies kDefaultDependencies = {
    &default_initialize,
    &random_modulo_47fb13,
    &default_weather_index,
    &default_width,
    &default_height,
    &default_game_window,
    &default_kill_timer,
    &default_set_timer,
    &container_extent_pointer_47fa40,
    &default_load_scene,
    &default_add_records,
    &select_surface_draw_base_47cae3,
    &default_present_scene,
    &destroy_scene_members_4016ab,
    &default_load_weather,
    &default_destroy_temporary,
};

WeatherSelectionUpdateDependencies dependencies = kDefaultDependencies;

std::int32_t signed_half(std::uint32_t bits) noexcept {
  return std::bit_cast<std::int32_t>(bits) / 2;
}

}  // namespace

WeatherSelectionUpdateDependencies&
weather_selection_update_dependencies() noexcept {
  return dependencies;
}

void reset_weather_selection_update_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall update_weather_selection_449f91(
    void* receiver, void* unused_edx, std::uint32_t requested) noexcept {
  (void)unused_edx;
  auto& hooks = weather_selection_update_dependencies();
  std::array<std::uint8_t, 0x110> temporary;
  hooks.initialize_temporary_4032b0(temporary.data(), nullptr);

  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const auto random = static_cast<std::uint8_t>(
      hooks.random_modulo_47fb13(8U));
  auto candidate = static_cast<std::uint8_t>(bytes[4] + 1U);
  const auto previous_weather = hooks.weather_index_44a1d4(receiver, nullptr);
  const auto low_request = static_cast<std::uint8_t>(requested);
  if (low_request < 6U) {
    bytes[4] = low_request;
  } else {
    if (random < candidate) {
      --candidate;
    } else if (candidate < random) {
      ++candidate;
    }
    if (candidate == 0U) {
      bytes[4] = 5U;
    } else if (candidate == 7U) {
      bytes[4] = 0U;
    } else {
      bytes[4] = static_cast<std::uint8_t>(candidate - 1U);
    }
  }

  const auto current_weather = hooks.weather_index_44a1d4(receiver, nullptr);
  if (current_weather != previous_weather) {
    const auto window = hooks.game_window_4b6a68();
    hooks.kill_timer(window, kWeatherTimerId);

    const auto palette = hooks.lookup_palette_47fa40(
        native_pointer<void>(kEffectContainer_4ae4c8), 0U, 0U, 4U);
    const auto weather = hooks.weather_index_44a1d4(receiver, nullptr);
    hooks.load_scene_4014f8(
        native_pointer<void>(kEffectScene_4917b0), nullptr,
        native_pointer<const char>(kEffectPath_48bbf8), weather + 0x34U,
        palette, kEffectOutputLimit);

    std::array<std::int32_t, 2> center = {
        signed_half(hooks.read_width_486828()),
        signed_half(hooks.read_height_48682c()),
    };
    hooks.add_records_4019a4(
        native_pointer<void>(kEffectScene_4917b0), nullptr, 1U,
        center.data());
    hooks.select_surface_47cae3(4);
    hooks.present_scene_401e5c(
        native_pointer<void>(kEffectScene_4917b0), nullptr, nullptr, 0U);
    hooks.select_surface_47cae3(0);
    hooks.destroy_scene_4016ab(
        native_pointer<void>(kEffectScene_4917b0), nullptr);
    hooks.load_weather_449ef0(receiver, nullptr);
    (void)hooks.set_timer(window, kWeatherTimerId, 500U, 0U);
  }

  hooks.destroy_temporary_4032d0(temporary.data(), nullptr);
}

}  // namespace caocao::native
