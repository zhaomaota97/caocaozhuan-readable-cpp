#include <caocao/native/map_cursor_position.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_origin_motion.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdio>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kCellPixels = 0x30U;
constexpr std::uint32_t kExitCallback = 0x0045418AU;
constexpr std::uintptr_t kPositionAddress = 0x004b4248U;
constexpr std::uintptr_t kInitializationFlagsAddress = 0x004b5de4U;

std::uintptr_t __fastcall default_initialize_pair(void* object) noexcept {
  return pointer_self(object);
}

std::int32_t __cdecl default_register_exit(
    std::uint32_t callback) noexcept {
  return append_heap_vector_boolean(callback);
}

std::int32_t __stdcall default_client_rectangle(
    void* window, void* rectangle) noexcept {
  return get_get_client_rectangle_entry()(window, rectangle);
}

void* __stdcall default_active_window() noexcept {
  return get_get_active_window_entry()();
}

std::uint32_t __cdecl default_equal_coordinates(
    const void* left, const void* right) noexcept {
  return equal_first_two_bytes(
      static_cast<const std::uint8_t*>(left),
      static_cast<const std::uint8_t*>(right));
}

void __fastcall default_prepare_origin(
    void* object, void* unused_edx) noexcept {
  prepare_map_origin_motion(object, unused_edx);
}

std::uint8_t* __fastcall default_copy_coordinates(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept {
  (void)unused_edx;
  return copy_record_prefix(destination, source);
}

void __cdecl default_retain_frame() noexcept {
  retain_render_frame();
}

void __fastcall default_resolve_cursor(
    void* object, void* unused_edx,
    const std::uint8_t* position) noexcept {
  resolve_map_cursor(object, unused_edx, position);
}

void __cdecl default_release_frame() noexcept {
  release_render_frame();
}

constexpr MapCursorPositionDependencies kDefaultDependencies = {
    &default_initialize_pair,
    &default_register_exit,
    &default_client_rectangle,
    &default_active_window,
    &default_equal_coordinates,
    &default_prepare_origin,
    &default_copy_coordinates,
    &default_retain_frame,
    &default_resolve_cursor,
    &default_release_frame,
};

MapCursorPositionDependencies dependencies = kDefaultDependencies;
std::array<std::uint8_t, 2> position_fallback{};
std::uint8_t initialization_flags_fallback{};

std::array<std::uint8_t, 2>& position_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint8_t, 2>*>(kPositionAddress);
  }
  return position_fallback;
}

std::uint8_t& initialization_flags_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint8_t*>(kInitializationFlagsAddress);
  }
  return initialization_flags_fallback;
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return *(static_cast<const std::uint8_t*>(object) + offset);
}

std::int32_t signed_value(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::uint8_t map_coordinate(
    std::uint32_t mouse, std::uint32_t origin,
    std::uint32_t viewport_origin) noexcept {
  const auto numerator = signed_value(mouse - viewport_origin + origin);
  return static_cast<std::uint8_t>(
      numerator / static_cast<std::int32_t>(kCellPixels));
}

}  // namespace

MapCursorPositionDependencies& map_cursor_position_dependencies() noexcept {
  return dependencies;
}

void reset_map_cursor_position_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

const std::uint8_t* map_cursor_position() noexcept {
  return position_storage().data();
}

void reset_map_cursor_position_state(
    std::uint8_t flags, std::uint8_t x, std::uint8_t y) noexcept {
  initialization_flags_storage() = flags;
  position_storage() = {x, y};
}

