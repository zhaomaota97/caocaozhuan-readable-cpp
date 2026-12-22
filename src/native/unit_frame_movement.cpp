#include <caocao/native/unit_frame_movement.hpp>

#include <caocao/native/dialog_support.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/palette_blend.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/unit_frame_rendering.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitFrameTable930 = 0x0048c930U;
constexpr std::uintptr_t kUnitFrameTable950 = 0x0048c950U;
constexpr std::uintptr_t kUnitFrameContainer = 0x004ae4c8U;
constexpr std::uintptr_t kUiResourceState = 0x004ac538U;
constexpr std::uintptr_t kTimingState = 0x004b1b18U;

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

std::uint32_t __fastcall default_table_930(
    std::uint32_t index) noexcept {
  return load_u32(reinterpret_cast<const void*>(kUnitFrameTable930),
                  static_cast<std::size_t>(index) * 4U);
}

std::uint32_t __fastcall default_table_950(
    std::uint32_t index) noexcept {
  return load_u32(reinterpret_cast<const void*>(kUnitFrameTable950),
                  static_cast<std::size_t>(index) * 4U);
}

void __fastcall default_capture(
    void* object, void* unused_edx, std::uint32_t index) noexcept {
  capture_unit_frame(object, unused_edx, index);
}

std::uint32_t __fastcall default_container(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  (void)unused_edx;
  return container_extent_pointer(
      container, offset, first_index, count);
}

std::int32_t __fastcall default_record_width(
    const void* record, void* unused_edx) noexcept {
  return dialog_record_width(record, unused_edx);
}

void __fastcall default_decode(
    void* resource, void* unused_edx, std::int32_t index,
    std::uint8_t* output) noexcept {
  (void)resource;
  (void)unused_edx;
  decode_fixed_ui_resource(
      static_cast<std::uint32_t>(index), output);
}

void __cdecl default_retain() noexcept {
  retain_render_frame();
}

void __cdecl default_blend(
    std::int32_t width, std::int32_t height, const std::uint8_t* mask,
    const std::uint8_t* source, std::uint8_t* destination,
    std::uint8_t blend_amount, std::int32_t mode,
    const std::uint8_t* optional_palette, std::uint8_t factor) noexcept {
  blend_indexed_bitmap(
      width, height, mask, source, destination, blend_amount, mode,
      optional_palette, factor);
}

void __cdecl default_draw(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, const void* bitmap) noexcept {
  draw_surface_bitmap(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), width,
      static_cast<std::int32_t>(height),
      static_cast<const std::uint8_t*>(bitmap));
}

void __cdecl default_release() noexcept {
  release_render_frame();
}

void __fastcall default_deadline(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(timing, unused_edx, amount);
}

void __cdecl default_wait() noexcept {
  wait_for_timing();
}

void __fastcall default_draw_indexed(
    void* object, void* unused_edx, std::uint32_t index) noexcept {
  draw_unit_frame(object, unused_edx, index);
}

void __fastcall default_capture_indexed(
    void* object, void* unused_edx, std::uint32_t index) noexcept {
  capture_unit_frame(object, unused_edx, index);
}

void __fastcall default_animate_indexed(
    void* object, void* unused_edx, std::uint32_t index,
    std::uint32_t prepare, std::uint32_t animate) noexcept {
  animate_unit_frame(
      object, unused_edx, index, prepare, animate);
}

constexpr UnitFrameAnimationDependencies kDefaultAnimationDependencies = {
    &default_table_930,
    &default_table_950,
    &default_capture,
    &default_container,
    &default_record_width,
    &default_decode,
    &default_retain,
    &default_blend,
    &default_draw,
    &default_release,
    &default_deadline,
    &default_wait,
};

constexpr UnitFrameMovementDependencies kDefaultMovementDependencies = {
    &default_draw_indexed,
    &default_capture_indexed,
    &default_animate_indexed,
    &default_retain,
    &default_release,
    &default_deadline,
    &default_wait,
};

