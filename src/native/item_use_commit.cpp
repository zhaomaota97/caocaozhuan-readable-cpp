#include <caocao/native/item_use_commit.hpp>

#include <caocao/native/action_search.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/campaign_transition_event.hpp>
#include <caocao/native/campaign_transition_followup_actions.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::uintptr_t kItemRecordBase = 0x004A1140U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kItemRecordStride = 0x19U;
constexpr std::uint32_t kUnitRecordCount = 0x73U;
constexpr std::uint32_t kNoUnitIdentity = 0xFFFFU;
constexpr std::uint32_t kCaptureBytes = 0x900U;
constexpr std::uint32_t kResourceWords = 65U;
constexpr const char kItemPath[] = {
    'I', 'T', 'E', 'M', '.', 'E', '5', '\0'};

std::uint32_t __fastcall default_identity(
    const void* record, void*) noexcept {
  return field_u32_add_available_actions(record);
}

std::uint8_t __fastcall default_configuration(
    const void* record, void*) noexcept {
  return configuration_byte_0c(
      static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_available(
    const void* record, void*) noexcept {
  return field_u32_default_attack_value(record);
}

std::uint32_t __fastcall default_second_field(
    void* receiver, void*) noexcept {
  return validate_unit_identity_in_second_field(receiver, nullptr);
}

std::uint32_t __fastcall default_first_field(
    void* receiver, void*) noexcept {
  return validate_unit_identity_in_first_field(receiver, nullptr);
}

void __cdecl default_action_event(
    std::uint32_t identity, std::uint32_t event_code,
    std::uint32_t start_delay, std::uint32_t finish_delay) noexcept {
  play_campaign_transition_action_event(
      identity, event_code, start_delay, finish_delay);
}

std::uint8_t __fastcall default_unit_index(
    const std::uint16_t* action_record, void*) noexcept {
  return find_unit_index_by_action_identity(action_record, nullptr);
}

std::uintptr_t __fastcall default_coordinates(
    const void* record, void*) noexcept {
  return pointer_offset_default_coordinates(record);
}

std::uint32_t __fastcall default_lookup(
    void*, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(
      reinterpret_cast<void*>(kImageContainer), offset, first_index, count);
}

void __cdecl default_capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* pixels) noexcept {
  capture_surface_bitmap(x, y, width, height, pixels);
}

void* __fastcall default_construct(void* resource, void*) noexcept {
  return clear_first_u32_and_return(resource);
}

bool __fastcall default_open(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource(resource, path);
}

std::uint32_t __fastcall default_decode(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  return decompress_lzss_resource(
      resource, index, static_cast<std::uint8_t*>(output));
}

std::uint32_t __fastcall default_close(void* resource) noexcept {
  return close_owned_handle(static_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_destroy(
    void* resource, void*) noexcept {
  return destroy_action_record(static_cast<std::uint32_t*>(resource));
}

void __fastcall default_sound(
    void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(state), sound, restart);
}

void __fastcall default_deadline(
    void* timing, void*, std::uint32_t ticks) noexcept {
  set_timing_deadline_default_set_deadline(timing, nullptr, ticks);
}

std::uint32_t __cdecl default_record_entry(
    std::uint32_t index) noexcept {
  return small_record_entry(index);
}

std::uint32_t __cdecl default_title(
    std::uint32_t mode, const void* text,
    std::uint32_t record_entry_value) noexcept {
  return execute_title_message(mode, text, record_entry_value);
}

std::uint8_t __fastcall default_item_class(
    const void* record, void*) noexcept {
  return nested_state_band(record);
}

std::uint32_t __fastcall default_item_early(
    const void* record, void*) noexcept {
  return nested_early_state_flag(record) ? 1U : 0U;
}

std::uint8_t __fastcall default_add(
    void* receiver, void*, std::uint8_t item_index) noexcept {
  return adjust_record_key_or_condition(
      static_cast<std::uint8_t*>(receiver),
      reinterpret_cast<const std::uint8_t*>(kItemRecordBase), item_index);
}

std::uint8_t __fastcall default_insert(
    void* receiver, void*, std::uint8_t item_index,
    std::uint8_t amount, std::uint8_t flag) noexcept {
  return insert_campaign_transition_request(
      receiver, nullptr, item_index, amount, flag);
}

void __fastcall default_refresh(
    void* record, void*) noexcept {
  refresh_action_map(record, nullptr);
}

constexpr ItemUseCommitDependencies kDefaultDependencies = {
    &default_identity,
    &default_configuration,
    &default_available,
    &default_second_field,
    &default_first_field,
    &default_action_event,
    &default_unit_index,
    &default_coordinates,
    &tile_origin_pixels,
    &default_lookup,
    &default_capture,
    &default_construct,
    &default_open,
    &default_decode,
    &default_close,
    &default_destroy,
    &default_sound,
    &retain_render_frame,
    &draw_map_offset_bitmap,
    &default_deadline,
    &wait_for_timing,
    &release_render_frame,
    &default_record_entry,
    &default_title,
    &default_item_class,
    &default_item_early,
    &default_add,
    &default_insert,
    &default_refresh,
    kItemPath,
};

ItemUseCommitDependencies dependencies = kDefaultDependencies;

std::int32_t as_i32(std::uint32_t value) noexcept {
  std::int32_t result = 0;
  std::memcpy(&result, &value, sizeof(result));
  return result;
}

const void* action_record(std::uint32_t identity) noexcept {
  const auto address = static_cast<std::uint32_t>(
      kActionRecordBase + identity * kActionRecordStride);
  return reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(address));
}

const void* item_record(std::uint32_t index) noexcept {
  const auto address = static_cast<std::uint32_t>(
      kItemRecordBase + index * kItemRecordStride);
  return reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(address));
}

