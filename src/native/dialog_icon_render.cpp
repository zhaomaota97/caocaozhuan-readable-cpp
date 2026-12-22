#include <caocao/native/dialog_icon_render.hpp>

#include <caocao/native/action_image_refresh.hpp>
#include <caocao/native/action_range.hpp>
#include <caocao/native/action_tile_sound.hpp>
#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/cd_audio_state.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/dialog_surface_blits.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/runtime_primitives.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kUnitIconContainer = 0x004AAB80U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr std::uintptr_t kCdAudioBridgeState = 0x004B69B8U;
constexpr std::uint32_t kIconBufferSize = 0x4000U;
constexpr std::uint32_t kSecondIconBufferOffset = 0x4000U;
constexpr std::uint32_t kSourceIconExtent = 0x30U;
constexpr std::uint32_t kOutputIconExtent = 0x60U;
constexpr std::uint32_t kSourceFrameOffset = 0x900U;
constexpr std::uint32_t kLargeSourceExtent = 0x40U;
constexpr std::uint32_t kLargeOutputExtent = 0x80U;
constexpr std::uint32_t kLargeSourceFrameOffset = 0x1000U;
constexpr std::uint32_t kLargeOutputFrameOffset = 0x4000U;
constexpr const char kUnitSpecialPath[] = "UNIT_SPC.E5";
constexpr const char kUnitAttackPath[] = "UNIT_ATK.E5";

std::uintptr_t __fastcall default_lookup_container(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer_47fa40(
      container, offset, first_index, count));
}

void* __cdecl default_clear_buffer(
    void* destination, std::int32_t value, std::uint32_t bytes) noexcept {
  return native_memset_480b30(destination, value, bytes);
}

void __cdecl default_magnify_bitmap(
    const std::uint8_t* pixels, std::uint8_t* output, std::uint32_t width,
    std::uint32_t height) noexcept {
  magnify_blend_palette_bitmap_430a76(pixels, output, width, height);
}

