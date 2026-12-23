#include <caocao/native/sequence_effect_command.hpp>

#include <caocao/native/action_availability.hpp>
#include <caocao/native/action_image_refresh.hpp>
#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/dialog_surface_blits.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kEffectReceiver = 0x004B3C80U;
constexpr std::uintptr_t kEffectResourceContainer = 0x004AE4C8U;
constexpr std::uintptr_t kUnitResourceContainer = 0x004AAB80U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kAttackResourceName = 0x0048BBC0U;
constexpr std::uintptr_t kSpecialResourceName = 0x0048BBD0U;

void* __fastcall default_initialize_resource_state(
    void* state, void*) noexcept {
  return clear_first_u32_and_return(state);
}

std::uint8_t __fastcall default_action_icon(
    const std::uint32_t* record, void*,
    std::uint32_t ignored) noexcept {
  return record_action_icon(record, nullptr, ignored);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource(resource, path);
}

std::uint32_t __fastcall default_container(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return container_extent_pointer(
      container, offset, first_index, count);
}

std::uint32_t __cdecl default_decode_resource(
    void* resource, std::int32_t index,
    std::uint8_t* output) noexcept {
  return decompress_lzss_resource(resource, index, output);
}

std::uint32_t __fastcall default_close_resource(
    std::uint32_t* resource) noexcept {
  return close_owned_handle(resource);
}

void __cdecl default_reverse_rows(
    std::uint16_t width, std::int32_t rows,
    std::uintptr_t source, std::uintptr_t destination) noexcept {
  reverse_dialog_rows(width, rows, source, destination);
}

void __cdecl default_magnify(
    const std::uint8_t* pixels, std::uint8_t* output,
    std::uint32_t width, std::uint32_t height) noexcept {
  magnify_blend_palette_bitmap(pixels, output, width, height);
}

std::uint32_t __fastcall default_release_resource_state(
    std::uint32_t* state) noexcept {
  return release_owned_handle(state);
}

void __fastcall default_prepare_effect_targets(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  prepare_sequence_effect_targets(
      receiver, nullptr, first, second, value);
}

std::uint32_t __fastcall default_action_class(
    const void* object, void*) noexcept {
  return action_class_is_two_or_four(object, nullptr);
}

void __fastcall default_draw_bitmap(
    void* receiver, void*, const void* bitmap,
    std::uint32_t include_backdrop) noexcept {
  draw_dialog_bitmap(
      receiver, nullptr, bitmap, include_backdrop);
}

void __fastcall default_play_sound(
    void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(state), sound, restart);
}

void __cdecl default_copy_effect_bytes(
    void* destination, const void* source,
    std::uint32_t size) noexcept {
  (void)move_bytes_copy_bytes(destination, source, size);
}

void __cdecl default_add_effect_tint(
    std::uint8_t* pixels, std::int32_t width,
    std::int32_t height, std::uint32_t tint) noexcept {
  add_tint_palette_bitmap(
      pixels, width, height, static_cast<std::uint8_t>(tint));
}

void __fastcall default_blit_effect_bitmap(
    void* receiver, void*, std::int32_t x, std::int32_t y,
    std::uint32_t width, std::int32_t height,
    const std::uint8_t* pixels, void* bitmap) noexcept {
  blit_clamped_dialog_bitmap(
      receiver, nullptr, x, y, width, height, pixels, bitmap);
}

void __fastcall default_effect_deadline(
    void* deadline, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(
      deadline, nullptr, amount);
}

void __fastcall default_reset_effect_target(
    void* receiver, void*, void* target) noexcept {
  reset_sequence_effect_target(receiver, nullptr, target);
}

void __fastcall default_refresh_effect_image(
    void* object, void*, std::uint32_t requested_state) noexcept {
  refresh_action_image(object, nullptr, requested_state);
}

void __fastcall default_command_mode_zero(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  apply_sequence_effect_explosion_mode(
      receiver, nullptr, first, second, value, 0U);
}

void __fastcall default_command_mode_one(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  apply_sequence_effect_explosion_mode(
      receiver, nullptr, first, second, value, 1U);
}

void __fastcall default_clear_pair_mode(
    void* receiver, void*, void* first, void* second) noexcept {
  apply_sequence_effect_clear_mode_two(
      receiver, nullptr, first, second);
}

std::uint32_t __fastcall default_read_selector(
    void* command_stream, void* unused_edx,
    std::uint32_t selector) noexcept {
  return select_packed_value(
      command_stream, unused_edx, selector);
}

void __fastcall default_apply_command(
    void* receiver, void*, std::uint32_t side,
    std::uint32_t action, std::uint32_t value) noexcept {
  apply_sequence_effect_command(
      receiver, nullptr, side, static_cast<std::uint8_t>(action), value);
}

void __fastcall default_apply_clear_command(
    void* receiver, void*, std::uint32_t side,
    std::uint32_t action, std::uint32_t value) noexcept {
  apply_sequence_effect_clear_command(
      receiver, nullptr, side, static_cast<std::uint8_t>(action), value);
}

constexpr SequenceEffectCommandDependencies kDefaultDependencies = {
    &default_read_selector,
    &default_apply_command,
    &default_apply_clear_command,
};

SequenceEffectCommandDependencies dependencies = kDefaultDependencies;

constexpr SequenceEffectMutationDependencies kDefaultMutationDependencies = {
    &default_reset_effect_target,
    &default_command_mode_zero,
    &default_command_mode_one,
    &apply_sequence_effect_movement_mode_two,
    &apply_sequence_effect_movement_mode_three,
    &apply_sequence_effect_movement_mode_four,
    &apply_sequence_effect_clear_mode_zero,
    &apply_sequence_effect_clear_mode_one,
    &default_clear_pair_mode,
};

const SequenceEffectTargetResetDependencies
    kDefaultTargetResetDependencies = {
        &default_initialize_resource_state,
        &default_action_icon,
        &default_open_resource,
        &default_container,
        &default_decode_resource,
        &default_close_resource,
        &default_reverse_rows,
        &default_magnify,
        &default_release_resource_state,
        reinterpret_cast<void*>(kEffectResourceContainer),
        reinterpret_cast<const char*>(kAttackResourceName),
};