std::uint8_t unit_index_from_identity(
    ItemUseCommitDependencies& hooks, std::uint32_t identity) noexcept {
  return hooks.unit_index_by_action(
      reinterpret_cast<const std::uint16_t*>(
          action_record(identity)), nullptr);
}

std::uint32_t resolve_identity(
    ItemUseCommitDependencies& hooks, void* receiver,
    std::uint32_t selector) noexcept {
  if (selector < 0x200U) {
    for (std::uint8_t index = 0; index < kUnitRecordCount; ++index) {
      const void* record = differential_unit_record(index);
      if (hooks.unit_identity(record, nullptr) == selector &&
          hooks.unit_configuration(record, nullptr) == 2U &&
          hooks.unit_available(record, nullptr) != 0U) {
        return hooks.unit_identity(record, nullptr);
      }
    }
    return kNoUnitIdentity;
  }

  if (selector > 0x3FFU && selector < 0x404U) {
    return selector == 0x403U
        ? hooks.resolve_second_field(receiver, nullptr)
        : hooks.resolve_first_field(receiver, nullptr);
  }
  return kNoUnitIdentity;
}

void play_item_overlay(
    ItemUseCommitDependencies& hooks, std::uint32_t item_index,
    std::uint32_t resolved_identity,
    std::uint32_t* resource) noexcept {
  hooks.play_action_event(resolved_identity, 1U, 0U, 0U);
  const auto unit_index =
      unit_index_from_identity(hooks, resolved_identity);
  const auto* const record = differential_unit_record(unit_index);
  const auto coordinates =
      hooks.record_coordinates(record, nullptr);
  std::uint16_t packed_coordinates = 0U;
  std::memcpy(&packed_coordinates,
              reinterpret_cast<const void*>(coordinates),
              sizeof(packed_coordinates));
  const auto origin = hooks.tile_origin(packed_coordinates);
  const auto x = as_i32(static_cast<std::uint32_t>(origin));
  const auto y = as_i32(static_cast<std::uint32_t>(origin >> 32U));

  std::array<std::uint8_t, kCaptureBytes> captured{};
  hooks.capture_surface(x, y, 0x30U, 0x30, captured.data());

  (void)hooks.open_resource(resource, nullptr, hooks.item_path);
  auto* const decoded = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(hooks.lookup_container(
          reinterpret_cast<void*>(kImageContainer), nullptr,
          0x6900U, 0U, 4U)));
  (void)hooks.decode_resource(
      resource, nullptr, static_cast<std::int32_t>(item_index),
      decoded);
  (void)hooks.close_resource(resource);
  hooks.play_sound(
      reinterpret_cast<void*>(kSoundState), nullptr, 0x0EU, 1);

  for (std::uint32_t frame = 0; frame < 8U; ++frame) {
    hooks.retain_frame();
    hooks.draw_bitmap(
        x, y, 0x30U, 0x30, captured.data(), 4U);
    const auto* const overlay = reinterpret_cast<const std::uint8_t*>(
        static_cast<std::uintptr_t>(hooks.lookup_container(
            reinterpret_cast<void*>(kImageContainer), nullptr,
            0x6900U, 0U, 4U)));
    hooks.draw_bitmap(
        x + 8, y + static_cast<std::int32_t>(7U - frame),
        0x20U, 0x20, overlay, 4U);
    hooks.set_deadline(
        reinterpret_cast<void*>(kTimingState), nullptr, 1U);
    hooks.wait();
    hooks.release_frame();
  }
  hooks.set_deadline(
      reinterpret_cast<void*>(kTimingState), nullptr, 5U);
  hooks.wait();
}

}  // namespace