void __fastcall default_play_sound(
    void* sound_state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept {
  (void)unused_edx;
  play_sound_reset_47467a(
      static_cast<DirectSoundState*>(sound_state), sound, restart);
}

std::uint8_t __fastcall default_linked_record_icon(
    const void* record, void* unused_edx, std::uint32_t ignored) noexcept {
  return record_action_icon_43fc48(
      static_cast<const std::uint32_t*>(record), unused_edx, ignored);
}

void* __fastcall default_reset_resource(
    void* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  return clear_first_u32_and_return_4032b0(resource);
}

bool __fastcall default_open_resource(
    void* resource, void* unused_edx, const char* path) noexcept {
  (void)unused_edx;
  return read_lzss_resource_41fb35(resource, path);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void* unused_edx, std::int32_t index,
    void* output) noexcept {
  (void)unused_edx;
  return decompress_lzss_resource_41fc89(
      resource, index, static_cast<std::uint8_t*>(output));
}

std::uint32_t __fastcall default_close_resource(
    void* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  return close_owned_handle_4192c5(static_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_destroy_resource(
    void* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  return destroy_action_record_4032d0(
      static_cast<std::uint32_t*>(resource));
}

void __cdecl default_reverse_rows(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept {
  reverse_dialog_rows_41ee53(width, rows, source, destination);
}

std::uint32_t __fastcall default_select_track(
    void* bridge_state, void* unused_edx, std::uint32_t track) noexcept {
  (void)unused_edx;
  select_cd_track_4745b1(bridge_state, nullptr, track, 1U);
  return 0U;
}

constexpr DialogIconRenderDependencies kDefaultDependencies = {
    &default_lookup_container,
    &default_clear_buffer,
    &default_magnify_bitmap,
    &default_play_sound,
    &retain_render_frame_41e5db,
    &release_render_frame_41e5f6,
    &draw_dialog_bitmap,
    &blit_clamped_dialog_bitmap,
};

DialogIconRenderDependencies dependencies = kDefaultDependencies;

void __fastcall forward_guarded_special_icon(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept {
  using RawEntry = void(__fastcall*)(void*, void*, void*, const void*);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x00443DFFU))(
      receiver, unused_edx, state_record, overlay_bitmap);
}

void __fastcall forward_reversed_special_icon(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept {
  using RawEntry = void(__fastcall*)(void*, void*, void*, const void*);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x00443F51U))(
      receiver, unused_edx, state_record, overlay_bitmap);
}

constexpr DialogIconActionDependencies kDefaultActionDependencies = {
    &default_lookup_container,
    &default_magnify_bitmap,
    &default_play_sound,
    &retain_render_frame_41e5db,
    &release_render_frame_41e5f6,
    &draw_dialog_bitmap,
    &blit_clamped_dialog_bitmap,
    &refresh_action_image_43fd34,
    &set_timing_deadline_403340,
    &wait_for_timing_42c4e0,
    &action_class_43b470,
    &play_action_sound_43f4d3,
    &default_linked_record_icon,
    &default_reset_resource,
    &default_open_resource,
    &default_decode_resource,
    &default_close_resource,
    &default_destroy_resource,
    &default_reverse_rows,
    &default_select_track,
    kUnitSpecialPath,
    kUnitAttackPath,
    {{
        &draw_dialog_icon_variant_zero,
        &toggle_dialog_icon_state_record,
        &animate_dialog_icon_action_long_step,
        &animate_dialog_icon_action_short_step,
        &animate_dialog_icon_short_step,
        &draw_loaded_unit_special_icon,
        &draw_reversed_loaded_unit_special_icon,
        &draw_overlay_loaded_unit_special_icon,
        &draw_large_unit_attack_icon,
        &animate_unit_attack_frames,
        &animate_repeated_unit_attack_sequence,
        &draw_dialog_icon_variant_eleven,
        &animate_alternating_dialog_icon,
        &draw_empty_dialog_icon,
        &animate_detailed_unit_special_attack_sequence,
        &animate_mixed_unit_icon_sequence,
    }},
};

DialogIconActionDependencies action_dependencies =
    kDefaultActionDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  return *reinterpret_cast<const std::uint32_t*>(
      static_cast<const std::uint8_t*>(object) + offset);
}

std::uint8_t* lookup_image(
    DialogIconRenderDependencies& hooks, std::uint32_t offset) noexcept {
  return reinterpret_cast<std::uint8_t*>(hooks.lookup_container(
      reinterpret_cast<void*>(kImageContainer), nullptr, offset, 0U, 4U));
}

std::uint8_t* lookup_image(
    DialogIconActionDependencies& hooks, std::uint32_t offset) noexcept {
  return reinterpret_cast<std::uint8_t*>(hooks.lookup_container(
      reinterpret_cast<void*>(kImageContainer), nullptr, offset, 0U, 4U));
}

std::uint8_t* lookup_unit_icon(
    DialogIconActionDependencies& hooks, std::uint32_t offset) noexcept {
  return reinterpret_cast<std::uint8_t*>(hooks.lookup_container(
      reinterpret_cast<void*>(kUnitIconContainer), nullptr, offset, 0U, 4U));
}

void draw_icon_buffer(
    DialogIconRenderDependencies& hooks, void* receiver,
    void* bitmap_header, const void* overlay_bitmap,
    std::uint8_t* icon_buffer) noexcept {
  hooks.retain_frame();
  hooks.draw_bitmap(receiver, nullptr, overlay_bitmap, 1U);
  hooks.blit_bitmap(
      receiver, nullptr,
      static_cast<std::int32_t>(load_u32(bitmap_header, 0x20U)),
      static_cast<std::int32_t>(load_u32(receiver, 0x80U)),
      kOutputIconExtent, static_cast<std::int32_t>(kOutputIconExtent),
      icon_buffer, bitmap_header);
  hooks.release_frame();
}

void draw_unit_icon(
    DialogIconRenderDependencies& hooks, void* receiver,
    void* bitmap_header, const void* overlay_bitmap,
    std::uint32_t source_base) noexcept {
  auto* const icon_buffer = lookup_image(hooks, 0U);
  const auto unit_icon = static_cast<const std::uint8_t*>(bitmap_header)[0x0DU];
  const auto source_offset =
      source_base + static_cast<std::uint32_t>(unit_icon) * 0x6300U;
  const auto* const source = reinterpret_cast<const std::uint8_t*>(
      hooks.lookup_container(reinterpret_cast<void*>(kUnitIconContainer),
                             nullptr, source_offset, 0U, 4U));
  hooks.magnify_bitmap(source, icon_buffer, kSourceIconExtent,
                       kSourceIconExtent);
  hooks.play_sound(reinterpret_cast<void*>(kSoundState), nullptr, 8, 1);
  draw_icon_buffer(hooks, receiver, bitmap_header, overlay_bitmap, icon_buffer);
}

void draw_action_icon_buffer(
    DialogIconActionDependencies& hooks, void* receiver, void* state_record,
    const void* overlay_bitmap, const std::uint8_t* icon_buffer) noexcept {
  hooks.retain_frame();
  hooks.draw_bitmap(receiver, nullptr, overlay_bitmap, 1U);
  hooks.blit_bitmap(
      receiver, nullptr,
      static_cast<std::int32_t>(load_u32(state_record, 0x20U)),
      static_cast<std::int32_t>(load_u32(receiver, 0x80U)),
      kOutputIconExtent, static_cast<std::int32_t>(kOutputIconExtent),
      icon_buffer, state_record);
  hooks.release_frame();
}

void draw_large_action_icon_buffer(
    DialogIconActionDependencies& hooks, void* receiver, void* state_record,
    const void* overlay_bitmap, const std::uint8_t* icon_buffer) noexcept {
  hooks.retain_frame();
  hooks.draw_bitmap(receiver, nullptr, overlay_bitmap, 1U);
  hooks.blit_bitmap(
      receiver, nullptr,
      static_cast<std::int32_t>(load_u32(state_record, 0x20U) - 0x10U),
      static_cast<std::int32_t>(load_u32(receiver, 0x80U) - 0x10U),
      kLargeOutputExtent, static_cast<std::int32_t>(kLargeOutputExtent),
      icon_buffer, state_record);
  hooks.release_frame();
}

struct MagnifiedIconFrames {
  std::uint8_t* image_buffer;
};

MagnifiedIconFrames magnify_two_unit_frames(
    DialogIconActionDependencies& hooks, const void* state_record,
    std::uint32_t source_base) noexcept {
  auto* const image_buffer = lookup_image(hooks, 0U);
  const auto unit_icon =
      static_cast<const std::uint8_t*>(state_record)[0x0DU];
  auto* const source = lookup_unit_icon(
      hooks, source_base + static_cast<std::uint32_t>(unit_icon) * 0x6300U);
  for (std::uint32_t frame = 0U; frame < 2U; ++frame) {
    hooks.magnify_bitmap(
        source + frame * kSourceFrameOffset,
        image_buffer + frame * kSecondIconBufferOffset,
        kSourceIconExtent, kSourceIconExtent);
  }
  return {image_buffer};
}

void draw_two_frame_icon(
    DialogIconActionDependencies& hooks, void* receiver,
    const void* state_record, const void* overlay_bitmap,
    const MagnifiedIconFrames& frames, std::uint32_t frame) noexcept {
  draw_action_icon_buffer(
      hooks, receiver, const_cast<void*>(state_record), overlay_bitmap,
      frames.image_buffer + (frame & 1U) * kSecondIconBufferOffset);
}

void set_state_x_delta(void* state_record, std::int32_t delta) noexcept {
  const auto current = load_u32(state_record, 0x20U);
  *reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(state_record) + 0x20U) =
      current + static_cast<std::uint32_t>(delta);
}

