#include <caocao/native/window_object_state.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <windows.h>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kConditionObjectAddress = 0x004b3d08U;
constexpr std::uint32_t kGeometryObjectAddress = 0x004b4250U;
constexpr std::uint32_t kWindowObjectAddress = 0x004b5f80U;

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

std::uint8_t* __fastcall default_global_object(
    std::uint32_t address) noexcept {
  if (address == kConditionObjectAddress) {
    return fixed_condition_state();
  }
  if (address == kGeometryObjectAddress) {
    std::size_t byte_count = 0;
    return differential_global_object_default_camera(byte_count);
  }
  if (address == kWindowObjectAddress) {
    return reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(address));
  }
  return nullptr;
}

WindowObjectStateDependencies dependencies = {
    &default_show_window,
    &default_global_object,
    0,
};

void __cdecl default_select_surface(std::int32_t surface_index) noexcept {
  select_surface_draw_base(surface_index);
}

void __cdecl default_fill_rectangle(
    std::int32_t left, std::int32_t top, std::int32_t width,
    std::int32_t height, std::int32_t mode,
    std::uint32_t color) noexcept {
  fill_dialog_rectangle(left, top, width, height, mode, color);
}

void* __stdcall default_set_capture(void* window) noexcept {
  return ::SetCapture(static_cast<HWND>(window));
}

void* __stdcall default_get_capture() noexcept {
  return ::GetCapture();
}

std::int32_t __stdcall default_release_capture() noexcept {
  return ::ReleaseCapture();
}

void __cdecl default_draw_map_border(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t restore) noexcept {
  draw_map_viewport_border(left, top, right, bottom, restore);
}

void __fastcall default_reset_distance(void* object, void* unused) noexcept {
  reset_window_object_distance(object, unused);
}

WindowObjectControlDependencies control_dependencies = {
    &default_select_surface,
    &default_fill_rectangle,
    &default_set_capture,
    0,
    0,
    0x70,
    0x14,
    &default_draw_map_border,
    &default_reset_distance,
    &default_get_capture,
    &default_release_capture,
};

std::int32_t signed_mul_six_divide_48(std::uint32_t value) noexcept {
  const auto product = static_cast<std::int64_t>(
      static_cast<std::int32_t>(value)) * 6;
  return static_cast<std::int32_t>(product / 0x30);
}