const SequenceEffectPlaybackDependencies kDefaultPlaybackDependencies = {
    &default_action_icon,
    &default_initialize_resource_state,
    &default_open_resource,
    &default_container,
    &default_decode_resource,
    &default_close_resource,
    &default_release_resource_state,
    &default_reverse_rows,
    &default_magnify,
    &default_prepare_effect_targets,
    &default_action_class,
    &retain_render_frame,
    &default_draw_bitmap,
    &default_play_sound,
    &default_copy_effect_bytes,
    &default_add_effect_tint,
    &default_blit_effect_bitmap,
    &release_render_frame,
    &default_effect_deadline,
    &wait_for_timing,
    &default_refresh_effect_image,
    reinterpret_cast<void*>(kEffectResourceContainer),
    reinterpret_cast<void*>(kUnitResourceContainer),
    reinterpret_cast<const char*>(kSpecialResourceName),
    reinterpret_cast<void*>(kTimingState),
    reinterpret_cast<void*>(kSoundState),
};

SequenceEffectMutationDependencies mutation_dependencies =
    kDefaultMutationDependencies;
SequenceEffectTargetResetDependencies target_reset_dependencies =
    kDefaultTargetResetDependencies;
SequenceEffectPlaybackDependencies playback_dependencies =
    kDefaultPlaybackDependencies;

struct EffectTargets {
  void* first;
  void* second;
};

EffectTargets effect_targets(void* receiver, std::uint32_t side) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  void* const base = bytes + 4;
  void* const opposite = bytes + 4 + 0x2CU;
  return side != 0U
      ? EffectTargets{opposite, base}
      : EffectTargets{base, opposite};
}

void* offset_pointer(const void* pointer, std::int32_t offset) noexcept {
  return reinterpret_cast<void*>(
      reinterpret_cast<std::uintptr_t>(pointer) +
      static_cast<std::uint32_t>(offset));
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(
      &value,
      static_cast<const std::uint8_t*>(object) + offset,
      sizeof(value));
  return value;
}

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::int32_t load_i32(const void* object, std::size_t offset) noexcept {
  std::int32_t value = 0;
  std::memcpy(
      &value,
      static_cast<const std::uint8_t*>(object) + offset,
      sizeof(value));
  return value;
}

void store_i32(void* object, std::size_t offset, std::int32_t value) noexcept {
  std::memcpy(
      static_cast<std::uint8_t*>(object) + offset,
      &value, sizeof(value));
}

const void* pointed_record(const void* target) noexcept {
  const auto address = load_u32(target, 4U);
  return reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(address));
}

template <typename Apply>
std::uint32_t dispatch_effect_command(
    void* command_stream, std::uint32_t action_selector,
    Apply&& apply) noexcept {
  auto& hooks = sequence_effect_command_dependencies();
  const auto side = hooks.read_selector(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(side) == 0x8000U) return 5U;

  const auto action =
      hooks.read_selector(command_stream, nullptr, action_selector);
  if (static_cast<std::uint16_t>(action) == 0x8000U) return 5U;

  const auto value = hooks.read_selector(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;

  apply(reinterpret_cast<void*>(kEffectReceiver), nullptr,
        static_cast<std::uint16_t>(side),
        static_cast<std::uint8_t>(action),
        static_cast<std::uint16_t>(value));
  return 1U;
}

}  // namespace

SequenceEffectCommandDependencies&
sequence_effect_command_dependencies() noexcept {
  return dependencies;
}

void reset_sequence_effect_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

SequenceEffectMutationDependencies&
sequence_effect_mutation_dependencies() noexcept {
  return mutation_dependencies;
}

void reset_sequence_effect_mutation_dependencies() noexcept {
  mutation_dependencies = kDefaultMutationDependencies;
}

SequenceEffectTargetResetDependencies&
sequence_effect_target_reset_dependencies() noexcept {
  return target_reset_dependencies;
}

void reset_sequence_effect_target_reset_dependencies() noexcept {
  target_reset_dependencies = kDefaultTargetResetDependencies;
}

SequenceEffectPlaybackDependencies&
sequence_effect_playback_dependencies() noexcept {
  return playback_dependencies;
}

void reset_sequence_effect_playback_dependencies() noexcept {
  playback_dependencies = kDefaultPlaybackDependencies;
}