void wait_ticks(
    DialogIconActionDependencies& hooks, std::uint32_t amount) noexcept {
  hooks.set_deadline(reinterpret_cast<void*>(kTimingState), nullptr, amount);
  hooks.wait_for_deadline();
}

}  // namespace

DialogIconRenderDependencies& dialog_icon_render_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_icon_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

DialogIconActionDependencies& dialog_icon_action_dependencies() noexcept {
  return action_dependencies;
}

void reset_dialog_icon_action_dependencies() noexcept {
  action_dependencies = kDefaultActionDependencies;
}

void __fastcall draw_empty_dialog_icon(
    void* receiver, void* unused_edx, void* bitmap_header,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_icon_render_dependencies();
  auto* const icon_buffer = lookup_image(hooks, 0U);
  (void)hooks.clear_buffer(icon_buffer, 0, kIconBufferSize);
  draw_icon_buffer(hooks, receiver, bitmap_header, overlay_bitmap, icon_buffer);
}

void __fastcall draw_dialog_icon_variant_zero(
    void* receiver, void* unused_edx, void* bitmap_header,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  draw_unit_icon(dialog_icon_render_dependencies(), receiver, bitmap_header,
                 overlay_bitmap, 0x4800U);
}

void __fastcall draw_dialog_icon_variant_eleven(
    void* receiver, void* unused_edx, void* bitmap_header,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  draw_unit_icon(dialog_icon_render_dependencies(), receiver, bitmap_header,
                 overlay_bitmap, 0x5100U);
}

void __fastcall toggle_dialog_icon_state_record(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_icon_action_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(state_record);
  const auto linked_record = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(load_u32(state_record, 4U)));
  if (bytes[0x0EU] == 1U) {
    bytes[0x0EU] = 3U;
    hooks.refresh_action_image(linked_record, nullptr, 0U);
  } else {
    bytes[0x0EU] = 1U;
    hooks.refresh_action_image(linked_record, nullptr, 1U);
  }

  auto* const image_buffer = lookup_image(hooks, 0U);
  const auto unit_icon = bytes[0x0DU];
  auto* const source = lookup_unit_icon(
      hooks, 0x4800U + static_cast<std::uint32_t>(unit_icon) * 0x6300U);
  hooks.magnify_bitmap(source, image_buffer, kSourceIconExtent,
                       kSourceIconExtent);
  hooks.play_sound(reinterpret_cast<void*>(kSoundState), nullptr, 6, 1);
  draw_action_icon_buffer(
      hooks, receiver, state_record, overlay_bitmap, image_buffer);
}