void __cdecl default_palette(
    std::int32_t first_index, std::int32_t count,
    std::uint8_t* output) noexcept {
  read_palette_rgb(first_index, count, output);
}

constexpr UnitFramePresenceDependencies kDefaultPresenceDependencies = {
    &default_table_930,
    &default_table_950,
    &default_container,
    &default_blend,
    &default_draw,
    &default_draw_indexed,
    &default_animate_indexed,
    &default_retain,
    &default_release,
    &default_deadline,
    &default_wait,
    &default_palette,
};

UnitFrameAnimationDependencies animation_dependencies =
    kDefaultAnimationDependencies;
UnitFrameMovementDependencies movement_dependencies =
    kDefaultMovementDependencies;
UnitFramePresenceDependencies presence_dependencies =
    kDefaultPresenceDependencies;

std::int32_t truncate_quarter(std::int32_t value) noexcept {
  return value / 4;
}

std::int32_t absolute_i32(std::int32_t value) noexcept {
  return value < 0 ? static_cast<std::int32_t>(0U - static_cast<std::uint32_t>(value))
                   : value;
}

std::int32_t subtract_i32(std::uint32_t left,
                          std::uint32_t right) noexcept {
  return static_cast<std::int32_t>(left - right);
}

}  // namespace

UnitFrameAnimationDependencies&
unit_frame_animation_dependencies() noexcept {
  return animation_dependencies;
}

void reset_unit_frame_animation_dependencies() noexcept {
  animation_dependencies = kDefaultAnimationDependencies;
}

UnitFrameMovementDependencies&
unit_frame_movement_dependencies() noexcept {
  return movement_dependencies;
}

void reset_unit_frame_movement_dependencies() noexcept {
  movement_dependencies = kDefaultMovementDependencies;
}

UnitFramePresenceDependencies&
unit_frame_presence_dependencies() noexcept {
  return presence_dependencies;
}

void reset_unit_frame_presence_dependencies() noexcept {
  presence_dependencies = kDefaultPresenceDependencies;
}

void __fastcall animate_unit_frame(
    void* object, void*, std::uint32_t index,
    std::uint32_t prepare, std::uint32_t animate) noexcept {
  auto& hooks = unit_frame_animation_dependencies();
  const auto low_index = index & 0xffU;
  auto* const entry = static_cast<std::uint8_t*>(object) +
                      static_cast<std::size_t>(low_index) * 0x0cU;

  if (prepare != 0U) {
    hooks.capture_unit_frame_animation_dependencies(object, nullptr, low_index);
    const auto record_pixels = hooks.container(
        reinterpret_cast<void*>(kUnitFrameContainer), nullptr,
        hooks.table_930(low_index), 0U, 4U);
    const auto record_index = load_u32(entry, 0U);
    const auto* const record =
        differential_action_record(record_index);
    const auto decoded_width = hooks.record_width(record, nullptr);
    hooks.decode(
        reinterpret_cast<void*>(kUiResourceState), nullptr, decoded_width,
        reinterpret_cast<std::uint8_t*>(
            static_cast<std::uintptr_t>(record_pixels)));

    if (animate != 0U) {
      for (std::uint32_t frame = 0x0fU; frame != 0U; --frame) {
        hooks.retain();
        const auto scratch = hooks.container(
            reinterpret_cast<void*>(kUnitFrameContainer), nullptr,
            0x20800U, 0U, 4U);
        const auto source = hooks.container(
            reinterpret_cast<void*>(kUnitFrameContainer), nullptr,
            hooks.table_950(low_index), 0U, 4U);
        const auto mask = hooks.container(
            reinterpret_cast<void*>(kUnitFrameContainer), nullptr,
            hooks.table_930(low_index), 0U, 4U);
        hooks.blend(
            0x40, 0x50,
            reinterpret_cast<const std::uint8_t*>(
                static_cast<std::uintptr_t>(mask)),
            reinterpret_cast<const std::uint8_t*>(
                static_cast<std::uintptr_t>(source)),
            reinterpret_cast<std::uint8_t*>(
                static_cast<std::uintptr_t>(scratch)),
            static_cast<std::uint8_t>(frame), 1, nullptr, 0U);
        const auto current_scratch = hooks.container(
            reinterpret_cast<void*>(kUnitFrameContainer), nullptr,
            0x20800U, 0U, 4U);
        hooks.draw_animate_unit_frame(
            load_u32(entry, 4U), load_u32(entry, 8U), 0x40U, 0x50U,
            reinterpret_cast<const void*>(
                static_cast<std::uintptr_t>(current_scratch)));
        hooks.release_animate_unit_frame();
        hooks.deadline_unit_frame_animation_dependencies(
            reinterpret_cast<void*>(kTimingState), nullptr, 1U);
        hooks.wait_animate_action_unit_frames();
      }
    }
  }

  hooks.retain();
  const auto final_pixels = hooks.container(
      reinterpret_cast<void*>(kUnitFrameContainer), nullptr,
      hooks.table_930(low_index), 0U, 4U);
  hooks.draw_animate_unit_frame(
      load_u32(entry, 4U), load_u32(entry, 8U), 0x40U, 0x50U,
      reinterpret_cast<const void*>(
          static_cast<std::uintptr_t>(final_pixels)));
  hooks.release_animate_unit_frame();
}