std::int32_t signed_word(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::int32_t quantize_six_delta(
    std::int32_t current, std::int32_t previous) noexcept {
  const auto difference = signed_word(
      static_cast<std::uint32_t>(current) -
      static_cast<std::uint32_t>(previous));
  return (difference / 6) * 6;
}

std::int32_t wrapping_add(std::int32_t left, std::int32_t right) noexcept {
  return signed_word(static_cast<std::uint32_t>(left) +
                     static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_subtract(std::int32_t left,
                               std::int32_t right) noexcept {
  return signed_word(static_cast<std::uint32_t>(left) -
                     static_cast<std::uint32_t>(right));
}

}  // namespace

WindowObjectStateDependencies&
window_object_state_dependencies() noexcept {
  return dependencies;
}

void reset_window_object_state_dependencies() noexcept {
  dependencies = {&default_show_window, &default_global_object, 0};
}

WindowObjectControlDependencies&
window_object_control_dependencies() noexcept {
  return control_dependencies;
}

void reset_window_object_control_dependencies() noexcept {
  control_dependencies = {
      &default_select_surface,
      &default_fill_rectangle,
      &default_set_capture,
      0,
      0,
      0x70,
      0x14,
      &default_draw_map_border,
      &default_reset_distance,
      &default_get_capture,
      &default_release_capture,
  };
}

void __fastcall hide_main_window_if_unmarked(
    void* object, void*) noexcept {
  if (load_value<std::uint32_t>(object, 0x08) != 0U) return;
  auto& hooks = window_object_state_dependencies();
  (void)hooks.show_window(
      reinterpret_cast<void*>(hooks.main_window_window_object_state_dependencies), 0);
  store_value<std::uint32_t>(object, 0x08, 1U);
}

void __fastcall reset_window_object_distance(
    void* object, void*) noexcept {
  store_value<std::uint32_t>(object, 0x10, 0U);
  store_value<std::uint32_t>(object, 0x14, 0U);
  store_value<std::uint32_t>(object, 0x08, 0U);
  store_value<std::uint32_t>(object, 0x0c, 0U);

  auto& hooks = window_object_state_dependencies();
  const auto read_condition_word = [&hooks](std::size_t offset) {
    const auto* condition = hooks.global_object(kConditionObjectAddress);
    const auto base = pointer_offset_reset_window_object_distance(condition);
    return load_value<std::uint32_t>(
        reinterpret_cast<const void*>(base), offset);
  };
  store_value<std::uint32_t>(object, 0x38, read_condition_word(0x00));
  store_value<std::uint32_t>(object, 0x3c, read_condition_word(0x04));
  store_value<std::uint32_t>(object, 0x40, read_condition_word(0x08));
  store_value<std::uint32_t>(object, 0x44, read_condition_word(0x0c));
  store_value<std::uint32_t>(object, 0x28, read_condition_word(0x00));
  store_value<std::uint32_t>(object, 0x2c, read_condition_word(0x04));
  store_value<std::uint32_t>(object, 0x30, read_condition_word(0x08));
  store_value<std::uint32_t>(object, 0x34, read_condition_word(0x0c));

  const auto width = load_value<std::uint32_t>(object, 0x30) -
                     load_value<std::uint32_t>(object, 0x28);
  const auto height = load_value<std::uint32_t>(object, 0x34) -
                      load_value<std::uint32_t>(object, 0x2c);
  store_value<std::uint32_t>(object, 0x48, width);
  store_value<std::uint32_t>(object, 0x4c, height);

  const auto* packed = hooks.global_object(kConditionObjectAddress);
  const auto packed_base = pointer_offset_default_map_dimensions(packed);
  const auto at_508 = load_value<std::uint8_t>(
      reinterpret_cast<const void*>(packed_base), 0);
  const auto at_509 = load_value<std::uint8_t>(
      reinterpret_cast<const void*>(packed_base), 1);
  store_value<std::uint32_t>(object, 0x18, at_508);
  store_value<std::uint32_t>(object, 0x1c, at_509);

  const auto* geometry = hooks.global_object(kGeometryObjectAddress);
  const auto columns = field_u32_initialize_map_render(geometry);
  const auto rows = field_u32_initialize_map_window(geometry);
  store_value<std::uint32_t>(
      object, 0x20,
      load_value<std::uint32_t>(object, 0x18) - 1U +
          static_cast<std::uint32_t>(signed_mul_six_divide_48(columns)));
  store_value<std::uint32_t>(
      object, 0x24,
      load_value<std::uint32_t>(object, 0x1c) - 1U +
          static_cast<std::uint32_t>(signed_mul_six_divide_48(rows)));
  store_value<std::uint32_t>(object, 0x00, 0U);
}

void* __fastcall initialize_window_object_distance(
    void* object, void*) noexcept {
  store_value<std::uint32_t>(object, 0x04, 1U);
  reset_window_object_distance(object, nullptr);
  return object;
}

void __fastcall draw_window_object_frame(void*, void*) noexcept {
  auto& hooks = window_object_control_dependencies();
  hooks.select_surface(9);
  hooks.fill_rectangle(hooks.frame_x, hooks.frame_y,
                       hooks.frame_width, hooks.frame_height,
                       0, 0x12U);
  hooks.select_surface(0);
}

void __fastcall capture_window_object_at_point(
    void* object, void*, void* window,
    std::uint32_t packed_point) noexcept {
  reset_window_object_distance(object, nullptr);
  const auto x = packed_point & 0xffffU;
  const auto y = (packed_point >> 16U) & 0xffffU;
  store_value<std::uint32_t>(object, 0x10, x);
  store_value<std::uint32_t>(object, 0x14, y);

  const auto signed_at = [object](std::size_t offset) {
    return static_cast<std::int32_t>(load_value<std::uint32_t>(object, offset));
  };
  const auto signed_x = static_cast<std::int32_t>(x);
  const auto signed_y = static_cast<std::int32_t>(y);
  if (signed_x < signed_at(0x28) || signed_x > signed_at(0x30) ||
      signed_y < signed_at(0x2c) || signed_y > signed_at(0x34)) {
    reset_window_object_distance(object, nullptr);
    return;
  }

  (void)window_object_control_dependencies().set_capture(window);
  store_value<std::uint32_t>(object, 0x08, x);
  store_value<std::uint32_t>(object, 0x0c, y);
  store_value<std::uint32_t>(object, 0x00, 1U);
}

void __fastcall drag_window_object(
    void* object, void*, void* window,
    std::uint32_t packed_point) noexcept {
  if (load_value<std::uint32_t>(object, 0x00) == 0U) return;

  const auto new_x = packed_point & 0xffffU;
  const auto new_y = (packed_point >> 16U) & 0xffffU;
  store_value<std::uint32_t>(object, 0x10, new_x);
  store_value<std::uint32_t>(object, 0x14, new_y);
  if (load_value<std::uint32_t>(object, 0x08) == new_x &&
      load_value<std::uint32_t>(object, 0x0c) == new_y) {
    window_object_control_dependencies().select_surface(0);
    return;
  }

  auto& hooks = window_object_control_dependencies();
  const auto read_word = [object](std::size_t offset) {
    return load_value<std::uint32_t>(object, offset);
  };
  const auto read_signed = [&read_word](std::size_t offset) {
    return signed_word(read_word(offset));
  };
  const auto write_signed = [object](std::size_t offset, std::int32_t value) {
    store_value<std::uint32_t>(
        object, offset, static_cast<std::uint32_t>(value));
  };
  const auto draw_current_border = [&](std::int32_t restore) {
    hooks.draw_border(
        read_signed(0x38), read_signed(0x3c), read_signed(0x40),
        read_signed(0x44), restore);
  };

  hooks.select_surface(3);
  draw_current_border(1);

  const auto horizontal_delta = quantize_six_delta(
      static_cast<std::int32_t>(new_x),
      read_signed(0x08));
  auto left = wrapping_add(read_signed(0x28), horizontal_delta);
  auto right = wrapping_add(read_signed(0x30), horizontal_delta);
  const auto horizontal_width = read_signed(0x48);
  const auto minimum_left = read_signed(0x18);
  const auto maximum_right = read_signed(0x20);
  if (left < minimum_left) {
    left = minimum_left;
    right = wrapping_add(left, horizontal_width);
  } else if (maximum_right < right) {
    right = maximum_right;
    left = wrapping_subtract(right, horizontal_width);
  }
  write_signed(0x38, left);
  write_signed(0x40, right);

  const auto vertical_delta = quantize_six_delta(
      static_cast<std::int32_t>(new_y),
      read_signed(0x0c));
  auto top = wrapping_add(read_signed(0x2c), vertical_delta);
  auto bottom = wrapping_add(read_signed(0x34), vertical_delta);
  const auto vertical_height = read_signed(0x4c);
  const auto minimum_top = read_signed(0x1c);
  const auto maximum_bottom = read_signed(0x24);
  if (top < minimum_top) {
    top = minimum_top;
    bottom = wrapping_add(top, vertical_height);
  } else if (maximum_bottom < bottom) {
    bottom = maximum_bottom;
    top = wrapping_subtract(bottom, vertical_height);
  }
  write_signed(0x3c, top);
  write_signed(0x44, bottom);

  draw_current_border(0);
  const auto signed_x = static_cast<std::int32_t>(new_x);
  const auto signed_y = static_cast<std::int32_t>(new_y);
  if (signed_x < minimum_left || maximum_right < signed_x ||
      signed_y < minimum_top || maximum_bottom < signed_y) {
    draw_current_border(1);
    hooks.reset_distance(object, nullptr);
    draw_current_border(0);
    if (hooks.get_capture() == window) hooks.release_capture();
  }

  hooks.select_surface(0);
}

}  // namespace caocao::native