void __fastcall animate_alternating_dialog_icon(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_icon_action_dependencies();
  const auto frames = magnify_two_unit_frames(hooks, state_record, 0x5100U);
  hooks.play_sound(reinterpret_cast<void*>(kSoundState), nullptr, 8, 1);
  for (std::uint32_t frame = 0U; frame < 6U; ++frame) {
    draw_two_frame_icon(
        hooks, receiver, state_record, overlay_bitmap, frames, frame);
    wait_ticks(hooks, 8U);
  }
}

void __fastcall animate_dialog_icon_short_step(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_icon_action_dependencies();
  const auto frames = magnify_two_unit_frames(hooks, state_record, 0x2400U);
  hooks.play_sound(reinterpret_cast<void*>(kSoundState), nullptr, 6, 1);
  const auto step = static_cast<const std::uint8_t*>(state_record)[0x0EU] == 1U
                        ? -8
                        : 8;
  for (std::uint32_t frame = 0U; frame < 4U; ++frame) {
    set_state_x_delta(state_record, step);
    draw_two_frame_icon(
        hooks, receiver, state_record, overlay_bitmap, frames, frame >> 1U);
    wait_ticks(hooks, 1U);
  }
}

void __fastcall animate_dialog_icon_action_short_step(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_icon_action_dependencies();
  const auto frames = magnify_two_unit_frames(hooks, state_record, 0x2400U);
  const auto linked_record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(load_u32(state_record, 4U)));
  hooks.play_action_sound(hooks.action_class(linked_record, nullptr));

  const auto step = static_cast<const std::uint8_t*>(state_record)[0x0EU] == 1U
                        ? 8
                        : -8;
  for (std::uint32_t frame = 0U; frame < 4U; ++frame) {
    set_state_x_delta(state_record, step);
    draw_two_frame_icon(
        hooks, receiver, state_record, overlay_bitmap, frames, frame >> 1U);
    wait_ticks(hooks, 1U);
  }
}

void __fastcall animate_dialog_icon_action_long_step(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_icon_action_dependencies();
  const auto frames = magnify_two_unit_frames(hooks, state_record, 0x2400U);
  const auto linked_record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(load_u32(state_record, 4U)));
  for (std::uint32_t frame = 0U; frame < 4U; ++frame) {
    hooks.play_action_sound(hooks.action_class(linked_record, nullptr));
    const auto step =
        static_cast<const std::uint8_t*>(state_record)[0x0EU] == 1U
            ? 0x18
            : -0x18;
    set_state_x_delta(state_record, step);
    draw_two_frame_icon(
        hooks, receiver, state_record, overlay_bitmap, frames, frame >> 1U);
    wait_ticks(hooks, 1U);
  }
}

void __fastcall draw_loaded_unit_special_icon(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_icon_action_dependencies();
  std::array<std::uint32_t, 65> resource{};
  (void)hooks.reset_resource(resource.data(), nullptr);
  const auto linked_record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(load_u32(state_record, 4U)));
  const auto icon = hooks.linked_record_icon(
      linked_record, nullptr, static_cast<const std::uint8_t*>(
          state_record)[0x0DU]);
  (void)hooks.open_resource(resource.data(), nullptr, hooks.unit_special_path);
  (void)hooks.decode_resource(
      resource.data(), nullptr, icon,
      lookup_image(hooks, 0x37800U));
  (void)hooks.close_resource(resource.data(), nullptr);

  auto* const image_buffer = lookup_image(hooks, 0U);
  const auto* const source = lookup_image(hooks, 0x39C00U);
  hooks.magnify_bitmap(source, image_buffer, kSourceIconExtent,
                       kSourceIconExtent);
  hooks.play_sound(reinterpret_cast<void*>(kSoundState), nullptr, 8, 1);
  draw_action_icon_buffer(
      hooks, receiver, state_record, overlay_bitmap, image_buffer);
  (void)hooks.destroy_resource(resource.data(), nullptr);
}

