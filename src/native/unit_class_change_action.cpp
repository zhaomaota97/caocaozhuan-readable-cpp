#include <caocao/native/unit_class_change_action.hpp>

#include <caocao/native/action_record_state.hpp>
#include <caocao/native/action_unit_image_effect.hpp>
#include <caocao/native/action_upgrade_requirement.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/unit_action_selection.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint8_t kInvalidUnit = 0xFFU;

struct CommandDescriptor {
  std::uint32_t action_source_offset;
  std::uint32_t selector_offset;
  std::uint32_t existing_unit_offset;
  std::uint32_t action_progress_offset;
  std::uint8_t effect;
  std::uint8_t direction_index;
};

const CommandDescriptor* command_descriptor(std::uint8_t command) noexcept {
  static constexpr CommandDescriptor kCommands[] = {
      {0x15U, 0x21U, 0x18U, 0x21U, 0x22U, 0U},  // 0x46
      {0x17U, 0x23U, 0x1AU, 0x23U, 0x22U, 2U},  // 0x47
      {0x16U, 0x22U, 0x19U, 0x22U, 0x23U, 1U},  // 0x48
      {0x18U, 0x24U, 0x1BU, 0x24U, 0x24U, 3U},  // 0x49
      {0x19U, 0x25U, 0x1CU, 0x25U, 0x25U, 4U},  // 0x4A
  };
  if (command < 0x46U || command > 0x4AU) return nullptr;
  return &kCommands[command - 0x46U];
}

std::uint8_t __fastcall default_select_unit(
    void* window_state, void* unused_edx, std::uint32_t unit_argument,
    std::uint32_t range_argument, std::uint32_t interaction_argument,
    std::uint32_t class_argument) noexcept {
  return select_unit_action(
      window_state, unused_edx, static_cast<std::uint8_t>(unit_argument),
      static_cast<std::uint8_t>(range_argument),
      static_cast<std::uint8_t>(interaction_argument),
      static_cast<std::uint8_t>(class_argument));
}

std::uint32_t __fastcall default_action_record_index(
    const void* unit_record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_add_available_actions(unit_record);
}

std::uint8_t __fastcall default_read_byte(
    const void* object, void*, std::uint32_t offset) noexcept {
  switch (offset) {
    case 0x15U: return field_u8_default_item_value(object);
    case 0x16U: return field_u8_default_entry_field_16(object);
    case 0x17U: return field_u8_scaled_state_value(object);
    case 0x18U: return field_u8_default_field_18(object);
    case 0x19U: return field_u8_default_field_19(object);
    case 0x1AU: return field_u8_default_byte_1a(object);
    case 0x1BU: return field_u8_default_byte_1b(object);
    case 0x1CU: return field_u8_default_byte_1c(object);
    default: return 0U;
  }
}

std::uint8_t __fastcall default_query_selector(
    const void* action_record, void*, std::uint32_t offset,
    std::uint32_t double_value) noexcept {
  switch (offset) {
    case 0x21U: return query_doubled_selector_0(action_record, double_value);
    case 0x22U: return query_doubled_selector_1(action_record, double_value);
    case 0x23U: return query_doubled_selector_2(action_record, double_value);
    case 0x24U: return query_doubled_selector_3(action_record, double_value);
    case 0x25U: return query_doubled_selector_4(action_record, double_value);
    default: return 0U;
  }
}

void __fastcall default_store_byte(
    void* object, void*, std::uint32_t offset, std::uint32_t value) noexcept {
  switch (offset) {
    case 0x15U: store_u8_invoke_slot_1(object, value); break;
    case 0x16U: store_u8_invoke_slot_2(object, value); break;
    case 0x17U: store_u8_invoke_slot_3(object, value); break;
    case 0x18U: store_u8_apply_action_command_slot_1(object, value); break;
    case 0x19U: store_u8_apply_action_command_slot_2(object, value); break;
    case 0x21U: store_u8_invoke_slot_4(object, value); break;
    case 0x22U: store_u8_invoke_slot_5(object, value); break;
    case 0x23U: store_u8_invoke_slot_6(object, value); break;
    case 0x24U: store_u8_main_slot_2(object, value); break;
    case 0x25U: store_u8_main_slot_1(object, value); break;
    default: break;
  }
}

