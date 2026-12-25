#include <caocao/native/initialize_action_visual_layout.hpp>

#include <caocao/native/action_condition_weight.hpp>
#include <caocao/native/action_effect_score.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_validation.hpp>
#include <caocao/native/action_visual_preparation.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/prepare_action_choice_presentation.hpp>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecordBase = 0x004A1B68U;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::int32_t signed_value(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

void* record_pointer(std::uint32_t selected) noexcept {
  const auto offset = selected * 0x48U;
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      static_cast<std::uint32_t>(kUnitRecordBase + offset)));
}

void* scalar_receiver(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

std::uint32_t __cdecl default_validate_action_target(
    std::uint8_t action, std::uint8_t unit, std::uint8_t target,
    std::uint32_t show_message) noexcept {
  return validate_action_target(
      action, unit, target, static_cast<std::int32_t>(show_message));
}

std::uint32_t __fastcall default_dimension(void* receiver, void*) noexcept {
  return field_u32_default_attack_value(receiver);
}

std::uint32_t __fastcall default_selected_unit(void* receiver, void*) noexcept {
  return field_u32_add_available_actions(receiver);
}

std::uint32_t __fastcall default_record_metric(void* receiver, void*) noexcept {
  return action_score_limit_250(receiver, nullptr);
}

std::uint32_t __fastcall default_object_metric(void* receiver, void*) noexcept {
  return field_u32_default_movement_value(receiver);
}

void __fastcall default_prepare_visual(void* object, void*) noexcept {
  prepare_action_visual_state(static_cast<ActionVisualState*>(object), nullptr);
}

std::uint32_t __fastcall default_action_panel(
    void* object, void*, std::uint32_t selector) noexcept {
  return calculate_action_effect_score(
      static_cast<const std::uint8_t*>(object), nullptr, selector);
}

std::uint32_t __fastcall default_action_state(void* object, void*) noexcept {
  return action_condition_weight(
      static_cast<const std::uint8_t*>(object), nullptr);
}

void __fastcall default_finalize_layout(void* object, void*) noexcept {
  prepare_action_choice_presentation(object, nullptr);
}

constexpr ActionVisualLayoutDependencies kDefaultDependencies = {
    &default_validate_action_target,
    &default_dimension,
    &default_selected_unit,
    &default_record_metric,
    &default_object_metric,
    &default_prepare_visual,
    &default_action_panel,
    &default_action_state,
    &default_finalize_layout,
};

ActionVisualLayoutDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionVisualLayoutDependencies&
action_visual_layout_dependencies() noexcept {
  return dependencies;
}

void reset_action_visual_layout_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_action_visual_layout(void* object, void*) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  auto& hooks = dependencies;
  bytes[0x0D] = bytes[0x01];
  bytes[0x0C] = bytes[0x0D];

  if (hooks.query_activation(bytes[0x00], bytes[0x01], bytes[0x0C],
                             load_u32(object, 0x4A8U)) == 0U) {
    return;
  }

  bytes[0x255] = bytes[0x254];
  if (hooks.query_dimension(scalar_receiver(load_u32(object, 0x08U)), nullptr) <=
      0x32U) {
    const auto queried = hooks.query_dimension(
        scalar_receiver(load_u32(object, 0x08U)), nullptr);
    const auto height = signed_value(queried - 1U);
    store_u32(object, 0x88U, static_cast<std::uint32_t>(height));
    const auto half = static_cast<std::uint32_t>(height / 2);
    store_u32(object, 0x84U, 0U - half);
  } else {
    store_u32(object, 0x88U, 0x32U);
    store_u32(object, 0x84U, 0xFFFFFFE7U);
  }

  const auto selected = hooks.query_selected_unit(
      scalar_receiver(load_u32(object, 0x08U)), nullptr);
  const auto record_metric = hooks.query_record_metric(
      record_pointer(static_cast<std::uint32_t>(selected)), nullptr);
  const auto object_metric = hooks.query_object_metric(
      scalar_receiver(load_u32(object, 0x08U)), nullptr);
  const auto threshold = 0U - (record_metric - object_metric);
  if (signed_value(load_u32(object, 0x84U)) < signed_value(threshold)) {
    const auto selection = hooks.query_selected_unit(
        scalar_receiver(load_u32(object, 0x08U)), nullptr);
    const auto metric = hooks.query_record_metric(
        record_pointer(static_cast<std::uint32_t>(selection)), nullptr);
    const auto other_metric = hooks.query_object_metric(
        scalar_receiver(load_u32(object, 0x08U)), nullptr);
    store_u32(object, 0x84U, 0U - (metric - other_metric));
  }

  hooks.prepare_visual(object, nullptr);
  store_u32(object, 0x2D0U, hooks.compute_action_panel(object, nullptr, 0U));
  store_u32(object, 0x2D4U, hooks.compute_action_state(object, nullptr));
  hooks.finalize_layout(object, nullptr);
  store_u32(object, 0x4ACU, 1U);
}

}  // namespace caocao::native
