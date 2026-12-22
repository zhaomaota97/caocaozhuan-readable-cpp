#include <caocao/native/action_status_text_display.hpp>

#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/dialog_display.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecordTable = 0x004B2C50U;
constexpr std::uintptr_t kMapReceiver = 0x004B4250U;
constexpr std::uint32_t kUnitRecordCount = 0x73U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;

std::uint32_t __fastcall default_identity(
    const void* record, void*) noexcept {
  return field_u32_add_available_actions(record);
}

std::uint8_t __fastcall default_state(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

std::uintptr_t __fastcall default_coordinate_pointer(
    const void* record, void*) noexcept {
  return pointer_offset_default_coordinates(record);
}

std::uint32_t __fastcall default_mask(
    const void* record, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set(record, mask);
}

void __fastcall default_clear_bits(
    void* record, void*, std::uint32_t mask) noexcept {
  clear_record_bits_0d(static_cast<std::uint8_t*>(record), mask);
}

void __fastcall default_set_bits(
    void* record, void*, std::uint32_t mask) noexcept {
  set_record_bits_1e(static_cast<std::uint8_t*>(record), mask);
}

void __fastcall default_refresh_action_map(
    const void* record, void*) noexcept {
  refresh_action_map(const_cast<void*>(record), nullptr);
}

void __cdecl default_display_text(
    const std::uint16_t* text, std::uint32_t action_index,
    std::uint32_t flags) noexcept {
  (void)display_dialog_text(
      reinterpret_cast<const std::uint8_t*>(text), action_index, flags);
}

constexpr ActionStatusTextDisplayDependencies kDefaultDependencies = {
    &default_identity,
    &default_state,
    &default_coordinate_pointer,
    &set_map_origin,
    &default_mask,
    &default_clear_bits,
    &default_set_bits,
    &default_refresh_action_map,
    &drain_renderer_messages_before_delay,
    &default_display_text,
};

ActionStatusTextDisplayDependencies dependencies = kDefaultDependencies;

void* record_at(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(
      kUnitRecordTable +
      static_cast<std::uintptr_t>(index) * kUnitRecordStride);
}

void* find_identity(
    ActionStatusTextDisplayDependencies& hooks,
    std::int32_t identity) noexcept {
  for (std::uint32_t index = 0U; index < kUnitRecordCount; ++index) {
    auto* const record = record_at(index);
    if (hooks.identity(record, nullptr) ==
        static_cast<std::uint32_t>(identity)) {
      return record;
    }
  }
  return nullptr;
}

}  // namespace

ActionStatusTextDisplayDependencies&
action_status_text_display_dependencies() noexcept {
  return dependencies;
}

void reset_action_status_text_display_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall display_action_status_text(
    void*, void*, const std::uint16_t* text, std::int32_t first_identity,
    std::uint32_t second_identity) noexcept {
  auto& hooks = action_status_text_display_dependencies();
  void* selected = find_identity(hooks, first_identity);
  if (selected == nullptr || hooks.state(selected, nullptr) != 2U) {
    auto* const second = find_identity(
        hooks, static_cast<std::int32_t>(second_identity));
    if (second != nullptr) selected = second;
  }

  if (selected == nullptr || hooks.state(selected, nullptr) != 2U) {
    hooks.wait();
    hooks.display_text(text, second_identity, 0U);
    return;
  }

  const auto coordinate_pointer = reinterpret_cast<const void*>(
      hooks.coordinate_pointer(selected, nullptr));
  std::uint16_t packed_coordinate = 0U;
  std::memcpy(&packed_coordinate, coordinate_pointer,
              sizeof(packed_coordinate));
  const auto x = static_cast<std::uint8_t>(packed_coordinate);
  const auto y = static_cast<std::uint8_t>(packed_coordinate >> 8U);
  hooks.set_map_origin(
      reinterpret_cast<void*>(kMapReceiver), nullptr, x, y);

  const auto selected_identity = hooks.identity(selected, nullptr);
  if (hooks.mask(selected, nullptr, 2U) == 0U ||
      hooks.mask(selected, nullptr, 4U) == 0U) {
    hooks.wait();
    hooks.display_text(text, selected_identity, 0U);
    return;
  }

  hooks.clear_bits(selected, nullptr, 6U);
  hooks.refresh_action_map(selected, nullptr);
  hooks.wait();
  hooks.display_text(text, selected_identity, 0U);
  hooks.set_bits(selected, nullptr, 6U);
  hooks.refresh_action_map(selected, nullptr);
}

}  // namespace caocao::native