void __fastcall prepare_sequence_effect_targets(
    void* receiver, void*, void* first,
    void* second, std::uint32_t value) noexcept {
  auto& hooks = sequence_effect_playback_dependencies();
  const auto first_y = load_i32(receiver, 0x80U);

  for (std::uint32_t side = 0U; side < 2U; ++side) {
    const auto class_result = hooks.action_class_is_two_or_four(
        pointed_record(first), nullptr);

    if (side == 0U) {
      if (class_result == 0U) {
        hooks.retain_frame();
        hooks.draw_bitmap(receiver, nullptr, second, 1U);
        const auto x = load_i32(first, 0x20U) - 0x10;
        const auto y = first_y - 0x10;
        if (value == 0U) {
          hooks.blit_bitmap(
              receiver, nullptr, x, y, 0x80U, 0x80,
              reinterpret_cast<const std::uint8_t*>(
                  static_cast<std::uintptr_t>(hooks.container(
                      hooks.effect_container, nullptr, 0U, 0U, 4U))),
              first);
          hooks.release_frame();
          hooks.set_deadline(hooks.deadline_object, nullptr, 2U);
          hooks.wait();
          continue;
        }

        hooks.play_sound(hooks.sound_state, nullptr, 0x21, 1);
        for (std::uint32_t frame = 0U; frame < 12U; ++frame) {
          hooks.copy_bytes(
              reinterpret_cast<void*>(static_cast<std::uintptr_t>(
                  hooks.container(
                      hooks.effect_container, nullptr, 0U, 0U, 4U))),
              reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
                  hooks.container(
                      hooks.effect_container, nullptr, 0x18000U, 0U, 4U))),
              0x4000U);
          hooks.add_tint(
              reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
                  hooks.container(
                      hooks.effect_container, nullptr, 0x18000U, 0U, 4U))),
              0x80, 0x80, frame);
          hooks.blit_bitmap(
              receiver, nullptr, x, y, 0x80U, 0x80,
              reinterpret_cast<const std::uint8_t*>(
                  static_cast<std::uintptr_t>(hooks.container(
                      hooks.effect_container, nullptr, 0x18000U, 0U, 4U))),
              first);
          hooks.release_frame();
          hooks.set_deadline(hooks.deadline_object, nullptr, 1U);
          hooks.wait();
        }
      } else {
        hooks.retain_frame();
        hooks.draw_bitmap(receiver, nullptr, second, 1U);
        hooks.blit_bitmap(
            receiver, nullptr, load_i32(first, 0x20U) - 0x10,
            first_y - 0x10, 0x80U, 0x80,
            reinterpret_cast<const std::uint8_t*>(
                static_cast<std::uintptr_t>(hooks.container(
                    hooks.effect_container, nullptr, 0U, 0U, 4U))),
            first);
        hooks.release_frame();
        hooks.play_sound(hooks.sound_state, nullptr, 0x25, 1);
        hooks.set_deadline(hooks.deadline_object, nullptr, 1U);
        hooks.wait();
      }
      continue;
    }

    if (class_result == 0U) {
      hooks.retain_frame();
      hooks.draw_bitmap(receiver, nullptr, second, 1U);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          first_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x4000U, 0U, 4U))),
          first);
      hooks.release_frame();
      hooks.set_deadline(hooks.deadline_object, nullptr, 1U);
      hooks.wait();
      continue;
    }

    hooks.retain_frame();
    hooks.draw_bitmap(receiver, nullptr, second, 1U);
    if (value == 0U) {
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          first_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x4000U, 0U, 4U))),
          first);
      hooks.release_frame();
      hooks.set_deadline(hooks.deadline_object, nullptr, 8U);
      hooks.wait();
      continue;
    }

    hooks.play_sound(hooks.sound_state, nullptr, 0x21, 1);
    for (std::uint32_t frame = 0U; frame < 12U; ++frame) {
      hooks.copy_bytes(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(
              hooks.container(
                  hooks.effect_container, nullptr, 0x4000U, 0U, 4U))),
          reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
              hooks.container(
                  hooks.effect_container, nullptr, 0x18000U, 0U, 4U))),
          0x4000U);
      hooks.add_tint(
          reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
              hooks.container(
                  hooks.effect_container, nullptr, 0x18000U, 0U, 4U))),
          0x80, 0x80, frame);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          first_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x18000U, 0U, 4U))),
          first);
      hooks.release_frame();
      hooks.set_deadline(hooks.deadline_object, nullptr, 1U);
      hooks.wait();
    }
  }
}

void __fastcall apply_sequence_effect_explosion_mode(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value, std::uint8_t mode) noexcept {
  auto& hooks = sequence_effect_playback_dependencies();
  const auto action_icon = hooks.action_icon(
      reinterpret_cast<const std::uint32_t*>(pointed_record(second)),
      nullptr, load_u8(second, 0x0DU));
  const std::int32_t vertical_offset =
      load_u8(first, 0x0EU) == 1U ? 0x20 : -0x20;

  LzssInputState resource{};
  (void)hooks.initialize_state(&resource, nullptr);
  (void)hooks.open_resource(&resource, nullptr, hooks.resource_name);
  (void)hooks.decode_resource(
      &resource, static_cast<std::int32_t>(action_icon & 0xFFU),
      reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
          hooks.container(
              hooks.effect_container, nullptr, 0x37800U, 0U, 4U))));
  (void)hooks.close_resource(reinterpret_cast<std::uint32_t*>(&resource));

  const auto prepared_second = hooks.container(
      hooks.effect_container, nullptr, 0x14000U, 0U, 4U);
  if (mode == 0U) {
    const auto source = hooks.container(
        hooks.effect_container, nullptr, 0x39300U, 0U, 4U);
    hooks.magnify(
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(source)),
        reinterpret_cast<std::uint8_t*>(
            static_cast<std::uintptr_t>(prepared_second)),
        0x30U, 0x30U);
  } else {
    auto source = hooks.container(
        hooks.effect_container, nullptr, 0x38A00U, 0U, 4U);
    const auto reversed = hooks.container(
        hooks.effect_container, nullptr, 0x43800U, 0U, 4U);
    if (load_u8(first, 0x0EU) != 1U) {
      hooks.reverse_rows(
          0x30U, 0x30, static_cast<std::uintptr_t>(source),
          static_cast<std::uintptr_t>(reversed));
      source = reversed;
    }
    hooks.magnify(
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(source)),
        reinterpret_cast<std::uint8_t*>(
            static_cast<std::uintptr_t>(prepared_second)),
        0x30U, 0x30U);
  }

  hooks.prepare_prelude(receiver, nullptr, first, second, value);
  const auto receiver_y = load_i32(receiver, 0x80U);
  for (std::uint32_t frame = 0U; frame < 6U; ++frame) {
    hooks.retain_frame();
    hooks.draw_bitmap(receiver, nullptr, nullptr, 1U);
    if (frame < 2U) {
      std::uint32_t second_pixels = prepared_second;
      if (mode == 0U) {
        hooks.play_sound(hooks.sound_state, nullptr, 0x24, 1);
        const auto source = hooks.container(
            hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
        hooks.copy_bytes(
            reinterpret_cast<void*>(static_cast<std::uintptr_t>(
                hooks.container(
                    hooks.effect_container, nullptr, 0x14000U, 0U, 4U))),
            reinterpret_cast<const void*>(
                static_cast<std::uintptr_t>(source)),
            0x4000U);
        hooks.add_tint(
            reinterpret_cast<std::uint8_t*>(
                static_cast<std::uintptr_t>(hooks.container(
                    hooks.effect_container, nullptr, 0x18000U, 0U, 4U))),
            0x60, 0x60, 0x0CU);
        second_pixels = hooks.container(
            hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
      } else {
        hooks.play_sound(hooks.sound_state, nullptr, 0x1F, 1);
        second_pixels = hooks.container(
            hooks.effect_container, nullptr, 0x14000U, 0U, 4U);
      }
      hooks.blit_bitmap(
          receiver, nullptr,
          load_i32(second, 0x20U) + vertical_offset,
          receiver_y, 0x60U, 0x60,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(second_pixels)),
          second);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(static_cast<std::uintptr_t>(
              hooks.container(
                  hooks.effect_container, nullptr,
                  (frame + 2U) * 0x4000U, 0U, 4U))),
          first);
    } else {
      const auto second_pixels = hooks.container(
          hooks.effect_container, nullptr, 0x14000U, 0U, 4U);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(second, 0x20U), receiver_y,
          0x60U, 0x60,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(second_pixels)),
          second);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(static_cast<std::uintptr_t>(
              hooks.container(
                  hooks.effect_container, nullptr, 0xC000U, 0U, 4U))),
          first);
    }
    hooks.release_frame();
    hooks.set_deadline(hooks.deadline_object, nullptr, 1U);
    hooks.wait();
  }
  (void)hooks.release_state(
      reinterpret_cast<std::uint32_t*>(&resource));
}