void __fastcall draw_reversed_loaded_unit_special_icon(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_icon_action_dependencies();
  std::array<std::uint32_t, 65> resource{};
  (void)hooks.reset_resource(resource.data(), nullptr);
  const auto linked_record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(load_u32(state_record, 4U)));
  const auto icon = hooks.linked_record_icon(
      linked_record, nullptr, static_cast<const std::uint8_t*>(
          state_record)[0x0DU]);
  (void)hooks.open_resource(resource.data(), nullptr, hooks.unit_special_path);
  (void)hooks.decode_resource(
      resource.data(), nullptr, icon,
      lookup_image(hooks, 0x37800U));
  (void)hooks.close_resource(resource.data(), nullptr);

  auto* const image_buffer = lookup_image(hooks, 0U);
  const auto* source = lookup_image(hooks, 0x38A00U);
  auto* const reversed = lookup_image(hooks, 0x43800U);
  if (static_cast<const std::uint8_t*>(state_record)[0x0EU] == 1U) {
    hooks.reverse_rows(
        static_cast<std::uint16_t>(kSourceIconExtent),
        static_cast<std::int32_t>(kSourceIconExtent),
        reinterpret_cast<std::uintptr_t>(source),
        reinterpret_cast<std::uintptr_t>(reversed));
    source = reversed;
  }
  hooks.magnify_bitmap(source, image_buffer, kSourceIconExtent,
                       kSourceIconExtent);
  hooks.play_sound(reinterpret_cast<void*>(kSoundState), nullptr, 8, 1);
  draw_action_icon_buffer(
      hooks, receiver, state_record, overlay_bitmap, image_buffer);
  (void)hooks.destroy_resource(resource.data(), nullptr);
}

void __fastcall draw_overlay_loaded_unit_special_icon(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_icon_action_dependencies();
  std::array<std::uint32_t, 65> resource{};
  (void)hooks.reset_resource(resource.data(), nullptr);
  const auto linked_record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(load_u32(state_record, 4U)));
  const auto icon = hooks.linked_record_icon(
      linked_record, nullptr, static_cast<const std::uint8_t*>(
          state_record)[0x0DU]);
  (void)hooks.open_resource(resource.data(), nullptr, hooks.unit_special_path);
  (void)hooks.decode_resource(
      resource.data(), nullptr, icon,
      lookup_image(hooks, 0x37800U));
  (void)hooks.close_resource(resource.data(), nullptr);

  auto* const image_buffer = lookup_image(hooks, 0U);
  const auto* const source = lookup_image(hooks, 0x39300U);
  hooks.magnify_bitmap(source, image_buffer, kSourceIconExtent,
                       kSourceIconExtent);
  hooks.play_sound(reinterpret_cast<void*>(kSoundState), nullptr, 8, 1);
  draw_action_icon_buffer(
      hooks, receiver, state_record, overlay_bitmap, image_buffer);
  (void)hooks.destroy_resource(resource.data(), nullptr);
}

void __fastcall draw_large_unit_attack_icon(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_icon_action_dependencies();
  std::array<std::uint32_t, 65> resource{};
  (void)hooks.reset_resource(resource.data(), nullptr);
  const auto linked_record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(load_u32(state_record, 4U)));
  const auto icon = hooks.linked_record_icon(
      linked_record, nullptr, static_cast<const std::uint8_t*>(
          state_record)[0x0DU]);
  (void)hooks.open_resource(resource.data(), nullptr, hooks.unit_attack_path);
  (void)hooks.decode_resource(
      resource.data(), nullptr, icon, lookup_image(hooks, 0x37800U));
  (void)hooks.close_resource(resource.data(), nullptr);

  auto* const image_buffer = lookup_image(hooks, 0U);
  const auto* source = lookup_image(hooks, 0x3F800U);
  auto* const reversed = lookup_image(hooks, 0x43800U);
  if (static_cast<const std::uint8_t*>(state_record)[0x0EU] == 1U) {
    hooks.reverse_rows(
        static_cast<std::uint16_t>(kLargeSourceExtent),
        static_cast<std::int32_t>(kLargeSourceExtent),
        reinterpret_cast<std::uintptr_t>(source),
        reinterpret_cast<std::uintptr_t>(reversed));
    source = reversed;
  }
  hooks.magnify_bitmap(
      source, image_buffer, kLargeSourceExtent, kLargeSourceExtent);
  hooks.play_sound(reinterpret_cast<void*>(kSoundState), nullptr, 8, 1);
  draw_large_action_icon_buffer(
      hooks, receiver, state_record, overlay_bitmap, image_buffer);
  (void)hooks.destroy_resource(resource.data(), nullptr);
}

