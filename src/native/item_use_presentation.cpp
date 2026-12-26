#include <caocao/native/item_use_presentation.hpp>

#include <caocao/native/action_records.hpp>
#include <caocao/native/campaign_transition_event.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/dialog_window.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/object_table_lifecycles.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kItemRecords = 0x004A1B68U;
constexpr std::uintptr_t kClassRecords = 0x004A1140U;
constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kTextLayout = 0x00492F38U;
constexpr std::uintptr_t kDialogWindow = 0x004B6930U;
constexpr std::uintptr_t kDirectSound = 0x004B69B0U;
constexpr std::uintptr_t kTiming = 0x004B1B18U;
constexpr std::uintptr_t kMapState = 0x004B4250U;
constexpr std::uintptr_t kMapModeMessage = 0x00486B00U;
constexpr std::uintptr_t kPhysicalModeMessage = 0x00486AE0U;
constexpr std::uintptr_t kMagicModeMessage = 0x00486AF0U;
constexpr std::uintptr_t kModeZeroArguments = 0x0048B174U;
constexpr std::uintptr_t kModeOneArguments = 0x0048B184U;
constexpr std::uintptr_t kAvailabilityFormat = 0x0048B194U;
constexpr std::uintptr_t kItemSuffixFormat = 0x0048B19CU;
constexpr std::uintptr_t kGradeFormat = 0x0048B1A4U;
constexpr std::uintptr_t kLevelFormat = 0x0048B1ACU;
constexpr std::size_t kItemStride = 0x48U;
constexpr std::size_t kClassStride = 0x19U;
constexpr char kItemResourcePath[8] = {
    'I', 'T', 'E', 'M', '.', 'E', '5', 0};

template <typename T>
T* pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<T*>(address);
}

void* mapped_object(std::uintptr_t address) noexcept {
  auto& storage = object_table_storage();
  if (address < kObjectTableStorageBase ||
      address >= kObjectTableStorageBase + storage.size()) {
    return nullptr;
  }
  return storage.data() + (address - kObjectTableStorageBase);
}

void* item_record(std::uint32_t index) noexcept {
  return mapped_object(kItemRecords + index * kItemStride);
}

void* class_record(std::uint32_t index) noexcept {
  return mapped_object(kClassRecords + index * kClassStride);
}

void __cdecl default_draw_text(
    const void* ignored, const char* format,
    std::uint32_t argument) noexcept {
  draw_formatted_text(ignored, reinterpret_cast<const std::uint8_t*>(format),
                      argument);
}

void* __fastcall default_construct_action_record(void* record) noexcept {
  return clear_first_u32_and_return(record);
}

std::uint32_t __fastcall default_destroy_action_record(void* record) noexcept {
  return destroy_action_record(static_cast<std::uint32_t*>(record));
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::uint32_t index,
    std::uint8_t* output) noexcept {
  return decode_lzss_resource(
      resource, nullptr, static_cast<std::int32_t>(index), output);
}

void __fastcall default_move_text(
    void*, void*, std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(fixed_text_layout_cursor(), x, y);
}

std::uint32_t __fastcall default_resource_data(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return container_extent_pointer(
      container, offset, first_index, count);
}

