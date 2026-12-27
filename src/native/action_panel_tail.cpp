#include <caocao/native/action_panel_tail.hpp>

#include <caocao/native/action_panel_run.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/action_tile_walk.hpp>
#include <caocao/native/action_unit_selection.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/record_validation.hpp>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kActionRecords = 0x004A1B68U;
constexpr std::uintptr_t kTailGlobal = 0x00492E04U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

std::uint32_t __cdecl default_read_global() noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, reinterpret_cast<const void*>(kTailGlobal),
              sizeof(value));
  return value;
}

void __cdecl default_write_global(std::uint32_t value) noexcept {
  std::memcpy(reinterpret_cast<void*>(kTailGlobal), &value, sizeof(value));
}

std::uint32_t __fastcall default_class_id(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_add_available_actions(record);
}

std::uint32_t __fastcall default_marker(
    void* record, void* unused_edx, std::int32_t marker) noexcept {
  (void)unused_edx;
  return record_has_marker(record, nullptr, marker);
}

std::uintptr_t __fastcall default_coordinates(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return pointer_offset_default_coordinates(record);
}

std::uint8_t* __fastcall default_copy(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept {
  (void)unused_edx;
  return copy_record_prefix(destination, source);
}

std::uint8_t __fastcall default_variant(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return action_record_variant(
      reinterpret_cast<const std::uint32_t*>(record), nullptr);
}

void __cdecl default_store_selected(std::uint8_t value) noexcept {
  set_global_byte_default_store_selected(value);
}

std::uint32_t __fastcall default_field(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_attack_value(record);
}

std::uint8_t __fastcall default_test_bits(
    const void* record, void* unused_edx, std::uint32_t mask) noexcept {
  (void)unused_edx;
  return test_record_bits_1e(
      static_cast<const std::uint8_t*>(record), mask);
}

std::uint8_t __fastcall default_expand_range(
    const void* record, void* unused_edx, const std::uint8_t* coordinates,
    std::uint32_t variant, std::uint8_t flags,
    std::uint8_t blocked) noexcept {
  (void)unused_edx;
  return action_expand_range_shape(
      record, nullptr, coordinates, variant, flags, blocked);
}

void __fastcall default_run(
    void* receiver, void* unused_edx, std::uint8_t unit,
    std::uint8_t mode) noexcept {
  (void)unused_edx;
  run_action_panel(receiver, nullptr, unit, mode);
}

const ActionPanelTailDependencies kDefaultDependencies = {
    &default_read_global,
    &default_write_global,
    &default_class_id,
    &default_marker,
    &default_coordinates,
    &default_copy,
    &default_variant,
    &default_store_selected,
    &default_field,
    &default_test_bits,
    &default_expand_range,
    &select_unit_action_image,
    &default_run,
};

ActionPanelTailDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object) + offset;
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U) |
      (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

}  // namespace

ActionPanelTailDependencies& action_panel_tail_dependencies() noexcept {
  return dependencies;
}

void reset_action_panel_tail_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall finish_action_panel(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = action_panel_tail_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  bytes[1] = bytes[0x10U];
  auto* const selected_record = reinterpret_cast<std::uint8_t*>(
      kUnitRecords + static_cast<std::uint32_t>(bytes[1]) *
          kUnitRecordStride);

  const auto gate = hooks.read_global_action_panel_tail_dependencies();
  if (gate > 1U) {
    hooks.write_global_finish_action_panel(0U);
    return;
  }
  if (gate != 0U) {
    const auto action_class = hooks.class_id(
        selected_record, nullptr);
    auto* const action_record = reinterpret_cast<void*>(
        kActionRecords + action_class * kActionRecordStride);
    if (hooks.record_has_marker(
            action_record, nullptr, 0x28) == 0U) {
      hooks.write_global_finish_action_panel(0U);
      return;
    }
  }

  bool valid = true;
  (void)hooks.copy_coordinates(
      bytes + 0x425U, nullptr,
      reinterpret_cast<const std::uint8_t*>(
          hooks.coordinates_render_campaign_transition_second_page(selected_record, nullptr)));
  const auto variant = hooks.variant(selected_record, nullptr);
  hooks.store_selected(bytes[0]);

  if (hooks.field_window_at(selected_record, nullptr) == 0U) {
    valid = false;
  } else if (hooks.test_bits(selected_record, nullptr, 8U) != 0U) {
    valid = false;
  } else {
    auto* const action_record = reinterpret_cast<void*>(
        load_u32(receiver, 0x08U));
    if (hooks.record_has_marker(
            action_record, nullptr, 0x2C) != 0U) {
      valid = false;
    } else {
      const auto last = hooks.expand_range(
          selected_record, nullptr, bytes + 0x425U, variant, 0U, 0U);
      if (last != bytes[0]) valid = false;
    }
  }

  if (valid) {
    if (readable_runtime_trace_enabled()) {
      std::fprintf(stderr,
                   "action-panel-finish selected=%u target=%u gate=%lu\n",
                   static_cast<unsigned int>(bytes[0]),
                   static_cast<unsigned int>(bytes[1]),
                   static_cast<unsigned long>(gate));
      std::fflush(stderr);
    }
    hooks.write_global_finish_action_panel(gate + 1U);
    hooks.select_unit_render_action_panel(bytes[1], bytes[0]);
    hooks.run(receiver, nullptr, bytes[1], bytes[0]);
  }
}

}  // namespace caocao::native