void __fastcall apply_sequence_effect_movement_mode_two(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  auto& hooks = sequence_effect_playback_dependencies();
  const auto action_icon = hooks.action_icon(
      reinterpret_cast<const std::uint32_t*>(pointed_record(second)),
      nullptr, load_u8(second, 0x0DU));
  const auto vertical_offset = load_u8(first, 0x0EU) == 1U
      ? 0x20 : -0x20;

  LzssInputState resource{};
  (void)hooks.initialize_state(&resource, nullptr);
  (void)hooks.open_resource(&resource, nullptr, hooks.resource_name);
  (void)hooks.decode_resource(
      &resource, static_cast<std::int32_t>(action_icon & 0xFFU),
      reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
          hooks.container(
              hooks.effect_container, nullptr, 0x37800U, 0U, 4U))));
  (void)hooks.close_resource(reinterpret_cast<std::uint32_t*>(&resource));

  const auto prepared_second = hooks.container(
      hooks.effect_container, nullptr, 0x14000U, 0U, 4U);
  auto source = hooks.container(
      hooks.effect_container, nullptr, 0x38A00U, 0U, 4U);
  const auto reversed = hooks.container(
      hooks.effect_container, nullptr, 0x43800U, 0U, 4U);
  if (load_u8(first, 0x0EU) != 1U) {
    hooks.reverse_rows(
        0x30U, 0x30, static_cast<std::uintptr_t>(source),
        static_cast<std::uintptr_t>(reversed));
    source = reversed;
  }
  hooks.magnify(
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(source)),
      reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
          prepared_second)),
      0x30U, 0x30U);

  hooks.prepare_prelude(receiver, nullptr, first, second, value);
  const auto receiver_y = load_i32(receiver, 0x80U);
  for (std::uint32_t frame = 0U; frame < 6U; ++frame) {
    if (frame == 0U || frame > 2U) {
      if (frame > 2U && frame < 5U) {
        store_i32(second, 0x20U,
                  load_i32(second, 0x20U) + vertical_offset / 2);
      }
    } else {
      store_i32(second, 0x20U,
                load_i32(second, 0x20U) + vertical_offset);
    }

    hooks.retain_frame();
    hooks.draw_bitmap(receiver, nullptr, nullptr, 1U);
    if (frame < 2U) {
      hooks.play_sound(hooks.sound_state, nullptr, 0x1FU, 1);
      const auto tinted = hooks.container(
          hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
      hooks.copy_bytes(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(
              hooks.container(
                  hooks.effect_container, nullptr, 0x14000U, 0U, 4U))),
          reinterpret_cast<const void*>(static_cast<std::uintptr_t>(tinted)),
          0x4000U);
      (void)hooks.container(
          hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
      hooks.add_tint(
          reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
              tinted)), 0x60, 0x60, 0x0CU);
      (void)hooks.container(
          hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(second, 0x20U), receiver_y,
          0x60U, 0x60,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(tinted)), second);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr,
                  (frame + 2U) * 0x4000U, 0U, 4U))), first);
    } else {
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(second, 0x20U), receiver_y,
          0x60U, 0x60,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x14000U, 0U, 4U))),
          second);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0xC000U, 0U, 4U))), first);
    }
    hooks.release_frame();
    hooks.set_deadline(hooks.deadline_object, nullptr, 1U);
    hooks.wait();
  }
  (void)hooks.release_state(
      reinterpret_cast<std::uint32_t*>(&resource));
}

void __fastcall apply_sequence_effect_movement_mode_three(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  auto& hooks = sequence_effect_playback_dependencies();
  (void)hooks.action_icon(
      reinterpret_cast<const std::uint32_t*>(pointed_record(second)),
      nullptr, load_u8(second, 0x0DU));
  const auto shift_first = load_u8(first, 0x0EU) == 1U
      ? 0x28 : -0x28;
  const auto shift_second = load_u8(first, 0x0EU) == 1U
      ? 0x10 : -0x10;

  LzssInputState resource{};
  (void)hooks.initialize_state(&resource, nullptr);
  const auto unit_offset = load_u8(second, 0x0DU) * 0x6300U;
  const auto first_source = hooks.container(
      hooks.unit_container, nullptr, unit_offset + 0x2400U, 0U, 4U);
  const auto first_destination = hooks.container(
      hooks.effect_container, nullptr, 0x10000U, 0U, 4U);
  hooks.magnify(
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(first_source)),
      reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(first_destination)),
      0x30U, 0x30U);
  const auto second_source = hooks.container(
      hooks.unit_container, nullptr, unit_offset + 0x2D00U, 0U, 4U);
  const auto second_destination = hooks.container(
      hooks.effect_container, nullptr, 0x14000U, 0U, 4U);
  hooks.magnify(
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(second_source)),
      reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(second_destination)),
      0x30U, 0x30U);

  hooks.prepare_prelude(receiver, nullptr, first, second, value);
  const auto receiver_y = load_i32(receiver, 0x80U);
  for (std::uint32_t frame = 0U; frame < 6U; ++frame) {
    hooks.retain_frame();
    hooks.draw_bitmap(receiver, nullptr, nullptr, 1U);
    if (frame < 2U) {
      hooks.play_sound(hooks.sound_state, nullptr, 7, 1);
      store_i32(second, 0x20U,
                load_i32(second, 0x20U) + shift_first);
      hooks.blit_bitmap(
          receiver, nullptr,
          load_i32(second, 0x20U) + shift_second, receiver_y,
          0x60U, 0x60,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x10000U, 0U, 4U))),
          second);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr,
                  (frame + 2U) * 0x4000U, 0U, 4U))), first);
    } else if (frame == 2U) {
      store_i32(second, 0x20U,
                load_i32(second, 0x20U) + shift_second);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(second, 0x20U), receiver_y,
          0x60U, 0x60,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x10000U, 0U, 4U))),
          second);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0xC000U, 0U, 4U))), first);
    } else {
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(second, 0x20U), receiver_y,
          0x60U, 0x60,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x14000U, 0U, 4U))),
          second);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0xC000U, 0U, 4U))), first);
    }
    hooks.release_frame();
    hooks.set_deadline(hooks.deadline_object, nullptr, 1U);
    hooks.wait();
  }
  (void)hooks.release_state(
      reinterpret_cast<std::uint32_t*>(&resource));
}

