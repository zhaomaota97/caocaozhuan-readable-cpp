#include <caocao/native/action_sound_dispatch.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_sound_state.hpp>
#include <caocao/native/unit_class_change_action.hpp>
#include <caocao/native/unit_item_action.hpp>
#include <caocao/native/action_unit_attack_sequence.hpp>
#include <caocao/native/action_unit_movement_sequence.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/unit_property_action.hpp>
#include <caocao/native/unit_slot_action.hpp>

#include <cstddef>
#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kConfigurationState = 0x004B0770U;

void __fastcall default_attack(
    void* state, void* unused_edx, std::int32_t mode) noexcept {
  resolve_action_unit_attack(state, unused_edx, mode);
}

void __fastcall default_movement(void* state, void* unused_edx) noexcept {
  resolve_action_unit_movement(state, unused_edx);
}

void __fastcall default_property(void* state, void* unused_edx) noexcept {
  prepare_unit_property_action(state, unused_edx);
}

void __fastcall default_class_change(void* state, void* unused_edx) noexcept {
  prepare_unit_class_change_action(state, unused_edx);
}

void __fastcall default_slot(void* state, void* unused_edx) noexcept {
  prepare_unit_slot_action(state, unused_edx);
}

void __fastcall default_item(void* state, void* unused_edx) noexcept {
  prepare_unit_item_action(state, unused_edx);
}

void __fastcall default_decrement(
    std::uint8_t* configuration, void* unused_edx,
    std::uint32_t sound) noexcept {
  (void)unused_edx;
  decrement_record_key_binding(configuration, sound);
}

std::uint32_t __fastcall default_class(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_add_available_actions(record);
}

const ActionSoundDispatchDependencies kDefaultDependencies = {
    &initialize_action_sound_state,
    &default_attack,
    &default_movement,
    &default_property,
    &default_class_change,
    &default_slot,
    &default_item,
    &default_decrement,
    &default_class,
    &toggle_action_selection,
};

ActionSoundDispatchDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object) + offset;
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U) |
      (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

void* load_pointer(const void* object, std::size_t offset) noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(load_u32(object, offset)));
}

}  // namespace

ActionSoundDispatchDependencies&
action_sound_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_action_sound_dispatch_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall dispatch_action_sound(
    void* state, void* unused_edx, std::uint8_t sound,
    std::uint8_t unit, std::int32_t mode,
    std::int32_t configuration_restart) noexcept {
  (void)unused_edx;
  auto& hooks = action_sound_dispatch_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(state);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr,
                 "action-sound-dispatch sound=%02x byte0=%02x family=%02x "
                 "mode=%ld restart=%ld result=%08lx\n",
                 static_cast<unsigned int>(sound),
                 static_cast<unsigned int>(bytes[0]),
                 static_cast<unsigned int>(bytes[1]),
                 static_cast<long>(mode),
                 static_cast<long>(configuration_restart),
                 static_cast<unsigned long>(load_u32(state, 0x1C)));
    std::fflush(stderr);
  }
  hooks.notify_action_sound_dispatch_dependencies(state, nullptr, sound, unit);

  switch (bytes[1]) {
    case 0x3F:
      hooks.attack_action_sound_dispatch_dependencies(state, nullptr, mode);
      break;
    case 0x40:
      hooks.movement_action_sound_dispatch_dependencies(state, nullptr);
      break;
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
      hooks.property(state, nullptr);
      break;
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
      hooks.class_change(state, nullptr);
      break;
    case 0x4B:
      hooks.slot(state, nullptr);
      break;
    case 0x4C:
      hooks.item(state, nullptr);
      break;
    default:
      break;
  }

  if (load_u32(state, 0x1C) != 0U) {
    if (configuration_restart == 0) {
      hooks.decrement_action_sound_dispatch_dependencies(
          reinterpret_cast<std::uint8_t*>(kConfigurationState), nullptr,
          bytes[0]);
    }
    hooks.toggle_dispatch_action_sound(hooks.class_reader(
        load_pointer(state, 0x08U), nullptr));
    hooks.toggle_dispatch_action_sound(hooks.class_reader(
        load_pointer(state, 0x04U), nullptr));
  }
  return load_u32(state, 0x1C);
}

}  // namespace caocao::native
