#include <caocao/native/action_unit_preview_sequence.hpp>

#include <caocao/native/action_records.hpp>
#include <caocao/native/action_special_image_preview.hpp>
#include <caocao/native/action_form_tile.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/unit_coordinate_label.hpp>
#include <caocao/native/unit_sprite_render.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kCameraState = 0x004B4250U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kActionScores = 0x004A1B68U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionScoreStride = 0x48U;

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  const auto* const bytes =
      static_cast<const std::uint8_t*>(object) + offset;
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U) |
      (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

void store_u8(void* object, std::size_t offset, std::uint8_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] = value;
}

std::uint8_t* __fastcall default_copy_coordinates(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept {
  (void)unused_edx;
  return copy_record_prefix(destination, source);
}

std::uintptr_t __fastcall default_record_coordinates(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return pointer_offset_403360(record);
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

void __fastcall default_play_sound(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept {
  (void)unused_edx;
  play_sound_reset_47467a(
      static_cast<DirectSoundState*>(state), sound, restart);
}

void __fastcall default_set_bits(
    void* object, void* unused_edx, std::uint32_t bits) noexcept {
  (void)unused_edx;
  set_byte_bits_442718(object, bits);
}

std::uint32_t __fastcall default_lookup(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  (void)unused_edx;
  return container_extent_pointer_47fa40(
      container, offset, first_index, count);
}

const ActionUnitPreviewSequenceDependencies kDefaultDependencies = {
    &preview_action_special_image_403d85,
    &default_record_coordinates,
    &default_copy_coordinates,
    &default_camera_x,
    &default_camera_y,
    &set_timing_deadline_403340,
    &wait_for_timing_42c4e0,
    &retain_render_frame_41e5db,
    &draw_action_form_tile_4036f9,
    &default_action_value,
    &draw_map_unit_43eb1f,
    &default_lookup,
    &render_unit_image_45137c,
    &release_render_frame_41e5f6,
    &draw_unit_coordinate_label_44faf1,
    &default_play_sound,
    &default_unit_class,
    &unsigned_saturating_subtract_47fa9e,
    &action_score_limit_500_40721b,
    &default_set_bits,
};

ActionUnitPreviewSequenceDependencies dependencies = kDefaultDependencies;

const void* unit_record(std::uint32_t selector) noexcept {
  return reinterpret_cast<const void*>(
      kUnitRecords + selector * kUnitRecordStride);
}

void* unit_record_mutable(std::uint32_t selector) noexcept {
  return reinterpret_cast<void*>(
      kUnitRecords + selector * kUnitRecordStride);
}

void run_preview(
    ActionUnitPreviewSequenceDependencies& hooks, void* receiver,
    std::uint32_t selected_index, std::uint32_t selector,
    std::uint32_t cell_x, std::uint32_t cell_y,
    std::uint32_t pixel_x, std::uint32_t pixel_y) noexcept {
  hooks.set_deadline_403340(
      reinterpret_cast<void*>(kTimingState), nullptr, 4U);
  hooks.wait_42c4e0();
  hooks.retain_frame_41e5db();
  hooks.draw_tile_4036f9(
      static_cast<std::int32_t>(cell_x),
      static_cast<std::int32_t>(cell_y));

  if (hooks.action_value_472c90(unit_record(selector), nullptr) == 0U) {
    hooks.draw_map_unit_43eb1f(
        static_cast<std::int32_t>(pixel_x),
        static_cast<std::int32_t>(pixel_y), selector);
  } else {
    hooks.render_image_45137c(
        static_cast<std::int32_t>(pixel_x),
        static_cast<std::int32_t>(pixel_y), 0x30U, 0x30U, selector,
        reinterpret_cast<const std::uint8_t*>(static_cast<std::uintptr_t>(
            hooks.lookup_container_47fa40(
                reinterpret_cast<void*>(kImageContainer), nullptr,
                0x4000U, 0U, 4U))));
    hooks.release_frame_41e5f6();
    hooks.set_deadline_403340(
        reinterpret_cast<void*>(kTimingState), nullptr, 2U);
    hooks.wait_42c4e0();
    hooks.retain_frame_41e5db();

    const auto slot84 = load_u32(
        receiver, 0x84U + selected_index * sizeof(std::uint32_t));
    const auto slot254 = load_u32(
        receiver, 0x254U + selected_index * sizeof(std::uint32_t));
    const auto flag = load_u32(receiver, 0x604U) != 0U ? 1 : 0;
    if (slot84 != 0U) {
      hooks.draw_label_44faf1(selector, slot84, 0x12U, 0x18U);
      hooks.play_sound_47467a(
          reinterpret_cast<void*>(kSoundState), nullptr,
          0x23 + flag, 1);
    } else if (slot254 != 0U) {
      hooks.draw_label_44faf1(selector, slot254, 0x45U, 0x18U);
      hooks.play_sound_47467a(
          reinterpret_cast<void*>(kSoundState), nullptr,
          0x23 + flag, 1);
    } else {
      hooks.play_sound_47467a(
          reinterpret_cast<void*>(kSoundState), nullptr,
          0x1E + flag, 1);
    }
  }

  hooks.release_frame_41e5f6();
}

void run_availability(
    ActionUnitPreviewSequenceDependencies& hooks, std::uint32_t selector,
    std::uint32_t cell_x, std::uint32_t cell_y,
    std::uint32_t pixel_x, std::uint32_t pixel_y,
    std::uint32_t slot84) noexcept {
  const auto available = hooks.saturating_subtract_47fa9e(
      hooks.action_value_472c90(unit_record(selector), nullptr), slot84);
  const auto class_id = hooks.unit_class_45f670(
      unit_record(selector), nullptr);
  const auto score = hooks.action_score_40721b(
      reinterpret_cast<const void*>(
          kActionScores + class_id * kActionScoreStride),
      nullptr);
  if (available < score / 5U) {
    hooks.set_bits_442718(unit_record_mutable(selector), nullptr, 0x20U);
  }

  hooks.set_deadline_403340(
      reinterpret_cast<void*>(kTimingState), nullptr, 4U);
  hooks.wait_42c4e0();
  hooks.retain_frame_41e5db();
  hooks.draw_tile_4036f9(
      static_cast<std::int32_t>(cell_x),
      static_cast<std::int32_t>(cell_y));
  hooks.draw_map_unit_43eb1f(
      static_cast<std::int32_t>(pixel_x),
      static_cast<std::int32_t>(pixel_y), selector);
  hooks.release_frame_41e5f6();
}

}  // namespace

ActionUnitPreviewSequenceDependencies&
action_unit_preview_sequence_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_preview_sequence_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall update_action_unit_preview_404186(
    void* receiver, void* unused_edx, std::uint32_t operation) noexcept {
  (void)unused_edx;
  auto& hooks = action_unit_preview_sequence_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  auto index = std::uint8_t{1};

  while (static_cast<std::uint8_t>(bytes[0x10U + index]) != 0xFFU) {
    store_u8(receiver, 1, bytes[0x10U + index]);
    const auto selector = static_cast<std::uint32_t>(load_u8(receiver, 1));
    hooks.preview_special_403d85(receiver, nullptr, index);

    const auto coordinates = hooks.record_coordinates_403360(
        unit_record(selector), nullptr);
    (void)hooks.copy_coordinates_4065a0(
        bytes + 0x425U, nullptr,
        reinterpret_cast<const std::uint8_t*>(coordinates));

    const auto camera_x = static_cast<std::int32_t>(
        hooks.camera_x_451a93(
            reinterpret_cast<const void*>(kCameraState), nullptr));
    const auto camera_y = static_cast<std::int32_t>(
        hooks.camera_y_451aa4(
            reinterpret_cast<const void*>(kCameraState), nullptr));
    const auto cell_x = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(load_u8(receiver, 0x425U))) -
        camera_x / 0x30;
    const auto cell_y = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(load_u8(receiver, 0x426U))) -
        camera_y / 0x30;
    const auto pixel_x = static_cast<std::uint32_t>(cell_x) * 0x30U;
    const auto pixel_y =
        static_cast<std::uint32_t>(cell_y) * 0x30U + 0x38U;

    if (operation == 0x11U) {
      run_preview(
          hooks, receiver, index, selector,
          static_cast<std::uint32_t>(cell_x),
          static_cast<std::uint32_t>(cell_y), pixel_x, pixel_y);
    } else if (operation == 0x19U) {
      run_availability(
          hooks, selector, static_cast<std::uint32_t>(cell_x),
          static_cast<std::uint32_t>(cell_y), pixel_x, pixel_y,
          load_u32(receiver,
                   0x84U + static_cast<std::size_t>(index) *
                       sizeof(std::uint32_t)));
    }

    ++index;
  }

  store_u8(receiver, 1, bytes[0x10U]);
}

}  // namespace caocao::native
