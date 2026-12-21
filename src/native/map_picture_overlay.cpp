#include <caocao/native/map_picture_overlay.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTextureContainer4aeb50 = 0x004AEB50U;
constexpr std::uint32_t kMinimapFrameOffset = 0x1C7E0U;
constexpr std::uint32_t kMinimapFrameStride = 0x2A30U;
constexpr std::uint32_t kMinimapFrameWidth = 0xD8U;
constexpr std::int32_t kMinimapFrameHeight = 0x32;

void __fastcall default_construct_resource(void* object,
                                           void*) noexcept {
  (void)clear_first_u32_and_return_4032b0(object);
}

void __fastcall default_destroy_resource(void* object,
                                         void*) noexcept {
  (void)destroy_action_record_4032d0(
      static_cast<std::uint32_t*>(object));
}

void __cdecl default_pump_message() noexcept {
  pump_window_message_47eac4();
}

void __cdecl default_select_surface(std::int32_t surface) noexcept {
  select_surface_draw_base_47cae3(surface);
}

void __cdecl default_set_surface_mode(std::uint32_t mode) noexcept {
  set_selected_surface_mode_47d1ca(mode);
}

void __cdecl default_configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface_47d1f1(state, color, tail_color);
}

std::uint32_t __fastcall default_lookup_container(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(object, offset, first_index, count);
}

void __cdecl default_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap_47e09b(x, y, width, height, bitmap);
}

MapPictureOverlayDependencies dependencies{
    &default_construct_resource,
    &default_destroy_resource,
    &default_pump_message,
    &default_select_surface,
    &default_set_surface_mode,
    &default_configure_surface,
    &default_lookup_container,
    &default_draw_bitmap,
};

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

MapPictureOverlayDependencies& map_picture_overlay_dependencies() noexcept {
  return dependencies;
}

void reset_map_picture_overlay_dependencies() noexcept {
  dependencies = {
      &default_construct_resource,
      &default_destroy_resource,
      &default_pump_message,
      &default_select_surface,
      &default_set_surface_mode,
      &default_configure_surface,
      &default_lookup_container,
      &default_draw_bitmap,
  };
}

void __fastcall draw_map_picture_overlay_44a2fc(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  std::array<std::uint8_t, 0x114> resource{};
  hooks.construct_resource_4032b0(resource.data(), nullptr);

  if (load_u32(object, 0x14U) != 0U) {
    hooks.pump_message_47eac4();
    hooks.select_surface_47cae3(4);
    hooks.set_surface_mode_47d1ca(7U);
    hooks.configure_surface_47d1f1(0U, 0x1FU, 0U);

    auto* const bytes = static_cast<std::uint8_t*>(object);
    const auto frame = static_cast<std::uint32_t>(bytes[0x18]);
    const auto offset = frame * kMinimapFrameStride + kMinimapFrameOffset;
    auto* const bitmap = reinterpret_cast<const std::uint8_t*>(
        static_cast<std::uintptr_t>(hooks.lookup_container_47fa40(
            reinterpret_cast<void*>(kTextureContainer4aeb50), nullptr,
            offset, 0U, 4U)));
    hooks.draw_bitmap_47e09b(0, 0, kMinimapFrameWidth,
                             kMinimapFrameHeight, bitmap);
    hooks.select_surface_47cae3(0);
    bytes[0x18] = static_cast<std::uint8_t>((frame + 1U) & 3U);
  }

  hooks.destroy_resource_4032d0(resource.data(), nullptr);
}

void __fastcall enable_map_picture_overlay_44a3f6(
    void* object, void*) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  store_u32(bytes, 0x14U, 1U);
  bytes[0x18] = 0U;
  (void)get_show_window_entry()(
      reinterpret_cast<void*>(auxiliary_window_handle_4b5fdc()), 0);
}

}  // namespace caocao::native
