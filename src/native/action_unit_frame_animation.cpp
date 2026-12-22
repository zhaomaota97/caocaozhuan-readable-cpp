#include <caocao/native/action_unit_frame_animation.hpp>

#include <caocao/native/action_availability.hpp>
#include <caocao/native/action_form_tile.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_unit_preview_sequence.hpp>
#include <caocao/native/action_unit_selection.hpp>
#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/unit_coordinate_label.hpp>
#include <caocao/native/unit_sprite_render.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kSpriteContainer = 0x004AAB80U;
constexpr std::uintptr_t kCameraState = 0x004B4250U;
constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kActionScores = 0x004A1B68U;
constexpr std::uintptr_t kAnimationRecord = 0x004B3D08U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object) + offset;
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U) |
      (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

std::uint32_t pixel_coordinate(
    std::uint32_t cell, std::uint32_t vertical_inset = 0U) noexcept {
  return cell * 0x30U + vertical_inset;
}

std::int32_t signed_pixel(std::uint32_t value) noexcept {
  return static_cast<std::int32_t>(value);
}

std::uint8_t* image_pixels(
    ActionUnitFrameAnimationDependencies& hooks,
    std::uint32_t offset) noexcept {
  return reinterpret_cast<std::uint8_t*>(hooks.lookup_container_47fa40(
      reinterpret_cast<void*>(kImageContainer), nullptr, offset, 0U, 4U));
}

std::uint8_t* sprite_pixels(
    ActionUnitFrameAnimationDependencies& hooks,
    std::uint32_t offset) noexcept {
  return reinterpret_cast<std::uint8_t*>(hooks.lookup_container_47fa40(
      reinterpret_cast<void*>(kSpriteContainer), nullptr, offset, 0U, 4U));
}

void draw_map_bitmap(
    ActionUnitFrameAnimationDependencies& hooks, std::int32_t x,
    std::int32_t y, std::uint32_t width, std::uint32_t height,
    std::uint8_t* pixels) noexcept {
  hooks.draw_map_bitmap_451913(x, y, width, static_cast<std::int32_t>(height),
                               pixels, 0U);
}

void render_actor(
    ActionUnitFrameAnimationDependencies& hooks, std::uint32_t actor,
    std::uint32_t actor_x, std::uint32_t actor_y,
    std::uint32_t width, std::uint32_t height,
    std::uint8_t* pixels) noexcept {
  hooks.render_image_45137c(
      signed_pixel(actor_x), signed_pixel(actor_y), width, height, actor,
      pixels);
}

std::uint32_t __fastcall default_actor_default_set(
    const void* object, void* unused_edx) noexcept {
  return action_class_is_in_default_set_4400e1(object, unused_edx);
}

std::uint32_t __fastcall default_actor_class_two_or_four(
    const void* object, void* unused_edx) noexcept {
  return action_class_is_two_or_four_4400a2(object, unused_edx);
}

std::uintptr_t __fastcall default_coordinates(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return pointer_offset_403360(object);
}

std::uint32_t __fastcall default_camera_x(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_451a93(object);
}

std::uint32_t __fastcall default_camera_y(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_451aa4(object);
}

std::uint32_t __fastcall default_action_value(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_472c90(object);
}

std::uint32_t __fastcall default_unit_class(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_45f670(object);
}

void __fastcall default_increment_frame(void*, void*) noexcept {
  increment_record_byte_05_mod8(
      reinterpret_cast<std::uint8_t*>(kAnimationRecord));
}

void __fastcall default_play_sound(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept {
  (void)unused_edx;
  play_sound_reset_47467a(
      static_cast<DirectSoundState*>(state), sound, restart);
}

std::uint32_t __fastcall default_lookup(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  (void)unused_edx;
  return container_extent_pointer_47fa40(
      container, offset, first_index, count);
}

void __cdecl default_capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* pixels) noexcept {
  capture_surface_bitmap_47e251(x, y, width, height, pixels);
}

void __cdecl default_draw_map_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* pixels,
    std::uint32_t surface_state) noexcept {
  draw_map_offset_bitmap_451913(
      x, y, width, height, pixels, surface_state);
}

