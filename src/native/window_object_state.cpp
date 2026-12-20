#include <caocao/native/window_object_state.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kConditionObjectAddress = 0x004b3d08U;
constexpr std::uint32_t kGeometryObjectAddress = 0x004b4250U;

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
    return fixed_condition_state_4b3d08();
  }
  if (address == kGeometryObjectAddress) {
    std::size_t byte_count = 0;
    return differential_global_object_4b4250(byte_count);
  }
  return nullptr;
}

WindowObjectStateDependencies dependencies = {
    &default_show_window,
    &default_global_object,
    0,
};

void __cdecl default_select_surface(std::int32_t surface_index) noexcept {
  select_surface_draw_base_47cae3(surface_index);
}

void __cdecl default_fill_rectangle(
    std::int32_t left, std::int32_t top, std::int32_t width,
    std::int32_t height, std::int32_t mode,
    std::uint32_t color) noexcept {
  fill_dialog_rectangle_41e6a3(left, top, width, height, mode, color);
}

void* __stdcall default_set_capture(void* window) noexcept {
  return ::SetCapture(static_cast<HWND>(window));
}

WindowObjectControlDependencies control_dependencies = {
    &default_select_surface,
    &default_fill_rectangle,
    &default_set_capture,
    0,
    0,
    0,
    0,
};

std::int32_t signed_mul_six_divide_48(std::uint32_t value) noexcept {
  const auto product = static_cast<std::int64_t>(
      static_cast<std::int32_t>(value)) * 6;
  return static_cast<std::int32_t>(product / 0x30);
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
      0,
      0,
  };
}

void __fastcall hide_main_window_if_unmarked_460b9e(
    void* object, void*) noexcept {
  if (load_value<std::uint32_t>(object, 0x08) != 0U) return;
  auto& hooks = window_object_state_dependencies();
  (void)hooks.show_window(
      reinterpret_cast<void*>(hooks.main_window_4b5ff0), 0);
  store_value<std::uint32_t>(object, 0x08, 1U);
}

void __fastcall reset_window_object_distance_460d59(
    void* object, void*) noexcept {
  store_value<std::uint32_t>(object, 0x10, 0U);
  store_value<std::uint32_t>(object, 0x14, 0U);
  store_value<std::uint32_t>(object, 0x08, 0U);
  store_value<std::uint32_t>(object, 0x0c, 0U);

  auto& hooks = window_object_state_dependencies();
  const auto read_condition_word = [&hooks](std::size_t offset) {
    const auto* condition = hooks.global_object(kConditionObjectAddress);
    const auto base = pointer_offset_461c90(condition);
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
  const auto packed_base = pointer_offset_461c70(packed);
  const auto at_508 = load_value<std::uint8_t>(
      reinterpret_cast<const void*>(packed_base), 0);
  const auto at_509 = load_value<std::uint8_t>(
      reinterpret_cast<const void*>(packed_base), 1);
  store_value<std::uint32_t>(object, 0x18, at_508);
  store_value<std::uint32_t>(object, 0x1c, at_509);

  const auto* geometry = hooks.global_object(kGeometryObjectAddress);
  const auto columns = field_u32_455f7c(geometry);
  const auto rows = field_u32_455fa3(geometry);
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

void* __fastcall initialize_window_object_distance_461c20(
    void* object, void*) noexcept {
  store_value<std::uint32_t>(object, 0x04, 1U);
  reset_window_object_distance_460d59(object, nullptr);
  return object;
}

void __fastcall draw_window_object_frame_460c6c(void*, void*) noexcept {
  auto& hooks = window_object_control_dependencies();
  hooks.select_surface(9);
  hooks.fill_rectangle(hooks.frame_x_486870, hooks.frame_y_486874,
                       hooks.frame_width_486878, hooks.frame_height_48687c,
                       0, 0x12U);
  hooks.select_surface(0);
}

void __fastcall capture_window_object_at_point_460cb1(
    void* object, void*, void* window,
    std::uint32_t packed_point) noexcept {
  reset_window_object_distance_460d59(object, nullptr);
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
    reset_window_object_distance_460d59(object, nullptr);
    return;
  }

  (void)window_object_control_dependencies().set_capture(window);
  store_value<std::uint32_t>(object, 0x08, x);
  store_value<std::uint32_t>(object, 0x0c, y);
  store_value<std::uint32_t>(object, 0x00, 1U);
}

}  // namespace caocao::native
