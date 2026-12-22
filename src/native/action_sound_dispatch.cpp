#include <caocao/native/action_sound_dispatch.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kConfigurationState = 0x004B0770U;

void __fastcall default_notify(
    void* state, void* unused_edx, std::uint8_t sound,
    std::uint8_t unit) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::uint8_t, std::uint8_t);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0041DBBCU))(
      state, unused_edx, sound, unit);
}

void __fastcall default_attack(
    void* state, void* unused_edx, std::int32_t mode) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::int32_t);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0041CCDFU))(
      state, unused_edx, mode);
}

void __fastcall default_movement(void* state, void* unused_edx) noexcept {
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0041CE3DU))(
      state, unused_edx);
}

void __fastcall default_property(void* state, void* unused_edx) noexcept {
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0041CF61U))(
      state, unused_edx);
}

void __fastcall default_class_change(void* state, void* unused_edx) noexcept {
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0041D080U))(
      state, unused_edx);
}

void __fastcall default_slot(void* state, void* unused_edx) noexcept {
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0041D3D9U))(
      state, unused_edx);
}

void __fastcall default_item(void* state, void* unused_edx) noexcept {
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0041D4DBU))(
      state, unused_edx);
}

void __fastcall default_decrement(
    std::uint8_t* configuration, void* unused_edx,
    std::uint32_t sound) noexcept {
  (void)unused_edx;
  decrement_record_key_binding_40d955(configuration, sound);
}

std::uint32_t __fastcall default_class(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_45f670(record);
}

const ActionSoundDispatchDependencies kDefaultDependencies = {
    &default_notify,
    &default_attack,
    &default_movement,
    &default_property,
    &default_class_change,
    &default_slot,
    &default_item,
    &default_decrement,
    &default_class,
    &toggle_action_selection_479a01,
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

std::uint32_t __fastcall dispatch_action_sound_41dc43(
    void* state, void* unused_edx, std::uint8_t sound,
    std::uint8_t unit, std::int32_t mode,
    std::int32_t configuration_restart) noexcept {
  (void)unused_edx;
  auto& hooks = action_sound_dispatch_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(state);
  hooks.notify_41dbbc(state, nullptr, sound, unit);

  switch (bytes[1]) {
    case 0x3F:
      hooks.attack_41ccdf(state, nullptr, mode);
      break;
    case 0x40:
      hooks.movement_41ce3d(state, nullptr);
      break;
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
      hooks.property_41cf61(state, nullptr);
      break;
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
      hooks.class_change_41d080(state, nullptr);
      break;
    case 0x4B:
      hooks.slot_41d3d9(state, nullptr);
      break;
    case 0x4C:
      hooks.item_41d4db(state, nullptr);
      break;
    default:
      break;
  }

  if (load_u32(state, 0x1C) != 0U) {
    if (configuration_restart == 0) {
      hooks.decrement_40d955(
          reinterpret_cast<std::uint8_t*>(kConfigurationState), nullptr,
          bytes[0]);
    }
    hooks.toggle_479a01(hooks.class_45f670(
        load_pointer(state, 0x08U), nullptr));
    hooks.toggle_479a01(hooks.class_45f670(
        load_pointer(state, 0x04U), nullptr));
  }
  return load_u32(state, 0x1C);
}

}  // namespace caocao::native
