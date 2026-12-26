#include <caocao/native/action_restore_sequence.hpp>

#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/dialog_display.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/resource_record_loaders.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedReceiver = 0x004B5DF0U;
constexpr std::uintptr_t kMapReceiver = 0x004B4250U;
constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uint32_t kRecordLimit = 0x1AU;
constexpr std::uint32_t kUnitCount = 0x73U;
constexpr std::uint32_t kUnitStride = 0x24U;

std::uint8_t __fastcall default_record_state(
    const void* record, void*) noexcept {
  return configuration_byte_0c(
      static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_record_action_index(
    const void* record, void*) noexcept {
  return field_u32_add_available_actions(record);
}

std::uintptr_t __fastcall default_record_coordinate(
    const void* record, void*) noexcept {
  return pointer_offset_default_coordinates(record);
}

std::uint32_t __fastcall default_record_mask(
    const void* record, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set(record, mask);
}

void __fastcall default_clear_record_bits(
    void* record, void*, std::uint32_t mask) noexcept {
  clear_record_bits_0d(static_cast<std::uint8_t*>(record), mask);
}

void __fastcall default_set_record_bits(
    void* record, void*, std::uint32_t mask) noexcept {
  set_byte_bits(record, mask);
}

void __fastcall default_refresh_restored_map(
    const void* object, void*) noexcept {
  refresh_map_region_default_refresh_map(
      const_cast<void*>(object), nullptr);
}

std::uint32_t __cdecl default_display_unit_text(
    const std::uint8_t* text, std::uint32_t action_index,
    std::uint32_t mode) noexcept {
  return display_dialog_text(text, action_index, mode);
}

std::uint32_t __fastcall default_restore(
    void*, void*, std::uint32_t argument,
    std::uint32_t action_index) noexcept {
  apply_restored_unit_action(
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(argument)),
      action_index);
  return 0U;
}

constexpr ActionRestoreSequenceDependencies kDefaultDependencies = {
    &load_resource_records_28a,
    &default_restore,
};

constexpr ActionRestoreUnitDependencies kDefaultUnitDependencies = {
    &default_record_action_index,
    &default_record_state,
    &default_record_coordinate,
    &set_map_origin,
    &default_record_mask,
    &default_clear_record_bits,
    &default_refresh_restored_map,
    &drain_renderer_messages_before_delay,
    &default_display_unit_text,
    &default_set_record_bits,
    &refresh_action_map,
};

ActionRestoreSequenceDependencies dependencies = kDefaultDependencies;
ActionRestoreUnitDependencies unit_dependencies = kDefaultUnitDependencies;

}  // namespace

ActionRestoreSequenceDependencies&
action_restore_sequence_dependencies() noexcept {
  return dependencies;
}

void reset_action_restore_sequence_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ActionRestoreUnitDependencies&
action_restore_unit_dependencies() noexcept {
  return unit_dependencies;
}

void reset_action_restore_unit_dependencies() noexcept {
  unit_dependencies = kDefaultUnitDependencies;
}

void __cdecl restore_disabled_action(
    std::uint32_t action_index) noexcept {
  std::array<std::uint8_t, 0xCCU> record{};
  if (action_index >= kRecordLimit) return;

  auto& hooks = action_restore_sequence_dependencies();
  hooks.load_record_action_restore_sequence_dependencies(record.data(), action_index);
  (void)hooks.restore(
      reinterpret_cast<void*>(kFixedReceiver), nullptr,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          record.data())),
      action_index);
}

void __cdecl apply_restored_unit_action(
    const std::uint8_t* text, std::uint32_t action_index) noexcept {
  auto& hooks = action_restore_unit_dependencies();
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr,
                 "action-restore begin text=%08lx action=%lu\n",
                 static_cast<unsigned long>(
                     reinterpret_cast<std::uintptr_t>(text)),
                 static_cast<unsigned long>(action_index));
    std::fflush(stderr);
  }
  void* found = nullptr;
  for (std::uint32_t index = 0U; index < kUnitCount; ++index) {
    auto* const record = reinterpret_cast<void*>(
        kUnitRecords + static_cast<std::uintptr_t>(index) * kUnitStride);
    if (hooks.action_index(record, nullptr) == action_index) {
      found = record;
      break;
    }
  }
  if (found == nullptr || hooks.state_action_restore_unit_dependencies(found, nullptr) != 2U) {
    if (readable_runtime_trace_enabled()) {
      std::fprintf(stderr, "action-restore end action=%lu state=skip\n",
                   static_cast<unsigned long>(action_index));
      std::fflush(stderr);
    }
    return;
  }

  const auto coordinate_pointer = reinterpret_cast<const void*>(
      hooks.coordinate_action_restore_unit_dependencies(found, nullptr));
  std::uint16_t packed_coordinate = 0U;
  std::memcpy(&packed_coordinate, coordinate_pointer,
              sizeof(packed_coordinate));
  const auto x = static_cast<std::uint8_t>(packed_coordinate);
  const auto y = static_cast<std::uint8_t>(packed_coordinate >> 8U);
  hooks.set_map_origin(
      reinterpret_cast<void*>(kMapReceiver), nullptr, x, y);

  if (hooks.mask(found, nullptr, 2U) != 0U &&
      hooks.mask(found, nullptr, 4U) != 0U) {
    hooks.clear_bits(found, nullptr, 6U);
    hooks.refresh_map_select_unit_action(
        reinterpret_cast<void*>(kMapReceiver), nullptr);
    if (readable_runtime_trace_enabled()) {
      std::fprintf(stderr, "action-restore wait-begin action=%lu branch=masked\n",
                   static_cast<unsigned long>(action_index));
      std::fflush(stderr);
    }
    hooks.wait_apply_restored_unit_action();
    if (readable_runtime_trace_enabled()) {
      std::fprintf(stderr, "action-restore wait-end action=%lu branch=masked\n",
                   static_cast<unsigned long>(action_index));
      std::fflush(stderr);
    }
    (void)hooks.display_text(text, action_index, 0U);
    hooks.set_bits_action_restore_unit_dependencies(found, nullptr, 6U);
    hooks.refresh_action_map(found, nullptr);
    if (readable_runtime_trace_enabled()) {
      std::fprintf(stderr, "action-restore end action=%lu branch=masked\n",
                   static_cast<unsigned long>(action_index));
      std::fflush(stderr);
    }
    return;
  }

  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "action-restore wait-begin action=%lu branch=plain\n",
                 static_cast<unsigned long>(action_index));
    std::fflush(stderr);
  }
  hooks.wait_apply_restored_unit_action();
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "action-restore wait-end action=%lu branch=plain\n",
                 static_cast<unsigned long>(action_index));
    std::fflush(stderr);
  }
  (void)hooks.display_text(text, action_index, 0U);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "action-restore end action=%lu branch=plain\n",
                 static_cast<unsigned long>(action_index));
    std::fflush(stderr);
  }
}

}  // namespace caocao::native