void __fastcall default_render_effect(
    void* object, void* unused_edx, char effect) noexcept {
  show_action_unit_image_effect(object, unused_edx, effect);
}

constexpr UnitClassChangeActionDependencies kDefaultDependencies = {
    &default_select_unit,
    &default_action_record_index,
    &upgrade_action_availability,
    &default_read_byte,
    &default_query_selector,
    &default_store_byte,
    &default_render_effect,
    &saturating_byte_sum,
    &action_set_direction_state,
};

UnitClassChangeActionDependencies dependencies = kDefaultDependencies;

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

UnitClassChangeActionDependencies&
unit_class_change_action_dependencies() noexcept {
  return dependencies;
}

void reset_unit_class_change_action_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall prepare_unit_class_change_action(
    void* object, void* incoming_edx) noexcept {
  auto& hooks = dependencies;
  const auto object_bits = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object));
  const auto preserved_bits = object_bits & 0xFFFFFF00U;
  (void)incoming_edx;

  // Native order is observable: the item value is sampled before the map
  // selection loop and every later callback.
  const auto item_value = static_cast<std::uint32_t>(hooks.read_byte(
      load_value<const void*>(object, 0x14U), nullptr, 0x15U)) / 2U;

  const auto selected_unit = hooks.select_unit(
      window_layout_object(), nullptr,
      preserved_bits | static_cast<std::uint32_t>(load_value<std::uint8_t>(
                            object, 2U)),
      preserved_bits | static_cast<std::uint32_t>(load_value<std::uint8_t>(
                            object, 0x18U)),
      4U,
      static_cast<std::uint32_t>(load_value<std::uint8_t>(object, 0U)));
  store_value<std::uint8_t>(object, 3U, selected_unit);
  if (selected_unit == kInvalidUnit) return;

  auto* const unit_record = differential_unit_record(selected_unit);
  store_value<const std::uint8_t*>(object, 8U, unit_record);
  const auto unit_bits = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(unit_record)) & 0xFFFFFF00U;

  const auto action_index = hooks.action_record_index(unit_record, nullptr);
  auto* const action_record = differential_action_record(action_index);
  store_value<const std::uint8_t*>(object, 0x10U, action_record);

  const auto command = load_value<std::uint8_t>(object, 1U);
  if (hooks.check_availability(
          preserved_bits | static_cast<std::uint32_t>(load_value<std::uint8_t>(
                                object, 0U)),
          unit_bits | static_cast<std::uint32_t>(selected_unit),
          0) == 0U) {
    return;
  }

  const auto* const descriptor = command_descriptor(command);
  auto action_value = std::uint8_t{0};
  auto selector_value = std::uint8_t{0};
  auto effect = static_cast<std::uint8_t>(0xFFU);

  if (descriptor != nullptr) {
    action_value = hooks.read_byte(
        action_record, nullptr, descriptor->action_source_offset);
    selector_value = hooks.query_selector(
        action_record, nullptr, descriptor->selector_offset, 0U);

    // The original binary reads this direction byte and does not consume the
    // result. Keep the callback because its address and ordering are part of
    // the native execution contract.
    (void)hooks.read_byte(
        unit_record, nullptr, descriptor->existing_unit_offset);
    effect = descriptor->effect;
  }

  action_value = static_cast<std::uint8_t>(hooks.saturating_sum(
      action_value, item_value, 0xFFU));
  selector_value = static_cast<std::uint8_t>(hooks.saturating_sum(
      selector_value, item_value, 0x32U));

  hooks.render_effect(object, nullptr, static_cast<char>(effect));

  if (descriptor == nullptr) return;
  hooks.store_byte(
      action_record, nullptr, descriptor->action_source_offset, action_value);
  hooks.store_byte(
      action_record, nullptr, descriptor->action_progress_offset,
      selector_value);
  hooks.set_direction(
      unit_record, nullptr, descriptor->direction_index, 1);
}

}  // namespace caocao::native