void __fastcall apply_sequence_effect_movement_mode_four(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  auto& hooks = sequence_effect_playback_dependencies();
  (void)hooks.action_icon(
      reinterpret_cast<const std::uint32_t*>(pointed_record(second)),
      nullptr, load_u8(second, 0x0DU));
  const auto final_shift = load_u8(first, 0x0EU) == 1U
      ? -0xC0 : 0xC0;

  LzssInputState resource{};
  (void)hooks.initialize_state(&resource, nullptr);
  const auto unit_offset = load_u8(second, 0x0DU) * 0x6300U + 0x4800U;
  const auto first_source = hooks.container(
      hooks.unit_container, nullptr, unit_offset, 0U, 4U);
  const auto first_destination = hooks.container(
      hooks.effect_container, nullptr, 0x10000U, 0U, 4U);
  hooks.magnify(
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(first_source)),
      reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(first_destination)),
      0x30U, 0x30U);
  if (load_u8(first, 0x0EU) == 1U) {
    static_cast<std::uint8_t*>(second)[0x0EU] = 1U;
    hooks.refresh_image(
        const_cast<void*>(pointed_record(second)), nullptr, 1U);
  } else {
    static_cast<std::uint8_t*>(second)[0x0EU] = 3U;
    hooks.refresh_image(
        const_cast<void*>(pointed_record(second)), nullptr, 0U);
  }
  const auto second_source = hooks.container(
      hooks.unit_container, nullptr, unit_offset, 0U, 4U);
  const auto second_destination = hooks.container(
      hooks.effect_container, nullptr, 0x14000U, 0U, 4U);
  hooks.magnify(
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(second_source)),
      reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(second_destination)),
      0x30U, 0x30U);

  hooks.prepare_prelude(receiver, nullptr, first, second, value);
  const auto receiver_y = load_i32(receiver, 0x80U);
  for (std::uint32_t frame = 0U; frame < 6U; ++frame) {
    hooks.retain_frame();
    hooks.draw_bitmap(receiver, nullptr, nullptr, 1U);
    if (frame < 2U) {
      hooks.play_sound(hooks.sound_state, nullptr, 7, 1);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr,
                  (frame + 2U) * 0x4000U, 0U, 4U))), first);
    } else if (frame < 5U) {
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0xC000U, 0U, 4U))), first);
    } else {
      store_i32(second, 0x20U,
                load_i32(second, 0x20U) + final_shift);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0xC000U, 0U, 4U))), first);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(second, 0x20U), receiver_y,
          0x60U, 0x60,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x14000U, 0U, 4U))),
          second);
    }
    hooks.release_frame();
    hooks.set_deadline(hooks.deadline_object, nullptr, 1U);
    hooks.wait();
  }
  (void)hooks.release_state(
      reinterpret_cast<std::uint32_t*>(&resource));
}

void __fastcall apply_sequence_effect_clear_mode_zero(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  auto& hooks = sequence_effect_playback_dependencies();
  const auto action_icon = hooks.action_icon(
      reinterpret_cast<const std::uint32_t*>(pointed_record(second)),
      nullptr, load_u8(second, 0x0DU));
  const auto displacement = load_u8(first, 0x0EU) == 1U
      ? 0x20 : -0x20;

  LzssInputState resource{};
  (void)hooks.initialize_state(&resource, nullptr);
  (void)hooks.open_resource(&resource, nullptr, hooks.resource_name);
  (void)hooks.decode_resource(
      &resource, static_cast<std::int32_t>(action_icon & 0xFFU),
      reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
          hooks.container(
              hooks.effect_container, nullptr, 0x37800U, 0U, 4U))));
  (void)hooks.close_resource(reinterpret_cast<std::uint32_t*>(&resource));

  const auto prepared = hooks.container(
      hooks.effect_container, nullptr, 0x10000U, 0U, 4U);
  auto source = hooks.container(
      hooks.effect_container, nullptr,
      value == 0U ? 0x39300U : 0x38A00U, 0U, 4U);
  if (value != 0U) {
    const auto reversed = hooks.container(
        hooks.effect_container, nullptr, 0x43800U, 0U, 4U);
    if (load_u8(first, 0x0EU) != 1U) {
      hooks.reverse_rows(
          0x30U, 0x30, static_cast<std::uintptr_t>(source),
          static_cast<std::uintptr_t>(reversed));
      source = reversed;
    }
  }
  hooks.magnify(
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(source)),
      reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(prepared)),
      0x30U, 0x30U);
  hooks.prepare_prelude(receiver, nullptr, first, second, 0U);

  const auto receiver_y = load_i32(receiver, 0x80U);
  for (std::uint32_t frame = 0U; frame < 6U; ++frame) {
    hooks.retain_frame();
    hooks.draw_bitmap(receiver, nullptr, nullptr, 1U);
    if (frame <= 1U) {
      if (frame == 0U) {
        store_i32(first, 0x20U, load_i32(first, 0x20U) + displacement);
        store_i32(second, 0x20U, load_i32(second, 0x20U) + displacement);
      }
      hooks.play_sound(
          hooks.sound_state, nullptr, value == 0U ? 0x24 : 0x1F, 1);
      const auto impact = hooks.container(
          hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
      const auto tinted_destination = hooks.container(
          hooks.effect_container, nullptr, 0x10000U, 0U, 4U);
      hooks.copy_bytes(
          reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(tinted_destination)),
          reinterpret_cast<const void*>(
              static_cast<std::uintptr_t>(impact)),
          0x4000U);
      (void)hooks.container(
          hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
      hooks.add_tint(
          reinterpret_cast<std::uint8_t*>(
              static_cast<std::uintptr_t>(impact)),
          0x60, 0x60, 0x0CU);
      (void)hooks.container(
          hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
      hooks.blit_bitmap(
          receiver, nullptr,
          load_i32(second, 0x20U) + displacement, receiver_y,
          0x60U, 0x60,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(impact)), second);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr,
                  (frame + 2U) * 0x4000U, 0U, 4U))),
          first);
    } else {
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(second, 0x20U), receiver_y,
          0x60U, 0x60,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x10000U, 0U, 4U))),
          second);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0xC000U, 0U, 4U))),
          first);
    }
    hooks.release_frame();
    hooks.set_deadline(hooks.deadline_object, nullptr, 1U);
    hooks.wait();
  }
  (void)hooks.release_state(
      reinterpret_cast<std::uint32_t*>(&resource));
}