void __fastcall animate_unit_attack_frames(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_icon_action_dependencies();
  std::array<std::uint32_t, 65> resource{};
  (void)hooks.reset_resource(resource.data(), nullptr);
  const auto linked_record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(load_u32(state_record, 4U)));
  const auto icon = hooks.linked_record_icon(
      linked_record, nullptr, static_cast<const std::uint8_t*>(
          state_record)[0x0DU]);
  (void)hooks.open_resource(resource.data(), nullptr, hooks.unit_attack_path);
  (void)hooks.decode_resource(
      resource.data(), nullptr, icon, lookup_image(hooks, 0x37800U));
  (void)hooks.close_resource(resource.data(), nullptr);

  auto* const image_buffer = lookup_image(hooks, 0U);
  auto* const source = lookup_image(hooks, 0x3F800U);
  auto* const reversed = lookup_image(hooks, 0x43800U);
  for (std::uint32_t frame = 0U; frame < 4U; ++frame) {
    const auto* frame_source = source + frame * kLargeSourceFrameOffset;
    if (static_cast<const std::uint8_t*>(state_record)[0x0EU] == 1U) {
      hooks.reverse_rows(
          static_cast<std::uint16_t>(kLargeSourceExtent),
          static_cast<std::int32_t>(kLargeSourceExtent),
          reinterpret_cast<std::uintptr_t>(frame_source),
          reinterpret_cast<std::uintptr_t>(reversed));
      frame_source = reversed;
    }
    hooks.magnify_bitmap(
        frame_source, image_buffer + frame * kLargeOutputFrameOffset,
        kLargeSourceExtent, kLargeSourceExtent);
  }

  hooks.play_sound(reinterpret_cast<void*>(kSoundState), nullptr, 7, 1);
  for (std::uint32_t frame = 0U; frame < 4U; ++frame) {
    draw_large_action_icon_buffer(
        hooks, receiver, state_record, overlay_bitmap,
        image_buffer + frame * kLargeOutputFrameOffset);
    wait_ticks(hooks, 1U);
  }
  (void)hooks.destroy_resource(resource.data(), nullptr);
}

void __fastcall animate_repeated_unit_attack_sequence(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_icon_action_dependencies();
  std::array<std::uint32_t, 65> resource{};
  (void)hooks.reset_resource(resource.data(), nullptr);
  const auto linked_record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(load_u32(state_record, 4U)));
  const auto icon = hooks.linked_record_icon(
      linked_record, nullptr, static_cast<const std::uint8_t*>(
          state_record)[0x0DU]);
  (void)hooks.open_resource(resource.data(), nullptr, hooks.unit_attack_path);
  (void)hooks.decode_resource(
      resource.data(), nullptr, icon, lookup_image(hooks, 0x37800U));
  (void)hooks.close_resource(resource.data(), nullptr);

  auto* const image_buffer = lookup_image(hooks, 0U);
  auto* const source = lookup_image(hooks, 0x3F800U);
  auto* const reversed = lookup_image(hooks, 0x43800U);
  for (std::uint32_t frame = 0U; frame < 4U; ++frame) {
    const auto* frame_source = source + frame * kLargeSourceFrameOffset;
    if (static_cast<const std::uint8_t*>(state_record)[0x0EU] == 1U) {
      hooks.reverse_rows(
          static_cast<std::uint16_t>(kLargeSourceExtent),
          static_cast<std::int32_t>(kLargeSourceExtent),
          reinterpret_cast<std::uintptr_t>(frame_source),
          reinterpret_cast<std::uintptr_t>(reversed));
      frame_source = reversed;
    }
    hooks.magnify_bitmap(
        frame_source, image_buffer + frame * kLargeOutputFrameOffset,
        kLargeSourceExtent, kLargeSourceExtent);
  }

  for (std::uint32_t repeat = 0U; repeat < 2U; ++repeat) {
    hooks.play_sound(reinterpret_cast<void*>(kSoundState), nullptr, 7, 1);
    for (std::uint32_t frame = 0U; frame < 4U; ++frame) {
      draw_large_action_icon_buffer(
          hooks, receiver, state_record, overlay_bitmap,
          image_buffer + frame * kLargeOutputFrameOffset);
      wait_ticks(hooks, 2U);
    }
  }
  (void)hooks.destroy_resource(resource.data(), nullptr);
}