ItemUseCommitDependencies& item_use_commit_dependencies() noexcept {
  return dependencies;
}

void reset_item_use_commit_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall commit_item_use(
    void* receiver, void*, std::uint32_t item_index,
    std::uint8_t amount, std::int32_t show_item,
    std::uint32_t target_identity, std::int32_t play_secondary) noexcept {
  auto& hooks = item_use_commit_dependencies();
  std::array<std::uint32_t, kResourceWords> resource{};
  (void)hooks.construct_resource(resource.data(), nullptr);
  std::uint32_t resolved_identity = kNoUnitIdentity;

  if (show_item != 0) {
    resolved_identity = resolve_identity(hooks, receiver, target_identity);
    if (resolved_identity != kNoUnitIdentity) {
      play_item_overlay(
          hooks, item_index, resolved_identity, resource.data());
    }
  }

  if (play_secondary != 0) {
    const auto entry_value = hooks.record_entry(item_index);
    (void)hooks.title_action(
        2U, reinterpret_cast<const void*>(
            static_cast<std::uintptr_t>(0x0048E39CU)), entry_value);
  }

  const void* const item = item_record(item_index);
  const std::uint8_t item_class = hooks.item_class(item, nullptr);
  if (item_class == 3U) {
    (void)hooks.add_key_or_condition(
        receiver, nullptr, static_cast<std::uint8_t>(item_index));
  } else {
    const std::uint32_t limit =
        hooks.item_early_flag(item, nullptr) != 0U ? 9U : 3U;
    std::uint8_t effective_amount = amount;
    std::uint8_t flag = 0U;
    if (limit <= effective_amount) {
      flag = 0xFFU;
      effective_amount = static_cast<std::uint8_t>(limit);
    }

    const auto first_repeat = hooks.item_class(item, nullptr);
    const auto effective_flag = static_cast<std::uint8_t>(
        first_repeat == 2U ? 0xFFU : flag);
    const auto second_repeat = hooks.item_class(item, nullptr);
    if (second_repeat == 2U) effective_amount = 0xFFU;

    (void)hooks.insert_request(
        receiver, nullptr, static_cast<std::uint8_t>(item_index),
        effective_amount, effective_flag);
  }

  if (show_item != 0 && resolved_identity != kNoUnitIdentity) {
    const auto unit_index =
        unit_index_from_identity(hooks, resolved_identity);
    hooks.refresh_action_map(
        differential_unit_record(unit_index), nullptr);
  }
  (void)hooks.destroy_resource(resource.data(), nullptr);
}

}  // namespace caocao::native