void __fastcall apply_sequence_effect_clear_mode_one(
    void* receiver, void*, void* first, void* second,
    std::uint32_t value) noexcept {
  auto& hooks = sequence_effect_playback_dependencies();
  const auto action_icon = hooks.action_icon(
      reinterpret_cast<const std::uint32_t*>(pointed_record(second)),
      nullptr, load_u8(second, 0x0DU));
  const auto lateral_offset = load_u8(first, 0x0EU) == 1U
      ? 0x20 : -0x20;
  const auto displacement = load_u8(first, 0x0EU) == 1U
      ? 0x40 : -0x40;

  LzssInputState resource{};
  (void)hooks.initialize_state(&resource, nullptr);
  (void)hooks.open_resource(&resource, nullptr, hooks.resource_name);
  (void)hooks.decode_resource(
      &resource, static_cast<std::int32_t>(action_icon & 0xFFU),
      reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
          hooks.container(
              hooks.effect_container, nullptr, 0x37800U, 0U, 4U))));
  (void)hooks.close_resource(reinterpret_cast<std::uint32_t*>(&resource));

  const auto prepared = hooks.container(
      hooks.effect_container, nullptr, 0x10000U, 0U, 4U);
  auto source = hooks.container(
      hooks.effect_container, nullptr,
      value == 0U ? 0x39300U : 0x38A00U, 0U, 4U);
  if (value != 0U) {
    const auto reversed = hooks.container(
        hooks.effect_container, nullptr, 0x43800U, 0U, 4U);
    if (load_u8(first, 0x0EU) != 1U) {
      hooks.reverse_rows(
          0x30U, 0x30, static_cast<std::uintptr_t>(source),
          static_cast<std::uintptr_t>(reversed));
      source = reversed;
    }
  }
  hooks.magnify(
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(source)),
      reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(prepared)),
      0x30U, 0x30U);

  const auto receiver_y = load_i32(receiver, 0x80U);
  for (std::uint32_t frame = 0U; frame < 8U; ++frame) {
    hooks.retain_frame();
    hooks.draw_bitmap(receiver, nullptr, nullptr, 1U);
    if (frame == 0U) {
      hooks.draw_bitmap(receiver, nullptr, second, 0U);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0U, 0U, 4U))),
          first);
      hooks.blit_bitmap(
          receiver, nullptr,
          load_i32(first, 0x20U) - 0x10 + lateral_offset,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0U, 0U, 4U))),
          first);
      store_i32(first, 0x20U, load_i32(first, 0x20U) + displacement);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0U, 0U, 4U))),
          first);
    } else if (frame == 1U) {
      hooks.draw_bitmap(receiver, nullptr, second, 0U);
      hooks.blit_bitmap(
          receiver, nullptr,
          load_i32(first, 0x20U) - 0x10 - displacement,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0U, 0U, 4U))),
          first);
      hooks.blit_bitmap(
          receiver, nullptr,
          load_i32(first, 0x20U) - 0x10 - displacement + lateral_offset,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0U, 0U, 4U))),
          first);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x4000U, 0U, 4U))),
          first);
      hooks.blit_bitmap(
          receiver, nullptr,
          load_i32(first, 0x20U) - 0x10 + lateral_offset,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x4000U, 0U, 4U))),
          first);
      store_i32(first, 0x20U, load_i32(first, 0x20U) + displacement);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x4000U, 0U, 4U))),
          first);
    } else if (frame == 2U) {
      if (value == 0U) {
        hooks.play_sound(hooks.sound_state, nullptr, 0x24, 1);
        const auto impact = hooks.container(
            hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
        const auto tinted_destination = hooks.container(
            hooks.effect_container, nullptr, 0x10000U, 0U, 4U);
        hooks.copy_bytes(
            reinterpret_cast<void*>(
                static_cast<std::uintptr_t>(tinted_destination)),
            reinterpret_cast<const void*>(
                static_cast<std::uintptr_t>(impact)),
            0x4000U);
        (void)hooks.container(
            hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
        hooks.add_tint(
            reinterpret_cast<std::uint8_t*>(
                static_cast<std::uintptr_t>(impact)),
            0x60, 0x60, 0x0CU);
        (void)hooks.container(
            hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
        hooks.blit_bitmap(
            receiver, nullptr,
            load_i32(second, 0x20U) + lateral_offset, receiver_y,
            0x60U, 0x60,
            reinterpret_cast<const std::uint8_t*>(
                static_cast<std::uintptr_t>(impact)), second);
      } else {
        hooks.play_sound(hooks.sound_state, nullptr, 0x1F, 1);
        hooks.blit_bitmap(
            receiver, nullptr,
            load_i32(second, 0x20U) + lateral_offset, receiver_y,
            0x60U, 0x60,
            reinterpret_cast<const std::uint8_t*>(
                static_cast<std::uintptr_t>(hooks.container(
                    hooks.effect_container, nullptr, 0x10000U, 0U, 4U))),
            second);
      }
      hooks.blit_bitmap(
          receiver, nullptr,
          load_i32(first, 0x20U) - 0x10 - displacement * 2,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0U, 0U, 4U))),
          first);
      hooks.blit_bitmap(
          receiver, nullptr,
          load_i32(first, 0x20U) - 0x10 - displacement * 2 +
              lateral_offset,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0U, 0U, 4U))),
          first);
      hooks.blit_bitmap(
          receiver, nullptr,
          load_i32(first, 0x20U) - 0x10 - displacement,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x4000U, 0U, 4U))),
          first);
      hooks.blit_bitmap(
          receiver, nullptr,
          load_i32(first, 0x20U) - 0x10 - displacement +
              lateral_offset,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x4000U, 0U, 4U))),
          first);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x8000U, 0U, 4U))),
          first);
      hooks.blit_bitmap(
          receiver, nullptr,
          load_i32(first, 0x20U) - 0x10 + lateral_offset,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x8000U, 0U, 4U))),
          first);
      store_i32(first, 0x20U, load_i32(first, 0x20U) + displacement);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x8000U, 0U, 4U))),
          first);
    } else if (frame == 3U) {
      if (value == 0U) {
        const auto impact = hooks.container(
            hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
        const auto tinted_destination = hooks.container(
            hooks.effect_container, nullptr, 0x10000U, 0U, 4U);
        hooks.copy_bytes(
            reinterpret_cast<void*>(
                static_cast<std::uintptr_t>(tinted_destination)),
            reinterpret_cast<const void*>(
                static_cast<std::uintptr_t>(impact)),
            0x4000U);
        (void)hooks.container(
            hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
        hooks.add_tint(
            reinterpret_cast<std::uint8_t*>(
                static_cast<std::uintptr_t>(impact)),
            0x60, 0x60, 0x0CU);
        (void)hooks.container(
            hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
        hooks.blit_bitmap(
            receiver, nullptr,
            load_i32(second, 0x20U) + lateral_offset, receiver_y,
            0x60U, 0x60,
            reinterpret_cast<const std::uint8_t*>(
                static_cast<std::uintptr_t>(impact)), second);
      } else {
        hooks.blit_bitmap(
            receiver, nullptr,
            load_i32(second, 0x20U) + lateral_offset, receiver_y,
            0x60U, 0x60,
            reinterpret_cast<const std::uint8_t*>(
                static_cast<std::uintptr_t>(hooks.container(
                    hooks.effect_container, nullptr, 0x10000U, 0U, 4U))),
            second);
      }
      hooks.blit_bitmap(
          receiver, nullptr,
          load_i32(first, 0x20U) - 0x10 - displacement,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x8000U, 0U, 4U))),
          first);
      hooks.blit_bitmap(
          receiver, nullptr,
          load_i32(first, 0x20U) - 0x10 - displacement +
              lateral_offset,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x8000U, 0U, 4U))),
          first);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0xC000U, 0U, 4U))),
          first);
    } else {
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(second, 0x20U), receiver_y,
          0x60U, 0x60,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x10000U, 0U, 4U))),
          second);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U) - 0x10,
          receiver_y - 0x10, 0x80U, 0x80,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0xC000U, 0U, 4U))),
          first);
    }
    hooks.release_frame();
    hooks.set_deadline(hooks.deadline_object, nullptr, 1U);
    hooks.wait();
  }
  (void)hooks.release_state(
      reinterpret_cast<std::uint32_t*>(&resource));
}