void __fastcall animate_detailed_unit_special_attack_sequence(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_icon_action_dependencies();
  std::array<std::uint32_t, 65> resource{};
  (void)hooks.reset_resource(resource.data(), nullptr);
  const auto linked_record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(load_u32(state_record, 4U)));
  const auto icon = hooks.linked_record_icon(
      linked_record, nullptr, static_cast<const std::uint8_t*>(
          state_record)[0x0DU]);
  (void)hooks.open_resource(resource.data(), nullptr, hooks.unit_special_path);
  (void)hooks.decode_resource(
      resource.data(), nullptr, icon, lookup_image(hooks, 0x37800U));
  (void)hooks.close_resource(resource.data(), nullptr);

  auto* const image_buffer = lookup_image(hooks, 0U);
  auto* const special_image = lookup_image(hooks, 0x37800U);
  auto* const reversed = lookup_image(hooks, 0x43800U);
  (void)hooks.select_track(
      reinterpret_cast<void*>(kCdAudioBridgeState), nullptr, 0x15U);

  for (std::uint32_t frame = 0U; frame < 4U; ++frame) {
    const auto* source = special_image;
    if (frame == 1U) {
      source = special_image + 0x1200U;
    } else if (frame == 2U) {
      source = special_image + 0x900U;
    } else if (frame == 3U) {
      hooks.reverse_rows(
          static_cast<std::uint16_t>(kSourceIconExtent),
          static_cast<std::int32_t>(kSourceIconExtent),
          reinterpret_cast<std::uintptr_t>(special_image + 0x1200U),
          reinterpret_cast<std::uintptr_t>(reversed));
      source = reversed;
    }
    hooks.magnify_bitmap(
        source, image_buffer + frame * kSecondIconBufferOffset,
        kSourceIconExtent, kSourceIconExtent);
  }
  hooks.magnify_bitmap(
      special_image + 0x2400U, image_buffer + 0x10000U,
      kSourceIconExtent, kSourceIconExtent);

  for (std::uint32_t frame = 0U; frame < 17U; ++frame) {
    draw_action_icon_buffer(
        hooks, receiver, state_record, overlay_bitmap,
        image_buffer + (frame & 3U) * kSecondIconBufferOffset);
    wait_ticks(hooks, 4U);
  }
  wait_ticks(hooks, 4U);
  draw_action_icon_buffer(
      hooks, receiver, state_record, overlay_bitmap,
      image_buffer + 0x10000U);
  wait_ticks(hooks, 0x28U);

  for (std::uint32_t frame = 0U; frame < 9U; ++frame) {
    set_state_x_delta(state_record, -8);
    draw_action_icon_buffer(
        hooks, receiver, state_record, overlay_bitmap,
        image_buffer + (frame & 3U) * kSecondIconBufferOffset);
    wait_ticks(hooks, 4U);
  }
  wait_ticks(hooks, 4U);
  draw_action_icon_buffer(
      hooks, receiver, state_record, overlay_bitmap,
      image_buffer + 0x10000U);
  wait_ticks(hooks, 0x14U);

  for (std::uint32_t frame = 0U; frame < 9U; ++frame) {
    set_state_x_delta(state_record, 8);
    draw_action_icon_buffer(
        hooks, receiver, state_record, overlay_bitmap,
        image_buffer + (frame & 3U) * kSecondIconBufferOffset);
    wait_ticks(hooks, 4U);
  }
  wait_ticks(hooks, 4U);
  draw_action_icon_buffer(
      hooks, receiver, state_record, overlay_bitmap,
      image_buffer + 0x10000U);
  wait_ticks(hooks, 0x28U);

  const auto unit_icon = static_cast<std::uint8_t>(
      static_cast<const std::uint8_t*>(state_record)[0x0DU]);
  const auto* const unit_images = lookup_unit_icon(
      hooks, static_cast<std::uint32_t>(unit_icon) * 0x6300U);
  hooks.magnify_bitmap(
      unit_images + 0x2400U, image_buffer, kSourceIconExtent,
      kSourceIconExtent);
  hooks.magnify_bitmap(
      unit_images + 0x2D00U, image_buffer + kSecondIconBufferOffset,
      kSourceIconExtent, kSourceIconExtent);
  hooks.magnify_bitmap(
      unit_images + 0x5100U, image_buffer + 0x8000U,
      kSourceIconExtent, kSourceIconExtent);

  for (std::uint32_t frame = 0U; frame < 8U; ++frame) {
    set_state_x_delta(state_record, 0x10);
    draw_action_icon_buffer(
        hooks, receiver, state_record, overlay_bitmap,
        image_buffer + (frame & 1U) * kSecondIconBufferOffset);
    wait_ticks(hooks, 2U);
  }
  draw_action_icon_buffer(
      hooks, receiver, state_record, overlay_bitmap,
      image_buffer + 0x8000U);
  wait_ticks(hooks, 0x28U);

  for (std::uint32_t frame = 0U; frame < 4U; ++frame) {
    set_state_x_delta(state_record, -8);
    draw_action_icon_buffer(
        hooks, receiver, state_record, overlay_bitmap,
        image_buffer + 0x8000U);
    wait_ticks(hooks, 8U);
  }
  wait_ticks(hooks, 0x28U);

  (void)hooks.open_resource(resource.data(), nullptr, hooks.unit_attack_path);
  (void)hooks.decode_resource(
      resource.data(), nullptr, icon, lookup_image(hooks, 0x37800U));
  (void)hooks.close_resource(resource.data(), nullptr);
  auto* const attack_image = lookup_image(hooks, 0x37800U);
  for (std::uint32_t frame = 0U; frame < 4U; ++frame) {
    const auto* source = attack_image + 0x3000U;
    if (frame == 1U) {
      source = attack_image + 0xB000U;
    } else if (frame == 2U) {
      source = attack_image + 0x7000U;
    } else if (frame == 3U) {
      hooks.reverse_rows(
          static_cast<std::uint16_t>(kLargeSourceExtent),
          static_cast<std::int32_t>(kLargeSourceExtent),
          reinterpret_cast<std::uintptr_t>(attack_image + 0xB000U),
          reinterpret_cast<std::uintptr_t>(reversed));
      source = reversed;
    }
    hooks.magnify_bitmap(
        source, image_buffer + frame * kLargeOutputFrameOffset,
        kLargeSourceExtent, kLargeSourceExtent);
  }

  for (std::uint32_t frame = 0U; frame < 0x14U; ++frame) {
    set_state_x_delta(state_record, -4);
    draw_large_action_icon_buffer(
        hooks, receiver, state_record, overlay_bitmap,
        image_buffer + (frame & 3U) * kLargeOutputFrameOffset);
    wait_ticks(hooks, 2U);
  }
  wait_ticks(hooks, 0x28U);

  for (std::uint32_t frame = 0U; frame < 0x12U; ++frame) {
    set_state_x_delta(state_record, 4);
    draw_large_action_icon_buffer(
        hooks, receiver, state_record, overlay_bitmap,
        image_buffer + (frame & 3U) * kLargeOutputFrameOffset);
    wait_ticks(hooks, 2U);
  }
  wait_ticks(hooks, 0x28U);
  (void)hooks.destroy_resource(resource.data(), nullptr);
}