const std::uint8_t* __fastcall update_map_cursor_position(
    void* object) noexcept {
  auto& hooks = map_cursor_position_dependencies();
  auto& position = position_storage();
  auto& initialization_flags = initialization_flags_storage();
  if ((initialization_flags & 1U) == 0U) {
    initialization_flags = static_cast<std::uint8_t>(
        initialization_flags | 1U);
    (void)hooks.initialize_pair(position.data());
    (void)hooks.register_exit_map_cursor_position_dependencies(kExitCallback);
  }

  const auto mouse_x = load_u32(object, 0x1B70U);
  const auto mouse_y = load_u32(object, 0x1B74U);
  std::array<std::uint8_t, 2> candidate{};
  (void)hooks.initialize_pair(candidate.data());

  NativeWindowRectangle client{};
  (void)hooks.get_client_rectangle(
      reinterpret_cast<void*>(game_window_handle()), &client);

  const auto left = load_u32(object, 0x3CU);
  const auto top = load_u32(object, 0x40U);
  const auto width = load_u32(object, 0x14U);
  const auto height = load_u32(object, 0x18U);
  const auto signed_mouse_x = signed_value(mouse_x);
  const auto signed_mouse_y = signed_value(mouse_y);
  if (readable_runtime_trace_enabled()) {
    static std::uint32_t previous_mouse_x = 0xFFFFFFFFU;
    static std::uint32_t previous_mouse_y = 0xFFFFFFFFU;
    if (mouse_x != previous_mouse_x || mouse_y != previous_mouse_y) {
      std::fprintf(stderr,
                   "map-cursor-input mouse=%ld,%ld origin=%lu,%lu "
                   "viewport=%ld,%ld,%lu,%lu\n",
                   static_cast<long>(signed_mouse_x),
                   static_cast<long>(signed_mouse_y),
                   static_cast<unsigned long>(load_u32(object, 0x04U)),
                   static_cast<unsigned long>(load_u32(object, 0x08U)),
                   static_cast<long>(signed_value(left)),
                   static_cast<long>(signed_value(top)),
                   static_cast<unsigned long>(width),
                   static_cast<unsigned long>(height));
      std::fflush(stderr);
      previous_mouse_x = mouse_x;
      previous_mouse_y = mouse_y;
    }
  }

  if (signed_mouse_x < signed_value(left) ||
      signed_mouse_y < signed_value(top) ||
      signed_mouse_x >= signed_value(left + width) ||
      signed_mouse_y >= signed_value(top + height)) {
    candidate = {0xFFU, 0xFFU};
  } else if (signed_mouse_x < client.right &&
             signed_mouse_y < client.bottom) {
    const auto* const game_window =
        reinterpret_cast<void*>(game_window_handle());
    if (game_window == hooks.get_active_window()) {
      candidate[0] = map_coordinate(
          mouse_x, load_u32(object, 0x04U), left);
      candidate[1] = map_coordinate(
          mouse_y, load_u32(object, 0x08U), top);
    } else {
      candidate = {0xFFU, 0xFFU};
    }
  } else {
    candidate = {0xFFU, 0xFFU};
  }

  if (readable_runtime_trace_enabled()) {
    static std::uint8_t previous_candidate_x = 0xFFU;
    static std::uint8_t previous_candidate_y = 0xFFU;
    if (candidate[0] != previous_candidate_x ||
        candidate[1] != previous_candidate_y) {
      std::fprintf(stderr, "map-cursor-candidate=%u,%u\n",
                   static_cast<unsigned int>(candidate[0]),
                   static_cast<unsigned int>(candidate[1]));
      std::fflush(stderr);
      previous_candidate_x = candidate[0];
      previous_candidate_y = candidate[1];
    }
  }

  if (load_u8(object, 0x54U) == 0xFFU) position[0] = 0xFFU;
  if (hooks.equal_coordinates(
          position.data(), candidate.data()) != 0U) {
    return position.data();
  }

  if (position[0] != 0xFFU) hooks.prepare_origin(object, nullptr);
  (void)hooks.copy_coordinates(
      position.data(), nullptr, candidate.data());
  hooks.retain_frame();
  hooks.resolve_cursor(object, nullptr, position.data());
  hooks.release_frame();
  return position.data();
}

}  // namespace caocao::native