void __fastcall apply_sequence_effect_clear_mode_two(
    void* receiver, void*, void* first, void* second) noexcept {
  auto& hooks = sequence_effect_playback_dependencies();
  const auto front = load_u8(first, 0x0EU) == 1U;
  const auto near_shift = front ? 0x18 : -0x18;
  const auto far_shift = front ? 0x30 : -0x30;

  const auto first_frames = hooks.container(
      hooks.effect_container, nullptr, 0U, 0U, 4U);
  const auto first_atlas = hooks.container(
      hooks.unit_container, nullptr,
      load_u8(first, 0x0DU) * 0x6300U + 0x2400U, 0U, 4U);
  for (std::uint32_t frame = 0U; frame < 2U; ++frame) {
    hooks.magnify(
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(
                first_atlas + frame * 0x900U)),
        reinterpret_cast<std::uint8_t*>(
            static_cast<std::uintptr_t>(
                first_frames + frame * 0x4000U)),
        0x30U, 0x30U);
  }
  const auto first_source = hooks.container(
      hooks.effect_container, nullptr, 0x14000U, 0U, 4U);
  const auto first_tinted = hooks.container(
      hooks.effect_container, nullptr, 0x4000U, 0U, 4U);
  hooks.copy_bytes(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(first_tinted)),
      reinterpret_cast<const void*>(static_cast<std::uintptr_t>(first_source)),
      0x4000U);
  (void)hooks.container(
      hooks.effect_container, nullptr, 0x14000U, 0U, 4U);
  hooks.add_tint(
      reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(first_source)),
      0x60, 0x60, 0x0CU);

  const auto second_frames = hooks.container(
      hooks.effect_container, nullptr, 0x8000U, 0U, 4U);
  const auto second_atlas = hooks.container(
      hooks.unit_container, nullptr,
      load_u8(second, 0x0DU) * 0x6300U + 0x2400U, 0U, 4U);
  for (std::uint32_t frame = 0U; frame < 2U; ++frame) {
    hooks.magnify(
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(
                second_atlas + frame * 0x900U)),
        reinterpret_cast<std::uint8_t*>(
            static_cast<std::uintptr_t>(
                second_frames + frame * 0x4000U)),
        0x30U, 0x30U);
  }
  const auto second_source = hooks.container(
      hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
  const auto second_tinted = hooks.container(
      hooks.effect_container, nullptr, 0xC000U, 0U, 4U);
  hooks.copy_bytes(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(second_tinted)),
      reinterpret_cast<const void*>(static_cast<std::uintptr_t>(second_source)),
      0x4000U);
  (void)hooks.container(
      hooks.effect_container, nullptr, 0x18000U, 0U, 4U);
  hooks.add_tint(
      reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(second_source)),
      0x60, 0x60, 0x0CU);

  const auto receiver_y = load_i32(receiver, 0x80U);
  for (std::uint32_t frame = 0U; frame < 8U; ++frame) {
    const auto shift = frame < 4U ? near_shift : far_shift;
    store_i32(first, 0x20U, load_i32(first, 0x20U) + shift);
    store_i32(second, 0x20U, load_i32(second, 0x20U) - shift);

    hooks.retain_frame();
    hooks.draw_bitmap(receiver, nullptr, nullptr, 1U);
    if (load_i32(first, 0x20U) == load_i32(second, 0x20U)) {
      hooks.play_sound(hooks.sound_state, nullptr, 0x1FU, 1);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U), receiver_y,
          0x60U, 0x60,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x14000U, 0U, 4U))),
          first);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(second, 0x20U), receiver_y,
          0x60U, 0x60,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr, 0x18000U, 0U, 4U))),
          second);
    } else {
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(first, 0x20U), receiver_y,
          0x60U, 0x60,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr,
                  (frame % 2U) * 0x4000U, 0U, 4U))), first);
      hooks.blit_bitmap(
          receiver, nullptr, load_i32(second, 0x20U), receiver_y,
          0x60U, 0x60,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(hooks.container(
                  hooks.effect_container, nullptr,
                  0x8000U + (frame % 2U) * 0x4000U, 0U, 4U))), second);
    }
    hooks.release_frame();
    hooks.set_deadline(hooks.deadline_object, nullptr, 1U);
    hooks.wait();
  }
  hooks.set_deadline(hooks.deadline_object, nullptr, 0x14U);
  hooks.wait();
}

