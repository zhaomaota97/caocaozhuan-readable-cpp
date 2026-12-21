#include <caocao/native/fixed_scene_unit_mode.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/window_startup_forwarders.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

void* fixed_scene_pointer() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x00492F90U));
}

std::uint32_t __fastcall default_query_unit_identity(
    void*, void*, std::uint32_t identity) noexcept {
  return query_word_bit_44f7d0(
      fixed_scene_state_492f90().data(),
      static_cast<std::uint16_t>(identity));
}

std::uint32_t __fastcall default_query_secondary_identity(
    void*, void*, std::uint32_t identity) noexcept {
  return query_word_bit_44f860(
      fixed_scene_state_492f90().data(),
      static_cast<std::uint16_t>(identity));
}

void __fastcall default_set_mode_five(
    void*, void*, std::uint32_t value) noexcept {
  copy_indexed_mode5_44f840(
      fixed_scene_pointer(), nullptr, value);
}

void __fastcall default_set_mode_six(
    void*, void*, std::uint32_t value) noexcept {
  copy_indexed_mode6_44f880(
      fixed_scene_pointer(), nullptr, value);
}

std::uint8_t __fastcall unavailable_area_mode(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

constexpr FixedSceneUnitModeDependencies kDefaultDependencies = {
    &default_query_unit_identity,
    &default_set_mode_five,
    &default_query_secondary_identity,
    &default_set_mode_six,
    &unavailable_area_mode,
};

FixedSceneUnitModeDependencies dependencies = kDefaultDependencies;

}  // namespace

FixedSceneUnitModeDependencies&
fixed_scene_unit_mode_dependencies() noexcept {
  return dependencies;
}

void reset_fixed_scene_unit_mode_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall evaluate_fixed_scene_unit_mode_44c658(
    void* receiver, void*) noexcept {
  auto& hooks = fixed_scene_unit_mode_dependencies();
  if (static_cast<std::uint8_t*>(receiver)[1] != 0U) {
    return 1;
  }

  for (std::uint8_t index = 0x23U;; ++index) {
    const auto* record = differential_unit_record_4b2c50(index);
    const auto type = configuration_byte_0c(record);
    if (type == 3U || type == 4U) {
      const auto identity = field_u32_45f670(record);
      if (hooks.query_unit_identity_44f7d0(
              fixed_scene_pointer(), nullptr, identity) != 0U) {
        hooks.set_mode_five_44f840(fixed_scene_pointer(), nullptr, 1U);
        return 1;
      }
    }
    if (index == 0x73U) break;
  }

  if (hooks.evaluate_area_mode_44c8e6(
          receiver, nullptr, 5U, 0U, 0U, 0U, 0U, 0U) == 0U) {
    hooks.set_mode_five_44f840(fixed_scene_pointer(), nullptr, 1U);
    return 1;
  }
  return 0;
}

std::uint32_t __fastcall evaluate_fixed_scene_secondary_mode_44c74d(
    void* receiver, void*) noexcept {
  auto& hooks = fixed_scene_unit_mode_dependencies();
  if (static_cast<std::uint8_t*>(receiver)[1] != 0U) {
    return 1;
  }

  for (std::uint8_t index = 0U;; ++index) {
    const auto* record = differential_unit_record_4b2c50(index);
    const auto type = configuration_byte_0c(record);
    if (type == 3U || type == 4U) {
      const auto identity = field_u32_45f670(record);
      if (hooks.query_secondary_identity_44f860(
              fixed_scene_pointer(), nullptr, identity) != 0U) {
        hooks.set_mode_six_44f880(fixed_scene_pointer(), nullptr, 1U);
        return 1;
      }
    }
    if (index == 0x23U) break;
  }

  if (field_u32_45f670(differential_unit_record_4b2c50(0U)) == 0U) {
    std::uint8_t friendly_count = 0;
    for (std::uint8_t index = 0U;; ++index) {
      const auto type = configuration_byte_0c(
          differential_unit_record_4b2c50(index));
      if (type == 2U || type == 1U) {
        ++friendly_count;
      }
      if (index == 0x0FU) break;
    }
    if (friendly_count == 0U) {
      hooks.set_mode_six_44f880(fixed_scene_pointer(), nullptr, 1U);
      return 1;
    }
    return 0;
  }

  if (hooks.evaluate_area_mode_44c8e6(
          receiver, nullptr, 0U, 0U, 0U, 0U, 0U, 0U) == 0U) {
    hooks.set_mode_six_44f880(fixed_scene_pointer(), nullptr, 1U);
    return 1;
  }
  return 0;
}

}  // namespace caocao::native
