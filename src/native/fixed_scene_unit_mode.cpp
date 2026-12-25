#include <caocao/native/fixed_scene_unit_mode.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/sequence_runtime.hpp>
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
  return query_word_bit_default_query_unit_identity(
      fixed_scene_state().data(),
      static_cast<std::uint16_t>(identity));
}

std::uint32_t __fastcall default_query_secondary_identity(
    void*, void*, std::uint32_t identity) noexcept {
  return query_word_bit_default_query_secondary_identity(
      fixed_scene_state().data(),
      static_cast<std::uint16_t>(identity));
}

void __fastcall default_set_mode_five(
    void*, void*, std::uint32_t value) noexcept {
  copy_indexed_mode5(
      fixed_scene_pointer(), nullptr, value);
}

void __fastcall default_set_mode_six(
    void*, void*, std::uint32_t value) noexcept {
  copy_indexed_mode6(
      fixed_scene_pointer(), nullptr, value);
}

std::uint8_t __fastcall default_area_mode(
    void* receiver, void* unused_edx, std::uint32_t mode,
    std::uint32_t second, std::uint32_t third, std::uint32_t fourth,
    std::uint32_t maximum_x, std::uint32_t maximum_y) noexcept {
  return count_sequence_area(
      receiver, unused_edx, mode, second, third, fourth,
      maximum_x, maximum_y);
}

constexpr FixedSceneUnitModeDependencies kDefaultDependencies = {
    &default_query_unit_identity,
    &default_set_mode_five,
    &default_query_secondary_identity,
    &default_set_mode_six,
    &default_area_mode,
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

std::uint32_t __fastcall evaluate_fixed_scene_unit_mode(
    void* receiver, void*) noexcept {
  auto& hooks = fixed_scene_unit_mode_dependencies();
  if (static_cast<std::uint8_t*>(receiver)[1] != 0U) {
    return 1;
  }

  for (std::uint8_t index = 0x23U;; ++index) {
    const auto* record = differential_unit_record(index);
    const auto type = configuration_byte_0c(record);
    if (type == 3U || type == 4U) {
      const auto identity = field_u32_add_available_actions(record);
      if (hooks.query_unit_identity(
              fixed_scene_pointer(), nullptr, identity) != 0U) {
        hooks.set_mode_five(fixed_scene_pointer(), nullptr, 1U);
        return 1;
      }
    }
    if (index == 0x73U) break;
  }

  if (hooks.evaluate_area_mode(
          receiver, nullptr, 5U, 0U, 0U, 0U, 0U, 0U) == 0U) {
    hooks.set_mode_five(fixed_scene_pointer(), nullptr, 1U);
    return 1;
  }
  return 0;
}

std::uint32_t __fastcall evaluate_fixed_scene_secondary_mode(
    void* receiver, void*) noexcept {
  auto& hooks = fixed_scene_unit_mode_dependencies();
  if (static_cast<std::uint8_t*>(receiver)[1] != 0U) {
    return 1;
  }

  for (std::uint8_t index = 0U;; ++index) {
    const auto* record = differential_unit_record(index);
    const auto type = configuration_byte_0c(record);
    if (type == 3U || type == 4U) {
      const auto identity = field_u32_add_available_actions(record);
      if (hooks.query_secondary_identity(
              fixed_scene_pointer(), nullptr, identity) != 0U) {
        hooks.set_mode_six(fixed_scene_pointer(), nullptr, 1U);
        return 1;
      }
    }
    if (index == 0x23U) break;
  }

  if (field_u32_add_available_actions(differential_unit_record(0U)) == 0U) {
    std::uint8_t friendly_count = 0;
    for (std::uint8_t index = 0U;; ++index) {
      const auto type = configuration_byte_0c(
          differential_unit_record(index));
      if (type == 2U || type == 1U) {
        ++friendly_count;
      }
      if (index == 0x0FU) break;
    }
    if (friendly_count == 0U) {
      hooks.set_mode_six(fixed_scene_pointer(), nullptr, 1U);
      return 1;
    }
    return 0;
  }

  if (hooks.evaluate_area_mode(
          receiver, nullptr, 0U, 0U, 0U, 0U, 0U, 0U) == 0U) {
    hooks.set_mode_six(fixed_scene_pointer(), nullptr, 1U);
    return 1;
  }
  return 0;
}

}  // namespace caocao::native