void __fastcall reset_sequence_effect_target(
    void* unused_receiver, void*, void* target) noexcept {
  (void)unused_receiver;
  auto& hooks = sequence_effect_target_reset_dependencies();
  auto* const target_bytes = static_cast<std::uint8_t*>(target);

  const auto* const action_record_pointer =
      reinterpret_cast<const void* const*>(target_bytes + 4U);
  const auto* const action_record = reinterpret_cast<const std::uint32_t*>(
      *action_record_pointer);
  const auto action_icon = hooks.action_icon(
      action_record, nullptr, target_bytes[0x0DU]);

  LzssInputState resource{};
  (void)hooks.initialize_state(&resource, nullptr);
  (void)hooks.open_resource(
      &resource, nullptr, hooks.resource_name);
  auto* const decoded = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(hooks.container(
          hooks.resource_container, nullptr, 0x37800U, 0U, 4U)));
  (void)hooks.decode_resource(
      &resource, static_cast<std::int32_t>(action_icon), decoded);
  (void)hooks.close_resource(
      reinterpret_cast<std::uint32_t*>(&resource));

  const auto allocated = hooks.container(
      hooks.resource_container, nullptr, 0U, 0U, 4U);
  const auto source_frames = hooks.container(
      hooks.resource_container, nullptr, 0x3F800U, 0U, 4U);
  auto reversed_frame = hooks.container(
      hooks.resource_container, nullptr, 0x43800U, 0U, 4U);

  for (std::uint32_t frame = 0U; frame < 4U; ++frame) {
    const auto source = source_frames + frame * 0x1000U;
    if (target_bytes[0x0EU] == 1U) {
      hooks.reverse_rows(
          0x40U, 0x40, static_cast<std::uintptr_t>(source),
          static_cast<std::uintptr_t>(reversed_frame));
    } else {
      reversed_frame = source;
    }
    hooks.magnify(
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(reversed_frame)),
        reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
            allocated + frame * 0x4000U)),
        0x40U, 0x40U);
  }

  (void)hooks.release_state(
      reinterpret_cast<std::uint32_t*>(&resource));
}

void __fastcall apply_sequence_effect_command(
    void* receiver, void*, std::uint32_t side,
    std::uint8_t action, std::uint32_t value) noexcept {
  const auto targets = effect_targets(receiver, side);
  auto& hooks = sequence_effect_mutation_dependencies();
  hooks.reset_target(receiver, nullptr, targets.first);
  switch (action) {
    case 0U:
      hooks.command_mode_zero(
          receiver, nullptr, targets.first, targets.second, value);
      break;
    case 1U:
      hooks.command_mode_one(
          receiver, nullptr, targets.first, targets.second, value);
      break;
    case 2U:
      hooks.command_mode_two(
          receiver, nullptr, targets.first, targets.second, value);
      break;
    case 3U:
      hooks.command_mode_three(
          receiver, nullptr, targets.first, targets.second, value);
      break;
    case 4U:
      hooks.command_mode_four(
          receiver, nullptr, targets.first, targets.second, value);
      break;
    default:
      break;
  }
}

void __fastcall apply_sequence_effect_clear_command(
    void* receiver, void*, std::uint32_t side,
    std::uint8_t action, std::uint32_t value) noexcept {
  const auto targets = effect_targets(receiver, side);
  auto& hooks = sequence_effect_mutation_dependencies();
  switch (action) {
    case 0U:
      hooks.reset_target(receiver, nullptr, targets.first);
      hooks.clear_mode_zero(
          receiver, nullptr, targets.first, targets.second, value);
      break;
    case 1U:
      hooks.reset_target(receiver, nullptr, targets.first);
      hooks.clear_mode_one(
          receiver, nullptr, targets.first, targets.second, value);
      break;
    case 2U:
      hooks.clear_mode_two(
          receiver, nullptr, targets.first, targets.second);
      break;
    default:
      break;
  }
}

std::uint32_t __cdecl dispatch_sequence_effect_command(
    void* command_stream) noexcept {
  return dispatch_effect_command(
      command_stream, 0x4DU,
      sequence_effect_command_dependencies().apply_command);
}

std::uint32_t __cdecl dispatch_sequence_effect_clear_command(
    void* command_stream) noexcept {
  return dispatch_effect_command(
      command_stream, 0x4EU,
      sequence_effect_command_dependencies().apply_clear_command);
}

}  // namespace caocao::native
