#include <caocao/native/action_panel_initialize.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_record_state.hpp>
#include <caocao/native/action_validation.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kActionRecords = 0x004A1B68U;
constexpr std::uintptr_t kActionState = 0x004B5DF0U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

std::uint8_t* __fastcall default_copy_coordinates(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept {
  (void)unused_edx;
  return copy_record_prefix(destination, source);
}

std::uint32_t __fastcall default_unit_class(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_add_available_actions(object);
}

std::uintptr_t __fastcall default_coordinates(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return pointer_offset_default_coordinates(object);
}

void __cdecl default_fill(
    std::uint8_t* output, std::uint32_t count,
    std::uint8_t value) noexcept {
  fill_u32(output, count, value);
}

std::uint32_t __fastcall default_state_zero(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return byte_is_zero(object);
}

std::uint32_t __fastcall default_class_below_23(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(object));
}

void __fastcall default_store(
    void* object, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  store_u32_default_store_slot_1(object, value);
}

const ActionPanelInitializeDependencies kDefaultDependencies = {
    &default_unit_class,
    &default_coordinates,
    &default_copy_coordinates,
    &action_record_special_class,
    &default_fill,
    &action_expand_candidates_default_expand_neighbors,
    &default_state_zero,
    &default_class_below_23,
    &default_store,
};

ActionPanelInitializeDependencies dependencies = kDefaultDependencies;

void store_u8(void* object, std::size_t offset, std::uint8_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] = value;
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object) + offset;
  bytes[0] = static_cast<std::uint8_t>(value);
  bytes[1] = static_cast<std::uint8_t>(value >> 8U);
  bytes[2] = static_cast<std::uint8_t>(value >> 16U);
  bytes[3] = static_cast<std::uint8_t>(value >> 24U);
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  const auto* const bytes =
      static_cast<const std::uint8_t*>(object) + offset;
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U) |
      (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

}  // namespace

ActionPanelInitializeDependencies&
action_panel_initialize_dependencies() noexcept {
  return dependencies;
}

void reset_action_panel_initialize_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_action_panel(
    void* receiver, void* unused_edx, std::uint8_t acting_unit,
    std::uint8_t target_unit) noexcept {
  (void)unused_edx;
  auto& hooks = action_panel_initialize_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  bytes[0] = acting_unit;
  bytes[1] = target_unit;

  const auto* const acting_record = reinterpret_cast<const void*>(
      kUnitRecords + static_cast<std::uint32_t>(acting_unit) *
          kUnitRecordStride);
  const auto* const target_record = reinterpret_cast<const void*>(
      kUnitRecords + static_cast<std::uint32_t>(target_unit) *
          kUnitRecordStride);
  store_u32(receiver, 0x0C, static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(acting_record)));

  const auto class_id = hooks.unit_class_action_panel_initialize_dependencies(acting_record, nullptr);
  store_u32(receiver, 0x04, class_id);
  const auto* const action_record = reinterpret_cast<const void*>(
      kActionRecords + class_id * kActionRecordStride);
  store_u32(receiver, 0x08, static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(action_record)));

  (void)hooks.copy_coordinates(
      bytes + 0x425U, nullptr,
      reinterpret_cast<const std::uint8_t*>(
          hooks.coordinates_render_campaign_transition_second_page(target_record, nullptr)));
  bytes[0x424U] = hooks.special_class_action_panel_initialize_dependencies(action_record, nullptr);

  hooks.fill_initialize_action_panel(bytes + 0x10U, 0x74U, 0xFFU);
  hooks.fill_initialize_action_panel(bytes + 0x84U, 0x74U, 0U);
  hooks.fill_initialize_action_panel(bytes + 0x254U, 0x74U, 0U);
  bytes[0x10U] = target_unit;

  (void)hooks.expand_candidates(
      acting_record, nullptr, target_unit, bytes[0x424U], bytes + 0x11U,
      0U, 0xFFU, 0xFFU);
  store_u32(receiver, 0x428U, 0U);
  store_u32(receiver, 0x42CU, 0U);
  hooks.fill_initialize_action_panel(bytes + 0x430U, 0x74U, 0U);

  store_u32(receiver, 0x600U,
            hooks.state_zero(acting_record, nullptr));
  store_u32(receiver, 0x604U, 0U);
  store_u32(receiver, 0x60CU, 0U);
  store_u32(receiver, 0x610U, 0U);
  if (hooks.class_below_23(acting_record, nullptr) != 0U) {
    hooks.store_toggle_status_ui(
        reinterpret_cast<void*>(kActionState), nullptr, class_id);
  }
}

}  // namespace caocao::native