void __fastcall animate_mixed_unit_icon_sequence(
    void* receiver, void* unused_edx, void* state_record,
    const void* overlay_bitmap) noexcept {
  (void)unused_edx;
  auto& hooks = dialog_icon_action_dependencies();
  (void)hooks.select_track(
      reinterpret_cast<void*>(kCdAudioBridgeState), nullptr, 0x14U);

  auto* const image_buffer = lookup_image(hooks, 0U);
  const auto unit_icon = static_cast<std::uint8_t>(
      static_cast<const std::uint8_t*>(state_record)[0x0DU]);
  auto* const unit_images = lookup_unit_icon(
      hooks, static_cast<std::uint32_t>(unit_icon) * 0x6300U);
  for (std::uint32_t frame = 0U; frame < 4U; ++frame) {
    hooks.magnify_bitmap(
        unit_images + frame * kSourceFrameOffset,
        image_buffer + frame * kSecondIconBufferOffset,
        kSourceIconExtent, kSourceIconExtent);
  }
  wait_ticks(hooks, 0x14U);

  auto draw_six_icon_frames = [&](const std::uint8_t* frame_set) {
    for (std::uint32_t frame = 0U; frame < 6U; ++frame) {
      draw_action_icon_buffer(
          hooks, receiver, state_record, overlay_bitmap,
          frame_set + (frame & 1U) * kSecondIconBufferOffset);
      wait_ticks(hooks, frame == 0U || frame > 2U ? 4U : 8U);
    }
  };

  auto* frames = image_buffer;
  for (std::uint32_t group = 0U; group < 4U; ++group) {
    draw_six_icon_frames(frames);
    frames = group & 1U ? image_buffer
                        : image_buffer + 0x8000U;
    wait_ticks(hooks, 0x0AU);
  }

  auto* const reversed = lookup_image(hooks, 0x43800U);
  for (std::uint32_t frame = 0U; frame < 4U; ++frame) {
    if (frame < 2U) {
      hooks.magnify_bitmap(
          unit_images + (frame + 4U) * kSourceFrameOffset,
          frames + frame * kSecondIconBufferOffset,
          kSourceIconExtent, kSourceIconExtent);
      continue;
    }
    hooks.reverse_rows(
        static_cast<std::uint16_t>(kSourceIconExtent),
        static_cast<std::int32_t>(kSourceIconExtent),
        reinterpret_cast<std::uintptr_t>(
            unit_images + (frame + 2U) * kSourceFrameOffset),
        reinterpret_cast<std::uintptr_t>(reversed));
    hooks.magnify_bitmap(
        reversed, frames + frame * kSecondIconBufferOffset,
        kSourceIconExtent, kSourceIconExtent);
  }

  for (std::uint32_t group = 0U; group < 2U; ++group) {
    draw_six_icon_frames(frames);
    frames = group & 1U ? image_buffer
                        : image_buffer + 0x8000U;
    wait_ticks(hooks, 0x0AU);
  }
}

void __fastcall dispatch_dialog_icon_action(
    void* receiver, void* unused_edx, std::uint32_t side,
    std::uint32_t action) noexcept {
  auto& hooks = dialog_icon_action_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const auto action_index = static_cast<std::uint8_t>(action);
  if (action_index >= hooks.dispatch.size()) return;
  void* const selected_state =
      side != 0U ? bytes + 0x30U : bytes + 4U;
  const void* const selected_overlay =
      side == 0U ? bytes + 0x30U : bytes + 4U;
  hooks.dispatch[action_index](
      receiver, unused_edx, selected_state, selected_overlay);
}

}  // namespace caocao::native