void __cdecl default_select(std::uint8_t unit, std::uint8_t mode) noexcept {
  select_unit_action_image_435829(unit, mode);
}

void __fastcall default_set_bits(
    void* object, void* unused_edx, std::uint32_t bits) noexcept {
  (void)unused_edx;
  set_byte_bits_442718(object, bits);
}

constexpr ActionUnitFrameAnimationDependencies kDefaultDependencies = {
    &default_actor_default_set,
    &default_actor_class_two_or_four,
    &default_coordinates,
    &default_camera_x,
    &default_camera_y,
    &default_action_value,
    &unsigned_saturating_subtract_47fa9e,
    &default_unit_class,
    &action_score_limit_500_40721b,
    &unit_class_code_43e515,
    &default_set_bits,
    &default_increment_frame,
    &set_timing_deadline_403340,
    &wait_for_timing_42c4e0,
    &retain_render_frame_41e5db,
    &release_render_frame_41e5f6,
    &default_lookup,
    &default_capture,
    &default_draw_map_bitmap,
    &draw_action_form_tile_4036f9,
    &draw_map_unit_43eb1f,
    &render_unit_image_45137c,
    &default_play_sound,
    &copy_bytes_47fcfd,
    &add_tint_palette_bitmap_4303c0,
    &adjust_palette_bitmap_43053e,
    &default_select,
    &draw_unit_coordinate_label_44faf1,
    &update_action_unit_preview_404186,
};

ActionUnitFrameAnimationDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionUnitFrameAnimationDependencies&
action_unit_frame_animation_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_frame_animation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall animate_action_unit_frames_4044e9(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = action_unit_frame_animation_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const auto actor = static_cast<std::uint32_t>(bytes[0]);
  const auto selected = static_cast<std::uint32_t>(bytes[1]);
  auto* const actor_object = reinterpret_cast<void*>(load_u32(bytes, 0x0CU));
  const auto* const selected_record = reinterpret_cast<const void*>(
      kUnitRecords + selected * kUnitRecordStride);

  const auto actor_coordinates = hooks.coordinates_403360(actor_object, nullptr);
  const auto selected_coordinates = hooks.coordinates_403360(
      selected_record, nullptr);
  const auto actor_packed = *reinterpret_cast<const std::uint16_t*>(
      actor_coordinates);
  const auto selected_packed = *reinterpret_cast<const std::uint16_t*>(
      selected_coordinates);
  const auto actor_cell_x = static_cast<std::int32_t>(actor_packed & 0xFFU) -
      static_cast<std::int32_t>(hooks.camera_x_451a93(
          reinterpret_cast<const void*>(kCameraState), nullptr)) / 0x30;
  const auto actor_cell_y = static_cast<std::int32_t>(actor_packed >> 8U) -
      static_cast<std::int32_t>(hooks.camera_y_451aa4(
          reinterpret_cast<const void*>(kCameraState), nullptr)) / 0x30;
  const auto selected_cell_x =
      static_cast<std::int32_t>(selected_packed & 0xFFU) -
      static_cast<std::int32_t>(hooks.camera_x_451a93(
          reinterpret_cast<const void*>(kCameraState), nullptr)) / 0x30;
  const auto selected_cell_y =
      static_cast<std::int32_t>(selected_packed >> 8U) -
      static_cast<std::int32_t>(hooks.camera_y_451aa4(
          reinterpret_cast<const void*>(kCameraState), nullptr)) / 0x30;

  const auto actor_cell_x_u = static_cast<std::uint32_t>(actor_cell_x);
  const auto actor_cell_y_u = static_cast<std::uint32_t>(actor_cell_y);
  const auto selected_cell_x_u =
      static_cast<std::uint32_t>(selected_cell_x);
  const auto selected_cell_y_u =
      static_cast<std::uint32_t>(selected_cell_y);
  const auto actor_x = pixel_coordinate(actor_cell_x_u);
  const auto selected_x = pixel_coordinate(selected_cell_x_u);

  alignas(4) std::array<std::uint8_t, 0x1000> scratch{};

  for (std::uint32_t frame = 0; frame < 0x1BU; ++frame) {
    switch (frame) {
      case 0: {
        hooks.retain_frame_41e5db();
        hooks.draw_tile_4036f9(actor_cell_x, actor_cell_y);
        hooks.draw_tile_4036f9(selected_cell_x, selected_cell_y);

        auto* const actor_capture = image_pixels(hooks, 0x4900U);
        hooks.capture_surface_4519e6(
            signed_pixel(actor_x - 8U),
            signed_pixel(pixel_coordinate(actor_cell_y_u, 0x30U)),
            0x40U, 0x40, actor_capture);
        auto* const selected_capture = image_pixels(hooks, 0x5900U);
        hooks.capture_surface_4519e6(
            signed_pixel(selected_x - 8U),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x30U)),
            0x40U, 0x40, selected_capture);

        hooks.increment_record_frame_406730(nullptr, nullptr);
        draw_map_bitmap(
            hooks, signed_pixel(selected_x - 8U),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x5900U));
        draw_map_bitmap(
            hooks, signed_pixel(actor_x - 8U),
            signed_pixel(pixel_coordinate(actor_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x4900U));
        hooks.draw_map_unit_43eb1f(
            signed_pixel(selected_x),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x38U)),
            selected);

        const auto class_code = hooks.unit_class_code_43e515(actor);
        render_actor(
            hooks, actor, actor_x,
            pixel_coordinate(actor_cell_y_u, 0x38U), 0x30U, 0x30U,
            sprite_pixels(
                hooks, actor * 0x6300U + (class_code + 6U) * 0x900U));
        hooks.release_frame_41e5f6();
        break;
      }
      case 2: {
        hooks.retain_frame_41e5db();
        draw_map_bitmap(
            hooks, signed_pixel(selected_x - 8U),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x5900U));
        draw_map_bitmap(
            hooks, signed_pixel(actor_x - 8U),
            signed_pixel(pixel_coordinate(actor_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x4900U));
        hooks.draw_map_unit_43eb1f(
            signed_pixel(selected_x),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x38U)),
            selected);
        render_actor(
            hooks, actor, actor_x - 8U,
            pixel_coordinate(actor_cell_y_u, 0x30U), 0x40U, 0x40U,
            image_pixels(hooks, 0U));
        hooks.release_frame_41e5f6();

        if (hooks.actor_default_set_4400e1(actor_object, nullptr) != 0U) {
          hooks.play_sound_47467a(
              reinterpret_cast<void*>(kSoundState), nullptr, 0x22, 1);
        } else if (hooks.actor_class_two_or_four_4400a2(
                       actor_object, nullptr) != 0U) {
          hooks.play_sound_47467a(
              reinterpret_cast<void*>(kSoundState), nullptr, 0x25, 1);
        } else {
          hooks.play_sound_47467a(
              reinterpret_cast<void*>(kSoundState), nullptr, 0x20, 1);
        }
        break;
      }
      case 8: {
        hooks.retain_frame_41e5db();
        hooks.increment_record_frame_406730(nullptr, nullptr);
        draw_map_bitmap(
            hooks, signed_pixel(selected_x - 8U),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x5900U));
        draw_map_bitmap(
            hooks, signed_pixel(actor_x - 8U),
            signed_pixel(pixel_coordinate(actor_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x4900U));
        hooks.draw_map_unit_43eb1f(
            signed_pixel(selected_x),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x38U)),
            selected);

        const auto flag604 = load_u32(bytes, 0x604U);
        if (hooks.actor_class_two_or_four_4400a2(
                actor_object, nullptr) == 0U) {
          if (flag604 == 0U) {
            render_actor(
                hooks, actor, actor_x - 8U,
                pixel_coordinate(actor_cell_y_u, 0x30U), 0x40U, 0x40U,
                image_pixels(hooks, 0U));
          } else {
            hooks.copy_47fcfd(
                image_pixels(hooks, 0U), scratch.data(), 0x1000U);
            render_actor(
                hooks, actor, actor_x - 8U,
                pixel_coordinate(actor_cell_y_u, 0x30U), 0x40U, 0x40U,
                scratch.data());
            hooks.release_frame_41e5f6();
            hooks.play_sound_47467a(
                reinterpret_cast<void*>(kSoundState), nullptr, 0x21, 1);
            for (std::uint8_t index = 0; index < 6U; ++index) {
              hooks.set_deadline_403340(
                  reinterpret_cast<void*>(kTimingState), nullptr, 1U);
              hooks.wait_42c4e0();
              hooks.retain_frame_41e5db();
              hooks.tint_4303c0(
                  scratch.data(), 0x40, 0x40,
                  static_cast<std::uint8_t>(index / 2U + 1U));
              render_actor(
                  hooks, actor, actor_x - 8U,
                  pixel_coordinate(actor_cell_y_u, 0x30U), 0x40U, 0x40U,
                  scratch.data());
              hooks.release_frame_41e5f6();
            }
          }
          hooks.release_frame_41e5f6();
        } else {
          if (flag604 == 0U) {
            render_actor(
                hooks, actor, actor_x - 8U,
                pixel_coordinate(actor_cell_y_u, 0x30U), 0x40U, 0x40U,
                image_pixels(hooks, 0x1000U));
          } else {
            hooks.copy_47fcfd(
                image_pixels(hooks, 0x1000U), scratch.data(), 0x1000U);
            render_actor(
                hooks, actor, actor_x - 8U,
                pixel_coordinate(actor_cell_y_u, 0x30U), 0x40U, 0x40U,
                scratch.data());
            hooks.release_frame_41e5f6();
            hooks.play_sound_47467a(
                reinterpret_cast<void*>(kSoundState), nullptr, 0x21, 1);
            for (std::uint8_t index = 0; index < 6U; ++index) {
              hooks.set_deadline_403340(
                  reinterpret_cast<void*>(kTimingState), nullptr, 1U);
              hooks.wait_42c4e0();
              hooks.retain_frame_41e5db();
              hooks.tint_4303c0(
                  scratch.data(), 0x40, 0x40,
                  static_cast<std::uint8_t>(index / 2U + 1U));
              render_actor(
                  hooks, actor, actor_x - 8U,
                  pixel_coordinate(actor_cell_y_u, 0x30U), 0x40U, 0x40U,
                  scratch.data());
              hooks.release_frame_41e5f6();
            }
          }
          hooks.release_frame_41e5f6();
          hooks.set_deadline_403340(
              reinterpret_cast<void*>(kTimingState), nullptr, 8U);
          hooks.wait_42c4e0();
        }
        break;
      }
      case 0xC: {
        hooks.retain_frame_41e5db();
        draw_map_bitmap(
            hooks, signed_pixel(selected_x - 8U),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x5900U));
        draw_map_bitmap(
            hooks, signed_pixel(actor_x - 8U),
            signed_pixel(pixel_coordinate(actor_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x4900U));
        hooks.draw_map_unit_43eb1f(
            signed_pixel(selected_x),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x38U)),
            selected);
        render_actor(
            hooks, actor, actor_x - 8U,
            pixel_coordinate(actor_cell_y_u, 0x30U), 0x40U, 0x40U,
            image_pixels(hooks, 0x1000U));
        hooks.release_frame_41e5f6();
        break;
      }
      case 0xD: {
        hooks.retain_frame_41e5db();
        draw_map_bitmap(
            hooks, signed_pixel(selected_x - 8U),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x5900U));
        draw_map_bitmap(
            hooks, signed_pixel(actor_x - 8U),
            signed_pixel(pixel_coordinate(actor_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x4900U));

        if (hooks.action_value_472c90(selected_record, nullptr) == 0U) {
          hooks.draw_map_unit_43eb1f(
              signed_pixel(selected_x),
              signed_pixel(pixel_coordinate(selected_cell_y_u, 0x38U)),
              selected);
          hooks.play_sound_47467a(
              reinterpret_cast<void*>(kSoundState), nullptr, 7, 1);
        } else {
          const auto slot84 = load_u32(bytes, 0x84U);
          const auto slot254 = load_u32(bytes, 0x254U);
          const auto flag604 = load_u32(bytes, 0x604U);
          const auto selected_outer_x = selected_x + load_u32(bytes, 0x60CU);
          const auto selected_outer_y =
              pixel_coordinate(selected_cell_y_u, 0x38U) +
              load_u32(bytes, 0x610U);
          if (slot84 == 0U && slot254 == 0U) {
            render_actor(
                hooks, selected, selected_outer_x, selected_outer_y,
                0x30U, 0x30U, image_pixels(hooks, 0x4000U));
            hooks.select_unit_435829(
                static_cast<std::uint8_t>(selected),
                static_cast<std::uint8_t>(actor));
            hooks.play_sound_47467a(
                reinterpret_cast<void*>(kSoundState), nullptr,
                static_cast<std::int32_t>(0x1EU + (flag604 != 0U)), 1);
          } else {
            hooks.copy_47fcfd(
                image_pixels(hooks, 0x4000U), scratch.data(), 0x900U);
            hooks.tint_4303c0(scratch.data(), 0x30, 0x30, 0x0CU);
            render_actor(
                hooks, selected, selected_outer_x, selected_outer_y,
                0x30U, 0x30U, scratch.data());
            hooks.play_sound_47467a(
                reinterpret_cast<void*>(kSoundState), nullptr,
                static_cast<std::int32_t>(0x23U + (flag604 != 0U)), 1);
          }
        }
        render_actor(
            hooks, actor, actor_x - 8U,
            pixel_coordinate(actor_cell_y_u, 0x30U), 0x40U, 0x40U,
            image_pixels(hooks, 0x2000U));
        hooks.release_frame_41e5f6();
        break;
      }
      case 0xE: {
        hooks.retain_frame_41e5db();
        draw_map_bitmap(
            hooks, signed_pixel(selected_x - 8U),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x5900U));
        draw_map_bitmap(
            hooks, signed_pixel(actor_x - 8U),
            signed_pixel(pixel_coordinate(actor_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x4900U));

        if (hooks.action_value_472c90(selected_record, nullptr) == 0U) {
          hooks.draw_map_unit_43eb1f(
              signed_pixel(selected_x),
              signed_pixel(pixel_coordinate(selected_cell_y_u, 0x38U)),
              selected);
        } else {
          const auto slot84 = load_u32(bytes, 0x84U);
          const auto slot254 = load_u32(bytes, 0x254U);
          const auto flag604 = load_u32(bytes, 0x604U);
          const auto selected_outer_x = selected_x + load_u32(bytes, 0x60CU);
          const auto selected_outer_y =
              pixel_coordinate(selected_cell_y_u, 0x38U) +
              load_u32(bytes, 0x610U);
          if (slot84 == 0U && slot254 == 0U) {
            render_actor(
                hooks, selected, selected_outer_x, selected_outer_y,
                0x30U, 0x30U, image_pixels(hooks, 0x4000U));
            hooks.select_unit_435829(
                static_cast<std::uint8_t>(selected),
                static_cast<std::uint8_t>(actor));
          } else {
            hooks.copy_47fcfd(
                image_pixels(hooks, 0x4000U), scratch.data(), 0x900U);
            hooks.tint_4303c0(scratch.data(), 0x30, 0x30, 0x0CU);
            if (flag604 != 0U) {
              hooks.adjust_43053e(
                  scratch.data(), 0x30, 0x30, 0x0FU, 0x0FU, 4U);
            }
            render_actor(
                hooks, selected, selected_outer_x, selected_outer_y,
                0x30U, 0x30U, scratch.data());
          }
        }
        render_actor(
            hooks, actor, actor_x - 8U,
            pixel_coordinate(actor_cell_y_u, 0x30U), 0x40U, 0x40U,
            image_pixels(hooks, 0x3000U));
        hooks.release_frame_41e5f6();
        break;
      }
      case 0xF: {
        hooks.retain_frame_41e5db();
        draw_map_bitmap(
            hooks, signed_pixel(selected_x - 8U),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x5900U));
        draw_map_bitmap(
            hooks, signed_pixel(actor_x - 8U),
            signed_pixel(pixel_coordinate(actor_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x4900U));
        if (hooks.action_value_472c90(selected_record, nullptr) == 0U) {
          hooks.draw_map_unit_43eb1f(
              signed_pixel(selected_x),
              signed_pixel(pixel_coordinate(selected_cell_y_u, 0x38U)),
              selected);
        } else {
          render_actor(
              hooks, selected, selected_x,
              pixel_coordinate(selected_cell_y_u, 0x38U),
              0x30U, 0x30U, image_pixels(hooks, 0x4000U));
        }
        render_actor(
            hooks, actor, actor_x - 8U,
            pixel_coordinate(actor_cell_y_u, 0x30U), 0x40U, 0x40U,
            image_pixels(hooks, 0x3000U));
        hooks.release_frame_41e5f6();
        break;
      }
      case 0x11: {
        hooks.retain_frame_41e5db();
        draw_map_bitmap(
            hooks, signed_pixel(selected_x - 8U),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x5900U));
        draw_map_bitmap(
            hooks, signed_pixel(actor_x - 8U),
            signed_pixel(pixel_coordinate(actor_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x4900U));
        if (hooks.action_value_472c90(selected_record, nullptr) == 0U) {
          hooks.draw_map_unit_43eb1f(
              signed_pixel(selected_x),
              signed_pixel(pixel_coordinate(selected_cell_y_u, 0x38U)),
              selected);
          render_actor(
              hooks, actor, actor_x - 8U,
              pixel_coordinate(actor_cell_y_u, 0x30U), 0x40U, 0x40U,
              image_pixels(hooks, 0x3000U));
        } else {
          render_actor(
              hooks, selected, selected_x,
              pixel_coordinate(selected_cell_y_u, 0x38U),
              0x30U, 0x30U, image_pixels(hooks, 0x4000U));
          render_actor(
              hooks, actor, actor_x - 8U,
              pixel_coordinate(actor_cell_y_u, 0x30U), 0x40U, 0x40U,
              image_pixels(hooks, 0x3000U));
          const auto slot84 = load_u32(bytes, 0x84U);
          const auto slot254 = load_u32(bytes, 0x254U);
          if (slot84 != 0U) {
            hooks.draw_label_44faf1(selected, slot84, 0x12U, 0x18U);
          } else if (slot254 != 0U) {
            hooks.draw_label_44faf1(selected, slot254, 0x45U, 0x18U);
          }
        }
        hooks.release_frame_41e5f6();
        hooks.update_preview_404186(receiver, nullptr, frame);
        break;
      }
      case 0x19: {
        const auto available = hooks.saturating_subtract_47fa9e(
            hooks.action_value_472c90(selected_record, nullptr),
            load_u32(bytes, 0x84U));
        const auto class_id = hooks.unit_class_45f670(
            selected_record, nullptr);
        const auto score = hooks.action_score_40721b(
            reinterpret_cast<const void*>(
                kActionScores + class_id * kActionRecordStride),
            nullptr);
        if (available < score / 5U) {
          hooks.set_bits_442718(
              const_cast<void*>(selected_record), nullptr, 0x20U);
        }

        hooks.retain_frame_41e5db();
        hooks.draw_tile_4036f9(selected_cell_x, selected_cell_y);
        auto* const selected_capture = image_pixels(hooks, 0x5900U);
        hooks.capture_surface_4519e6(
            signed_pixel(selected_x - 8U),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x30U)),
            0x40U, 0x40, selected_capture);
        draw_map_bitmap(
            hooks, signed_pixel(selected_x - 8U),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x5900U));
        draw_map_bitmap(
            hooks, signed_pixel(actor_x - 8U),
            signed_pixel(pixel_coordinate(actor_cell_y_u, 0x30U)),
            0x40U, 0x40, image_pixels(hooks, 0x4900U));
        hooks.draw_map_unit_43eb1f(
            signed_pixel(selected_x),
            signed_pixel(pixel_coordinate(selected_cell_y_u, 0x38U)),
            selected);
        hooks.draw_map_unit_43eb1f(
            signed_pixel(actor_x),
            signed_pixel(pixel_coordinate(actor_cell_y_u, 0x38U)),
            actor);
        hooks.release_frame_41e5f6();
        hooks.update_preview_404186(receiver, nullptr, frame);
        break;
      }
      default:
        break;
    }

    hooks.set_deadline_403340(
        reinterpret_cast<void*>(kTimingState), nullptr, 1U);
    hooks.wait_42c4e0();
  }
}

}  // namespace caocao::native
