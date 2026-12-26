#include <caocao/native/action_command_dispatch.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_commands.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdio>
#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __fastcall default_select_packed_value(
    void* object, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(object, unused_edx, selector);
}

std::uint8_t __cdecl default_global_status() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

std::uint32_t __fastcall default_validate_configured_identity(
    const void* holder, void* unused_edx) noexcept {
  return validate_unit_identity_in_first_field(holder, unused_edx);
}

std::uint32_t __fastcall default_unit_configuration(
    const void* record, void*) noexcept {
  return configuration_byte_0c(
      static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_unit_identity(
    const void* record, void*) noexcept {
  return field_u32_add_available_actions(record);
}

void __fastcall default_apply_direct(
    void* receiver, void*, std::uint32_t identity,
    std::uint8_t command, std::uint8_t value,
    std::int32_t prepare_visual) noexcept {
  apply_action_command(
      receiver, nullptr, identity, command, value, prepare_visual);
}

void __cdecl default_post_update(std::uint32_t action_index) noexcept {
  toggle_action_selection(action_index);
}

void __fastcall default_apply_area(
    void* receiver, void*, std::uint8_t x_begin, std::uint8_t y_begin,
    std::uint8_t x_end, std::uint8_t y_end, std::uint8_t action_group,
    std::uint8_t command, std::uint8_t value) noexcept {
  scan_action_command_area(
      receiver, nullptr, x_begin, y_begin, x_end, y_end, action_group,
      command, value);
}

constexpr ActionCommandDispatchDependencies kDefaultDependencies = {
    &default_select_packed_value,
    &default_global_status,
    &default_validate_configured_identity,
    &default_unit_configuration,
    &default_unit_identity,
    &default_apply_direct,
    &default_post_update,
    &default_apply_area,
};

ActionCommandDispatchDependencies dependencies = kDefaultDependencies;

std::uint8_t action_group_from_selector(std::uint32_t selector) noexcept {
  switch (selector) {
    case 0: return 0;
    case 1: return 3;
    case 2: return 6;
    default: return 3;
  }
}

}  // namespace

ActionCommandDispatchDependencies&
action_command_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_action_command_dispatch_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_action_command(
    void* const packed_command) noexcept {
  auto& hooks = action_command_dispatch_dependencies();

  const auto type =
      static_cast<std::uint16_t>(hooks.select_packed_value(
          packed_command, nullptr, 0x41U));
  if (type == 0x8000U) return 5;

  auto target = static_cast<std::uint16_t>(hooks.select_packed_value(
      packed_command, nullptr, 2U));
  if (target == 0x8000U) return 5;

  const auto configuration_index = hooks.select_packed_value(
      packed_command, nullptr, 4U);
  if (configuration_index == 0x80000000U) return 5;

  const auto x_begin_raw = hooks.select_packed_value(
      packed_command, nullptr, 4U);
  if (x_begin_raw == 0x80000000U) return 5;

  const auto y_begin_raw = hooks.select_packed_value(
      packed_command, nullptr, 4U);
  if (y_begin_raw == 0x80000000U) return 5;

  const auto x_end_raw = hooks.select_packed_value(
      packed_command, nullptr, 4U);
  if (x_end_raw == 0x80000000U) return 5;

  const auto y_end_raw = hooks.select_packed_value(
      packed_command, nullptr, 4U);
  if (y_end_raw == 0x80000000U) return 5;

  auto action_group = static_cast<std::uint16_t>(
      hooks.select_packed_value(packed_command, nullptr, 3U));
  if (action_group == 0x8000U) return 5;

  const auto command = static_cast<std::uint16_t>(
      hooks.select_packed_value(packed_command, nullptr, 0x2fU));
  if (command == 0x8000U) return 5;

  const auto group_selector = static_cast<std::uint16_t>(
      hooks.select_packed_value(packed_command, nullptr, 0x18U));
  if (group_selector == 0x8000U) return 5;

  const auto value_six_selector = static_cast<std::uint16_t>(
      hooks.select_packed_value(packed_command, nullptr, 0x30U));
  if (value_six_selector == 0x8000U) return 5;

  const auto value_seven = hooks.select_packed_value(
      packed_command, nullptr, 4U);
  if (value_seven == 0x80000000U) return 5;

  const auto value_eight = hooks.select_packed_value(
      packed_command, nullptr, 4U);
  if (value_eight == 0x80000000U) return 5;

  const auto global_status = hooks.global_status();
  if (readable_runtime_trace_enabled() || readable_native_diagnostic_enabled()) {
    std::fprintf(stderr, "action-command-values type=%04x target=%04x config=%08lx xy=%02x,%02x,%02x,%02x group=%04x command=%04x selector=%04x six=%04x seven=%08lx eight=%08lx status=%u\n", static_cast<unsigned int>(type), static_cast<unsigned int>(target), static_cast<unsigned long>(configuration_index), static_cast<unsigned int>(static_cast<std::uint8_t>(x_begin_raw)), static_cast<unsigned int>(static_cast<std::uint8_t>(y_begin_raw)), static_cast<unsigned int>(static_cast<std::uint8_t>(x_end_raw)), static_cast<unsigned int>(static_cast<std::uint8_t>(y_end_raw)), static_cast<unsigned int>(action_group), static_cast<unsigned int>(command), static_cast<unsigned int>(group_selector), static_cast<unsigned int>(value_six_selector), static_cast<unsigned long>(value_seven), static_cast<unsigned long>(value_eight), static_cast<unsigned int>(global_status));
    std::fflush(stderr);
  }
  if (global_status == 0U) return 1;

  std::size_t fixed_global_size = 0;
  if (readable_runtime_trace_enabled() || readable_native_diagnostic_enabled()) {
    std::fprintf(stderr, "action-command-stage=fixed-global\n");
    std::fflush(stderr);
  }
  auto* const fixed_global =
      differential_global_object_dispatch_action_command(fixed_global_size);
  if (readable_runtime_trace_enabled() || readable_native_diagnostic_enabled()) {
    std::fprintf(stderr, "action-command-stage=fixed-global-complete\n");
    std::fflush(stderr);
  }

  if (type == 0U && target >= 0x400U && target <= 0x402U) {
    if (fixed_global != nullptr && fixed_global_size != 0U) {
      target = static_cast<std::uint16_t>(
          hooks.validate_configured_identity(fixed_global, nullptr));
    }
  }

  if (type == 1U) {
    const auto record = differential_unit_record(
        configuration_index);
    if (record == nullptr ||
        hooks.unit_configuration(record, nullptr) != 2U) {
      return 1;
    }
    target = static_cast<std::uint16_t>(
        hooks.unit_identity(record, nullptr));
  }

  if (type == 2U && action_group == 0xffffU) action_group = 6U;

  const auto x_begin = static_cast<std::uint8_t>(x_begin_raw);
  const auto y_begin = static_cast<std::uint8_t>(y_begin_raw);
  const auto x_end = static_cast<std::uint8_t>(x_end_raw);
  const auto y_end = static_cast<std::uint8_t>(y_end_raw);

  if (command != 0xffffU) {
    if (readable_runtime_trace_enabled() || readable_native_diagnostic_enabled()) {
      std::fprintf(stderr, "action-command-stage=primary\n");
      std::fflush(stderr);
    }
    const auto value = action_group_from_selector(group_selector);
    if (type == 2U) {
      hooks.apply_area(fixed_global, nullptr, x_begin, y_begin, x_end, y_end,
                       static_cast<std::uint8_t>(action_group),
                       static_cast<std::uint8_t>(command), value);
    } else {
      hooks.apply_direct(fixed_global, nullptr, target,
                         static_cast<std::uint8_t>(command), value, 1);
      hooks.post_update(target);
    }
  }

  if (value_six_selector != 0xffffU) {
    if (readable_runtime_trace_enabled() || readable_native_diagnostic_enabled()) { std::fprintf(stderr, "action-command-stage=six\n"); std::fflush(stderr); }
    const auto value = static_cast<std::uint8_t>(value_six_selector);
    if (type == 2U) {
      hooks.apply_area(fixed_global, nullptr, x_begin, y_begin, x_end, y_end,
                       static_cast<std::uint8_t>(action_group), 6, value);
    } else {
      hooks.apply_direct(fixed_global, nullptr, target, 6, value, 1);
      hooks.post_update(target);
    }
  }

  if (value_seven != 0U) {
    if (readable_runtime_trace_enabled() || readable_native_diagnostic_enabled()) { std::fprintf(stderr, "action-command-stage=seven\n"); std::fflush(stderr); }
    const auto value = static_cast<std::uint8_t>(value_seven);
    if (type == 2U) {
      hooks.apply_area(fixed_global, nullptr, x_begin, y_begin, x_end, y_end,
                       static_cast<std::uint8_t>(action_group), 7, value);
    } else {
      hooks.apply_direct(fixed_global, nullptr, target, 7, value, 1);
      hooks.post_update(target);
    }
  }

  if (value_eight != 0U) {
    if (readable_runtime_trace_enabled() || readable_native_diagnostic_enabled()) { std::fprintf(stderr, "action-command-stage=eight\n"); std::fflush(stderr); }
    const auto value = static_cast<std::uint8_t>(value_eight);
    if (type == 2U) {
      hooks.apply_area(fixed_global, nullptr, x_begin, y_begin, x_end, y_end,
                       static_cast<std::uint8_t>(action_group), 8, value);
    } else {
      hooks.apply_direct(fixed_global, nullptr, target, 8, value, 1);
      hooks.post_update(target);
    }
  }

  if (readable_runtime_trace_enabled() || readable_native_diagnostic_enabled()) {
    std::fprintf(stderr, "action-command-stage=complete\n");
    std::fflush(stderr);
  }
  return 1;
}

}  // namespace caocao::native