void __fastcall move_unit_frame(
    void* object, void*, std::uint32_t identity,
    std::int32_t target_x, std::int32_t target_y) noexcept {
  const auto index = find_stride_twelve_entry(object, identity);
  if (index == 0xffU) return;

  auto& hooks = unit_frame_movement_dependencies();
  auto* const entry = static_cast<std::uint8_t*>(object) +
                      static_cast<std::size_t>(index) * 0x0cU;
  const auto destination_y = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(target_y) + 0x28U);

  const auto x_quarter = absolute_i32(truncate_quarter(subtract_i32(
      load_u32(entry, 4U), static_cast<std::uint32_t>(target_x))));
  const auto y_quarter = absolute_i32(truncate_quarter(subtract_i32(
      load_u32(entry, 8U), static_cast<std::uint32_t>(destination_y))));
  const auto selected_distance =
      y_quarter < x_quarter ? x_quarter : y_quarter;

  std::int32_t x_step = 0;
  std::int32_t y_step = 0;
  if (selected_distance != 0) {
    x_step = subtract_i32(static_cast<std::uint32_t>(target_x),
                          load_u32(entry, 4U)) / selected_distance;
    y_step = subtract_i32(static_cast<std::uint32_t>(destination_y),
                          load_u32(entry, 8U)) / selected_distance;
  }
  if (x_step == 0) {
    x_step = static_cast<std::int32_t>(load_u32(entry, 4U)) >= target_x
        ? -1 : 1;
  }
  if (y_step == 0) {
    y_step = static_cast<std::int32_t>(load_u32(entry, 8U)) >= destination_y
        ? -1 : 1;
  }

  for (;;) {
    const auto remaining_x = absolute_i32(subtract_i32(
        load_u32(entry, 4U), static_cast<std::uint32_t>(target_x)));
    if (remaining_x < absolute_i32(x_step)) {
      x_step = subtract_i32(static_cast<std::uint32_t>(target_x),
                            load_u32(entry, 4U));
    }
    const auto remaining_y = absolute_i32(subtract_i32(
        load_u32(entry, 8U), static_cast<std::uint32_t>(destination_y)));
    if (remaining_y < absolute_i32(y_step)) {
      y_step = subtract_i32(static_cast<std::uint32_t>(destination_y),
                            load_u32(entry, 8U));
    }

    hooks.retain();
    hooks.draw_unit_frame_movement_dependencies(object, nullptr, index);
    if (static_cast<std::int32_t>(load_u32(entry, 4U)) != target_x) {
      store_u32(entry, 4U,
                load_u32(entry, 4U) +
                    static_cast<std::uint32_t>(x_step));
    }
    if (static_cast<std::int32_t>(load_u32(entry, 8U)) != destination_y) {
      store_u32(entry, 8U,
                load_u32(entry, 8U) +
                    static_cast<std::uint32_t>(y_step));
    }
    hooks.capture_unit_frame_animation_dependencies(object, nullptr, index);
    hooks.animate_show_unit_frame(object, nullptr, index, 0U, 1U);
    hooks.release_animate_unit_frame();

    if (static_cast<std::int32_t>(load_u32(entry, 4U)) == target_x &&
        static_cast<std::int32_t>(load_u32(entry, 8U)) == destination_y) {
      return;
    }
    hooks.deadline_unit_frame_animation_dependencies(
        reinterpret_cast<void*>(kTimingState), nullptr, 1U);
    hooks.wait_animate_action_unit_frames();
  }
}

