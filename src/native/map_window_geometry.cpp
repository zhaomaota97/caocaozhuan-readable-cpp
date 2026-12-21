#include <caocao/native/map_window_geometry.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {

using MapWindowTextGetDeviceContextEntry = void*(__stdcall*)(void* window);
using MapWindowTextGetTextMetricsEntry = std::int32_t(__stdcall*)(
    void* device_context, void* metrics);
using MapWindowTextReleaseDeviceContextEntry = std::int32_t(__stdcall*)(
    void* window, void* device_context);

MapWindowTextGetDeviceContextEntry get_get_device_context_entry() noexcept;
MapWindowTextGetTextMetricsEntry get_get_text_metrics_entry() noexcept;
MapWindowTextReleaseDeviceContextEntry
get_release_device_context_entry() noexcept;

namespace {

constexpr std::uintptr_t kTextureContainer4af478 = 0x004AF478U;
constexpr std::uintptr_t kMapResourcePath48bba8 = 0x0048BBA8U;

std::int32_t signed_value(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::int32_t wrapping_add(std::int32_t left,
                          std::int32_t right) noexcept {
  return signed_value(static_cast<std::uint32_t>(left) +
                      static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_subtract(std::int32_t left,
                               std::int32_t right) noexcept {
  return signed_value(static_cast<std::uint32_t>(left) -
                      static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_multiply(std::int32_t value,
                               std::int32_t factor) noexcept {
  return signed_value(static_cast<std::uint32_t>(value) *
                      static_cast<std::uint32_t>(factor));
}

std::int32_t map_window_extent(std::uint32_t field) noexcept {
  const auto biased = wrapping_subtract(signed_value(field), 1);
  return wrapping_multiply(biased, 6) / 0x30;
}

void __fastcall default_construct_resource(void* object,
                                           void*) noexcept {
  (void)clear_first_u32_and_return_4032b0(object);
}

void __fastcall default_destroy_resource(void* object,
                                         void*) noexcept {
  (void)destroy_action_record_4032d0(
      static_cast<std::uint32_t*>(object));
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource_41fb35(resource, path);
}

std::uint32_t __fastcall default_lookup_container(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(object, offset, first_index, count);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index,
    std::uint8_t* output) noexcept {
  return decompress_lzss_resource_41fc89(resource, index, output);
}

std::uint32_t __fastcall default_close_resource(
    void* resource, void*) noexcept {
  return close_owned_handle_4192c5(
      static_cast<std::uint32_t*>(resource));
}

std::int32_t __stdcall default_client_to_screen(
    void* window, void* point) noexcept {
  return get_client_to_screen_entry()(window, point);
}

std::int32_t __stdcall default_get_window_long(
    void* window, std::int32_t index) noexcept {
  return get_get_window_long_entry()(window, index);
}

std::int32_t __stdcall default_adjust_window_rect(
    void* rectangle, std::uint32_t style, std::int32_t menu) noexcept {
  return get_adjust_window_rect_entry()(rectangle, style, menu);
}

std::int32_t __stdcall default_move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  return get_move_window_entry()(window, x, y, width, height, repaint);
}

std::int32_t __stdcall default_get_client_rectangle(
    void* window, void* rectangle) noexcept {
  return get_get_client_rectangle_entry()(window, rectangle);
}

void* __stdcall default_get_device_context(void* window) noexcept {
  return get_get_device_context_entry()(window);
}

std::int32_t __stdcall default_get_text_metrics(
    void* device_context, void* metrics) noexcept {
  return get_get_text_metrics_entry()(device_context, metrics);
}

std::int32_t __stdcall default_release_device_context(
    void* window, void* device_context) noexcept {
  return get_release_device_context_entry()(window, device_context);
}

MapWindowGeometryDependencies dependencies{
    &default_construct_resource,
    &default_destroy_resource,
    &default_open_resource,
    &default_lookup_container,
    &default_decode_resource,
    &default_close_resource,
    &default_client_to_screen,
    &default_get_window_long,
    &default_adjust_window_rect,
    &default_move_window,
    &default_get_client_rectangle,
    &default_get_device_context,
    &default_get_text_metrics,
    &default_release_device_context,
};

}  // namespace

MapWindowGeometryDependencies& map_window_geometry_dependencies() noexcept {
  return dependencies;
}

void reset_map_window_geometry_dependencies() noexcept {
  dependencies = {
      &default_construct_resource,
      &default_destroy_resource,
      &default_open_resource,
      &default_lookup_container,
      &default_decode_resource,
      &default_close_resource,
      &default_client_to_screen,
      &default_get_window_long,
      &default_adjust_window_rect,
      &default_move_window,
      &default_get_client_rectangle,
      &default_get_device_context,
      &default_get_text_metrics,
      &default_release_device_context,
  };
}

void __fastcall initialize_map_window_44a971(void* state, void*) noexcept {
  auto& hooks = dependencies;
  std::array<std::uint8_t, 0x104> resource{};
  hooks.construct_resource_4032b0(resource.data(), nullptr);

  std::int32_t work_width = 0;
  std::int32_t work_height = 0;
  query_work_area_47ec2b(work_width, work_height);

  NativeWindowPoint point{};
  auto* const camera = window_layout_object_4b4250();
  point.x = signed_value(field_u32_455e44(camera));
  point.y = 0;
  const auto game_window = reinterpret_cast<void*>(
      game_window_handle_4b6a68());
  (void)hooks.client_to_screen(game_window, &point);

  NativeWindowRectangle window_rectangle{};
  window_rectangle.right = map_window_extent(field_u32_455f7c(camera));
  window_rectangle.bottom = map_window_extent(field_u32_455fa3(camera));

  const auto popup_window = reinterpret_cast<void*>(
      auxiliary_window_snapshot().popup_window_4b5fd8);
  const auto style = hooks.get_window_long(popup_window, -0x10);
  (void)hooks.adjust_window_rect(&window_rectangle, style, 0);

  const auto reached_right = wrapping_add(
      wrapping_subtract(wrapping_add(point.x, window_rectangle.right),
                        window_rectangle.left),
      1);
  if (work_width < reached_right) {
    point.x = wrapping_add(
        wrapping_subtract(wrapping_subtract(window_rectangle.left,
                                            window_rectangle.right),
                          1),
        work_width);
  }

  auto* const state_bytes = static_cast<std::uint8_t*>(state);
  state_bytes[0x508] = 0U;
  state_bytes[0x509] = 0U;

  const auto window_width = wrapping_add(
      wrapping_subtract(window_rectangle.right, window_rectangle.left), 1);
  const auto window_height = wrapping_add(
      wrapping_subtract(window_rectangle.bottom, window_rectangle.top), 1);
  (void)hooks.move_window(popup_window, point.x, point.y, window_width,
                          window_height, 0);

  NativeWindowRectangle client_rectangle{};
  (void)hooks.get_client_rectangle(popup_window, &client_rectangle);
  const auto client_height = wrapping_add(
      wrapping_subtract(client_rectangle.bottom, client_rectangle.top), 1);
  const auto map_height = signed_value(field_u32_455fa3(camera));
  if (client_height < map_height / 8) {
    auto* const device_context = hooks.get_device_context(popup_window);
    std::array<std::uint8_t, 0x38> text_metrics{};
    (void)hooks.get_text_metrics(device_context, text_metrics.data());
    (void)hooks.release_device_context(popup_window, device_context);
    std::int32_t text_height = 0;
    std::int32_t external_leading = 0;
    std::memcpy(&text_height, text_metrics.data(), sizeof(text_height));
    std::memcpy(&external_leading, text_metrics.data() + 0x10,
                sizeof(external_leading));
    const auto line_height = wrapping_add(text_height, external_leading);
    const auto corrected_height = wrapping_add(window_height, line_height);
    (void)hooks.move_window(popup_window, point.x, point.y, window_width,
                            corrected_height, 0);
  }

  (void)hooks.open_map_resource_41fb35(
      resource.data(), nullptr,
      reinterpret_cast<const char*>(kMapResourcePath48bba8));
  auto* const destination = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(hooks.lookup_texture_container_47fa40(
          reinterpret_cast<void*>(kTextureContainer4af478), nullptr, 0U,
          0U, 4U)));
  (void)hooks.decode_map_resource_41fc89(
      resource.data(), nullptr, static_cast<std::int32_t>(state_bytes[0]),
      destination);
  (void)hooks.close_map_resource_4192c5(resource.data(), nullptr);
  hooks.destroy_resource_4032d0(resource.data(), nullptr);
}

}  // namespace caocao::native