void __fastcall default_set_text_color(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_color(
      fixed_text_layout_cursor().surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_surface_state(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_state(
      fixed_text_layout_cursor().surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_shadow_enabled(
    void*, void*, std::uint32_t value) noexcept {
  set_text_shadow_enabled(fixed_text_layout_cursor(), value);
}

std::uint8_t __fastcall default_read_record_availability(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_triple_2f(
      static_cast<const std::uint8_t*>(record), index);
}

std::uint8_t __fastcall default_read_class_selector(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_triple_2e(
      static_cast<const std::uint8_t*>(record), index);
}

std::uint8_t __fastcall default_scaled_value(
    const void* record, void*, std::int32_t count) noexcept {
  return scaled_state_value(
      const_cast<void*>(record), nullptr,
      static_cast<std::uint32_t>(count));
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return load_lzss_window(resource, path);
}

std::uint32_t __fastcall default_close_resource(
    void* resource, void*) noexcept {
  return close_owned_handle(static_cast<std::uint32_t*>(resource));
}

void* __fastcall default_identity(void* object, void*) noexcept {
  return object;
}

void* __fastcall default_copy_nondigit_name(void* object, void*) noexcept {
  return copy_nondigits(object);
}

void __fastcall default_play_sound(
    void* sound_state, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset(static_cast<DirectSoundState*>(sound_state), sound, restart);
}

void __fastcall default_dialog_top_layer(
    void* dialog, void*) noexcept {
  draw_dialog_window_top_layer(dialog, nullptr);
}

void __fastcall default_draw_dialog(
    void* dialog, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t style) noexcept {
  draw_dialog_window(dialog, nullptr, x, y, width, height, style);
}

void __cdecl default_play_action_event(
    std::uint32_t action, std::uint32_t event_code,
    std::uint32_t start_delay, std::uint32_t end_delay) noexcept {
  play_campaign_transition_action_event(
      action, event_code, start_delay, end_delay);
}

std::uint32_t __cdecl default_read_map_width() noexcept {
  return field_u32_default_width(pointer<void>(kMapState));
}

std::uint32_t __cdecl default_read_map_height() noexcept {
  return field_u32_default_height(pointer<void>(kMapState));
}

void __fastcall default_set_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(timing, nullptr, amount);
}

void* __cdecl default_copy_string(
    void* destination, const void* source) noexcept {
  return copy_c_string(static_cast<std::uint8_t*>(destination),
                       static_cast<const std::uint8_t*>(source));
}

constexpr ItemUsePresentationDependencies kDefaultDependencies = {
    &default_draw_text,
    &default_destroy_action_record,
    &default_decode_resource,
    &default_move_text,
    &configure_selected_primary_surface,
    &default_resource_data,
    &default_construct_action_record,
    &default_set_text_color,
    &string_length,
    &default_read_record_availability,
    &wait_for_timing,
    &default_copy_string,
    &action_condition_class,
    &default_play_sound,
    &default_scaled_value,
    &release_render_frame,
    &default_dialog_top_layer,
    &configuration_byte_is_three,
    &default_open_resource,
    &retain_render_frame,
    &default_copy_nondigit_name,
    &default_read_class_selector,
    &default_draw_dialog,
    &draw_surface_bitmap,
    &default_play_action_event,
    &default_read_map_height,
    &default_read_map_width,
    &default_identity,
    &execute_title_menu_action,
    &default_close_resource,
    &run_cursor_hold_iterations,
    &default_set_deadline,
    &default_set_surface_state,
    &default_set_shadow_enabled,
    kItemResourcePath,
};

ItemUsePresentationDependencies presentation_dependencies =
    kDefaultDependencies;

}  // namespace

ItemUsePresentationDependencies&
item_use_presentation_dependencies() noexcept {
  return presentation_dependencies;
}

void reset_item_use_presentation_dependencies() noexcept {
  presentation_dependencies = kDefaultDependencies;
}

void __fastcall render_item_use_presentation(
    void*, void*, std::uint32_t item_index,
    std::uint8_t variant) noexcept {
  if (item_index >= 0x200U || variant > 1U) return;

  auto& hooks = item_use_presentation_dependencies();
  auto* const record = item_record(item_index);
  const auto class_index = hooks.read_class_selector(record, nullptr, variant);
  const auto availability =
      hooks.read_record_availability(record, nullptr, variant);
  auto* const class_entry = class_record(class_index);

  if (hooks.configuration_is_three()) {
    hooks.play_action_event(item_index, 0x0CU, 0U, 0U);
    if (variant == 0U) {
      hooks.play_action_event(item_index, 0x07U, 0U, 0U);
      hooks.play_action_event(item_index, 0x01U, 0U, 0U);
      hooks.play_sound(pointer<void>(kDirectSound), 0x0DU, 1);
      const std::array<std::uint32_t, 1> title_arguments = {
          static_cast<std::uint32_t>(kModeZeroArguments),
      };
      (void)hooks.execute_title_action(2U, title_arguments.data());
    } else {
      hooks.play_action_event(item_index, 0x02U, 0U, 1U);
      hooks.play_action_event(item_index, 0x00U, 0U, 0U);
      hooks.set_deadline(pointer<void>(kTiming), nullptr, 2U);
      hooks.wait_for_timing();
      hooks.play_action_event(item_index, 0x02U, 0U, 1U);
      hooks.play_action_event(item_index, 0x00U, 0U, 1U);
      hooks.play_action_event(item_index, 0x01U, 0U, 0U);
      hooks.play_sound(pointer<void>(kDirectSound), 0x0DU, 1);
      const std::array<std::uint32_t, 1> title_arguments = {
          static_cast<std::uint32_t>(kModeOneArguments),
      };
      (void)hooks.execute_title_action(2U, title_arguments.data());
    }
  }

  std::array<std::uint32_t, 65> action_record{};
  (void)hooks.construct_action_record(action_record.data());

  const auto map_width = hooks.read_map_width();
  const auto map_height = hooks.read_map_height() / 2U;
  const auto left = map_width / 2U - 0x78U;

  (void)hooks.open_resource(action_record.data(), nullptr,
                            hooks.item_resource_path);
  const auto image = hooks.resource_data(
      pointer<void>(kImageContainer), nullptr, 0U, 0U, 4U);
  (void)hooks.decode_resource(
      action_record.data(), nullptr, class_index,
      reinterpret_cast<std::uint8_t*>(image));
  (void)hooks.close_resource(action_record.data(), nullptr);
  hooks.retain_render_frame();
  hooks.draw_dialog(pointer<void>(kDialogWindow), nullptr,
                    left, map_height - 0x30U, 0xF0U, 0x60U, 0U);
  hooks.configure_primary_surface(4U, 0x1FU, 0U);
  const auto icon = hooks.resource_data(
      pointer<void>(kImageContainer), nullptr, 0U, 0U, 4U);
  hooks.draw_bitmap(map_width / 2U - 0x68U,
                    map_height - 0x20U, 0x20U, 0x20U,
                    reinterpret_cast<const std::uint8_t*>(icon));
  hooks.set_surface_state(pointer<void>(kTextLayout), nullptr, 4U);
  hooks.set_shadow_enabled(pointer<void>(kTextLayout), nullptr, 0U);
  hooks.set_text_color(pointer<void>(kTextLayout), nullptr, 0x1FU);

  const auto text_x = (left >> 3U) + 9U;
  const auto class_name = static_cast<const char*>(
      hooks.identity(class_entry, nullptr));
  hooks.move_text(pointer<void>(kTextLayout), nullptr,
                  text_x, map_height - 0x24U);
  hooks.draw_text(pointer<void>(kTextLayout), class_name, 0U);
  hooks.move_text(pointer<void>(kTextLayout), nullptr,
                  text_x + 2U + hooks.text_length(class_name),
                  map_height - 0x24U);
  hooks.draw_text(pointer<void>(kTextLayout),
                  pointer<const char>(kAvailabilityFormat), availability);

  hooks.set_text_color(pointer<void>(kTextLayout), nullptr, 0x3AU);
  hooks.move_text(pointer<void>(kTextLayout), nullptr,
                  text_x, map_height - 0x0CU);
  const auto item_name = static_cast<const char*>(
      hooks.copy_nondigit_name(record, nullptr));
  hooks.draw_text(pointer<void>(kTextLayout), item_name, 0U);
  hooks.set_text_color(pointer<void>(kTextLayout), nullptr, 0x1FU);
  const auto item_suffix_name = static_cast<const char*>(
      hooks.copy_nondigit_name(record, nullptr));
  hooks.move_text(pointer<void>(kTextLayout), nullptr,
                  text_x + 1U + hooks.text_length(item_suffix_name),
                  map_height - 0x0CU);
  hooks.draw_text(pointer<void>(kTextLayout),
                  pointer<const char>(kItemSuffixFormat), 0U);

  hooks.move_text(pointer<void>(kTextLayout), nullptr,
                  (left >> 3U) + 6U, map_height + 0x14U);
  std::array<std::uint32_t, 4> kind_text;
  if (variant == 1U) {
    hooks.copy_string(kind_text.data(), pointer<void>(kMapModeMessage));
  } else {
    const auto kind = hooks.condition_class(class_index);
    if (static_cast<std::uint8_t>(kind) == 0U) {
      hooks.copy_string(kind_text.data(),
                        pointer<void>(kPhysicalModeMessage));
    } else if (static_cast<std::uint8_t>(kind) == 2U) {
      hooks.copy_string(kind_text.data(),
                        pointer<void>(kMagicModeMessage));
    }
  }
  hooks.draw_text(pointer<void>(kTextLayout),
                  reinterpret_cast<const char*>(kind_text.data()), 0U);

  hooks.move_text(pointer<void>(kTextLayout), nullptr,
                  (left >> 3U) + 0x0EU, map_height + 0x14U);
  hooks.draw_text(pointer<void>(kTextLayout),
                  pointer<const char>(kGradeFormat),
                  hooks.scaled_value(
                      class_entry, nullptr,
                      static_cast<std::int32_t>(availability) - 1));
  hooks.set_text_color(pointer<void>(kTextLayout), nullptr, 0x2AU);
  hooks.move_text(pointer<void>(kTextLayout), nullptr,
                  (left >> 3U) + 0x15U, map_height + 0x14U);
  hooks.draw_text(pointer<void>(kTextLayout),
                  pointer<const char>(kLevelFormat),
                  hooks.scaled_value(class_entry, nullptr, availability));

  hooks.release_render_frame();
  hooks.set_deadline(pointer<void>(kTiming), nullptr, 10U);
  hooks.wait_for_timing();
  hooks.run_cursor_hold_iterations(0x28);
  hooks.draw_dialog_top_layer(pointer<void>(kDialogWindow), nullptr);
  (void)hooks.destroy_action_record(action_record.data());
}

}  // namespace caocao::native