void __fastcall hide_unit_frame(
    void* object, void*, std::uint32_t identity) noexcept {
  const auto index = find_stride_twelve_entry(object, identity);
  if (index == 0xffU) return;

  auto& hooks = unit_frame_presence_dependencies();
  auto* const entry = static_cast<std::uint8_t*>(object) +
                      static_cast<std::size_t>(index) * 0x0cU;
  for (std::uint32_t frame = 0U; frame < 0x10U; ++frame) {
    hooks.retain();
    const auto scratch = hooks.container(
        reinterpret_cast<void*>(kUnitFrameContainer), nullptr,
        0x20800U, 0U, 4U);
    const auto source = hooks.container(
        reinterpret_cast<void*>(kUnitFrameContainer), nullptr,
        hooks.table_950(index), 0U, 4U);
    const auto mask = hooks.container(
        reinterpret_cast<void*>(kUnitFrameContainer), nullptr,
        hooks.table_930(index), 0U, 4U);
    hooks.blend(
        0x40, 0x50,
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(mask)),
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(source)),
        reinterpret_cast<std::uint8_t*>(
            static_cast<std::uintptr_t>(scratch)),
        static_cast<std::uint8_t>(frame), 1, nullptr, 0U);
    const auto current_scratch = hooks.container(
        reinterpret_cast<void*>(kUnitFrameContainer), nullptr,
        0x20800U, 0U, 4U);
    hooks.draw_animate_unit_frame(
        load_u32(entry, 4U), load_u32(entry, 8U), 0x40U, 0x50U,
        reinterpret_cast<const void*>(
            static_cast<std::uintptr_t>(current_scratch)));
    hooks.release_animate_unit_frame();
    hooks.deadline_unit_frame_animation_dependencies(
        reinterpret_cast<void*>(kTimingState), nullptr, 1U);
    hooks.wait_animate_action_unit_frames();
  }

  hooks.retain();
  hooks.draw_unit_frame_movement_dependencies(object, nullptr, index);
  hooks.release_animate_unit_frame();
  store_u32(entry, 0U, 0xffffU);
  store_u32(entry, 4U, 0U);
  store_u32(entry, 8U, 0U);
}

void __fastcall show_unit_frame(
    void* object, void*, std::uint32_t identity,
    std::uint32_t x, std::int32_t y) noexcept {
  const auto index = find_stride_twelve_entry(object, 0xffffU);
  if (index == 0xffU) return;

  auto& hooks = unit_frame_presence_dependencies();
  auto* const entry = static_cast<std::uint8_t*>(object) +
                      static_cast<std::size_t>(index) * 0x0cU;
  store_u32(entry, 0U, identity);
  store_u32(entry, 4U, x);
  store_u32(entry, 8U, static_cast<std::uint32_t>(y) + 0x28U);

  std::uint8_t colors[3] = {};
  hooks.palette_unit_frame_presence_dependencies(0x3a, 1, colors);
  if (colors[0] == 0U && colors[1] == 0U && colors[2] == 0U) {
    hooks.animate_show_unit_frame(object, nullptr, index, 1U, 0U);
  } else {
    hooks.animate_show_unit_frame(object, nullptr, index, 1U, 1U);
  }
}

}  // namespace caocao::native
