#include <caocao/native/action_command_handlers.hpp>

#include <caocao/native/dialog_text.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/wrapper_helpers.hpp>

namespace caocao::native {
namespace {

std::uint32_t __fastcall default_parse(
    void* object, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value_4183f7(object, unused_edx, selector);
}

std::uint8_t __cdecl default_mode_is_three() noexcept {
  return global_byte_4ac63c_equals_3_40b922() ? 1U : 0U;
}

void __fastcall default_store_condition_byte_04(
    void*, void*, std::uint32_t value) noexcept {
  set_configuration_byte_04(fixed_condition_state_4b3d08(), value);
}

void __fastcall default_store_condition_byte_01(
    void*, void*, std::uint32_t value) noexcept {
  store_u8_40be20(fixed_condition_state_4b3d08(), value);
}

void __fastcall default_store_condition_byte_11(
    void*, void*, std::uint32_t value) noexcept {
  set_configuration_byte_11(fixed_condition_state_4b3d08(), value);
}

void __cdecl default_wait_delay(std::uint32_t amount) noexcept {
  wait_for_optional_delay_42c522(static_cast<std::int32_t>(amount));
}

void default_store_indexed_dword(
    void* object, std::uint32_t index, std::uint32_t value) noexcept {
  store_indexed_u32_4184d1(object, index, value);
}

void __cdecl default_reset_status_objects() noexcept {
  reset_game_status_objects_426bd5();
}

constexpr ActionCommandHandlerDependencies kDefaultDependencies = {
    &default_parse,
    &default_mode_is_three,
    &default_store_condition_byte_01,
    &default_store_condition_byte_04,
    &default_store_condition_byte_11,
    &default_wait_delay,
    &default_store_indexed_dword,
    &default_reset_status_objects,
};

ActionCommandHandlerDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionCommandHandlerDependencies&
action_command_handler_dependencies() noexcept {
  return dependencies;
}

void reset_action_command_handler_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl sequence_command_mode_byte_match_4116ee(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 0x48U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  if (hooks.mode_is_three() == 0U) return 0U;
  return field_u8_41c330(fixed_condition_state_4b3d08()) ==
                 static_cast<std::uint8_t>(value)
             ? 1U
             : 0U;
}

std::uint32_t __cdecl sequence_command_index_predicate_pairs_4117a1(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  std::uint32_t result = 1U;
  auto count = hooks.parse(packed_command, nullptr, 0x35U);
  if (static_cast<std::uint16_t>(count) == 0x8000U) return 5U;
  for (std::uint32_t index = 0;
       index < static_cast<std::uint16_t>(count); ++index) {
    const auto operand = hooks.parse(packed_command, nullptr, 1U);
    if (static_cast<std::uint16_t>(operand) == 0x8000U) return 5U;
    result &= indexed_u32_nonzero_4184b2(
                  packed_command, static_cast<std::uint16_t>(operand)) != 0U
                  ? 1U
                  : 0U;
  }

  count = hooks.parse(packed_command, nullptr, 0x35U);
  if (static_cast<std::uint16_t>(count) == 0x8000U) return 5U;
  for (std::uint32_t index = 0;
       index < static_cast<std::uint16_t>(count); ++index) {
    const auto operand = hooks.parse(packed_command, nullptr, 1U);
    if (static_cast<std::uint16_t>(operand) == 0x8000U) return 5U;
    result &= indexed_u32_nonzero_4184b2(
                  packed_command, static_cast<std::uint16_t>(operand)) == 0U
                  ? 1U
                  : 0U;
  }
  return result;
}

std::uint32_t __cdecl compare_sequence_global_value_4118d4(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto source = hooks.parse(packed_command, nullptr, 0x28U);
  if (static_cast<std::uint16_t>(source) == 0x8000U) return 5U;

  const auto right = hooks.parse(packed_command, nullptr, 4U);
  if (right == 0x80000000U) return 5U;

  const auto comparison = hooks.parse(packed_command, nullptr, 0x24U);
  if (static_cast<std::uint16_t>(comparison) == 0x8000U) return 5U;

  std::uint32_t value = 0;
  const auto selector = static_cast<std::uint16_t>(source);
  const auto* const state = global_state_4b0770();
  if (selector == 0U) {
    value = field_u32_40e1d0(state);
  } else if (selector == 1U) {
    value = unsigned_byte_half_40d28f(state);
  } else if (selector == 2U) {
    value = configuration_byte_12(state);
  }

  switch (static_cast<std::uint16_t>(comparison)) {
    case 0: return value >= right ? 1U : 0U;
    case 1: return value < right ? 1U : 0U;
    default: return value == right ? 1U : 0U;
  }
}

std::uint32_t __cdecl compare_sequence_indexed_value_4119e7(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto expected = hooks.parse(packed_command, nullptr, 2U);
  if (static_cast<std::uint16_t>(expected) == 0x8000U) return 5U;
  if ((field_u16_42a910(global_state_4b0770()) & 0x20U) == 0U) return 0U;

  std::uint32_t value = 0;
  copy_indexed_table_value_41004d(
      packed_command, nullptr, 1U, &value, sizeof(value));
  return static_cast<std::uint16_t>(value) ==
                 static_cast<std::uint16_t>(expected)
             ? 1U
             : 0U;
}

std::uint32_t __cdecl compare_sequence_command_dword_411fa5(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 4U);
  if (value == 0x80000000U) return 5U;
  return value == field_u32_418504(packed_command) ? 1U : 0U;
}

std::uint32_t __cdecl validate_sequence_text_operand_411fdc(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  return hooks.parse(packed_command, nullptr, 5U) == 0x80000000U ? 5U : 1U;
}

std::uint32_t __cdecl store_sequence_command_predicate_4142b2(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto index = hooks.parse(packed_command, nullptr, 4U);
  if (index == 0x80000000U) return 5U;
  const auto value = hooks.parse(packed_command, nullptr, 0x27U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  store_indexed_u32_4184d1(
      packed_command, index, static_cast<std::uint16_t>(value) != 0U ? 1U : 0U);
  return 1U;
}
std::uint32_t __cdecl apply_sequence_dialog_word_41431e(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 0x2EU);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  (void)set_dialog_action_word_42c858(
      static_cast<std::uint16_t>(value));
  return 1U;
}

std::uint32_t __cdecl store_sequence_command_dword_414361(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 0x36U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  store_u32_418518(packed_command, static_cast<std::uint16_t>(value));
  return 1U;
}

std::uint32_t __cdecl parse_condition_byte_04_414ec4(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 0x22U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  hooks.store_condition_byte_04(nullptr, nullptr, value);
  return 1U;
}

std::uint32_t __cdecl parse_condition_byte_11_414f03(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 0x47U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  hooks.store_condition_byte_11(nullptr, nullptr, value);
  return 1U;
}

std::uint32_t __cdecl store_mode_gated_condition_byte_455ffd(
    std::uint8_t value) noexcept {
  auto& hooks = action_command_handler_dependencies();
  if (hooks.mode_is_three() == 0U) return 0xffffffffU;
  hooks.store_condition_byte_01(nullptr, nullptr, value);
  return 1U;
}

std::uint32_t __cdecl store_condition_byte_two_415795() noexcept {
  (void)store_mode_gated_condition_byte_455ffd(2U);
  return 1U;
}

std::uint32_t __cdecl store_condition_byte_three_415890() noexcept {
  (void)store_mode_gated_condition_byte_455ffd(3U);
  return 1U;
}

std::uint32_t __cdecl clear_indexed_command_dwords_415ad7(
    void* const object) noexcept {
  auto& hooks = action_command_handler_dependencies();
  for (std::uint32_t index = 0; index < 0x100U; ++index) {
    hooks.store_indexed_dword(object, index, 0U);
  }
  return 1U;
}

std::uint32_t __cdecl parse_delay_dword_415b0f(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 4U);
  if (value == 0x80000000U) return 5U;
  hooks.wait_delay(value);
  return 1U;
}

std::uint32_t __cdecl parse_status_reset_word_415c67(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 0x37U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  hooks.reset_status_objects();
  set_configuration_byte_07(global_state_4b0770(), value);
  return 9U;
}

}  // namespace caocao::native
