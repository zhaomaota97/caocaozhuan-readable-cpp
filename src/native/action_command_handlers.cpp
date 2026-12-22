#include <caocao/native/action_command_handlers.hpp>

#include <caocao/native/item_card_overlay.hpp>

#include <caocao/native/action_search.hpp>
#include <caocao/native/dialog_pause_layout.hpp>
#include <caocao/native/dialog_text.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/status_records.hpp>
#include <caocao/native/text_scanning.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>

namespace caocao::native {
namespace {

std::uint32_t __fastcall default_parse(
    void* object, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(object, unused_edx, selector);
}

std::uint8_t __cdecl default_mode_is_three() noexcept {
  return global_byte_4ac63c_equals_3() ? 1U : 0U;
}

void __fastcall default_store_condition_byte_04(
    void*, void*, std::uint32_t value) noexcept {
  set_configuration_byte_04(fixed_condition_state(), value);
}

void __fastcall default_store_condition_byte_01(
    void*, void*, std::uint32_t value) noexcept {
  store_u8_default_store_condition_byte_01(fixed_condition_state(), value);
}

void __fastcall default_store_condition_byte_11(
    void*, void*, std::uint32_t value) noexcept {
  set_configuration_byte_11(fixed_condition_state(), value);
}

void __cdecl default_wait_delay(std::uint32_t amount) noexcept {
  wait_for_optional_delay(static_cast<std::int32_t>(amount));
}

void default_store_indexed_dword(
    void* object, std::uint32_t index, std::uint32_t value) noexcept {
  store_indexed_u32_default_store_indexed_dword(object, index, value);
}

void __cdecl default_reset_status_objects() noexcept {
  reset_game_status_objects();
}

std::uint32_t __cdecl default_search_actions(
    std::uint32_t first, std::uint32_t second,
    std::int32_t direct) noexcept {
  return find_action_target_relation(first, second, direct);
}

std::uint8_t __cdecl default_target_matches(
    std::uint32_t selector, std::uint8_t x,
    std::uint8_t y) noexcept {
  return map_tile_matches_action_target(selector, x, y);
}

std::uint32_t __cdecl default_configure_status(
    std::uint16_t identifier, std::uint16_t first,
    std::uint16_t second) noexcept {
  return configure_status_record(
      static_cast<std::int16_t>(identifier),
      static_cast<std::int16_t>(first),
      static_cast<std::int16_t>(second));
}

std::uint8_t* __cdecl default_copy_text(
    std::uint8_t* output, const std::uint8_t* source) noexcept {
  return copy_text_until_line_marker(nullptr, output, source);
}

std::uint32_t __cdecl default_runtime_text(
    std::uint32_t level, const char* text) noexcept {
  using RawEntry = std::uint32_t(__cdecl*)(std::int32_t, const char*);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0042F699U))(
      static_cast<std::int32_t>(level), text);
}

std::uint32_t __cdecl default_display_text(
    const std::uint8_t* text, std::uint32_t first,
    std::uint32_t second) noexcept {
  using RawEntry = std::uint32_t(__cdecl*)(
      const std::uint8_t*, std::uint32_t, std::uint32_t);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0042D5F1U))(text, first, second);
}

void __cdecl default_transform_notice_text(const char* text) noexcept {
  using RawEntry = void(__cdecl*)(const char*);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0040BB78U))(text);
}

void __cdecl default_transform_dialog_text(const char* text) noexcept {
  using RawEntry = void(__cdecl*)(const char*);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0040BB48U))(text);
}

std::uint32_t __cdecl default_target_rectangle_matches(
    std::uint32_t selector, std::uint8_t first_x, std::uint8_t first_y,
    std::uint8_t second_x, std::uint8_t second_y) noexcept {
  return rectangle_contains_action_target(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B5DF0U)),
      nullptr, selector, first_x, first_y, second_x, second_y);
}

void __cdecl default_call_fixed_action_command_handlers_slot_1() noexcept {
  using RawEntry = void(__fastcall*)(void*, void*);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x0044C658U))(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B3D08U)),
      nullptr);
}

void __cdecl default_call_fixed_action_command_handlers_slot_2() noexcept {
  using RawEntry = void(__fastcall*)(void*, void*);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x0044C74DU))(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B3D08U)),
      nullptr);
}

void __cdecl default_clear_fixed() noexcept {
  using RawEntry = void(__fastcall*)(void*, void*);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x0044BAC2U))(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B3D08U)),
      nullptr);
}

void __cdecl default_apply_fixed_4b3d08_text(
    const char* text) noexcept {
  using RawEntry = void(__fastcall*)(void*, void*, const char*);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x0044BD27U))(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B3D08U)),
      nullptr, text);
}

void __cdecl default_set_scenario_mode(std::uint32_t value) noexcept {
  using RawEntry = void(__cdecl*)(std::uint32_t);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0042F754U))(value);
}

void __cdecl default_release_fixed_action_command_handlers_slot_1(
    std::uint32_t value) noexcept {
  using RawEntry = void(__fastcall*)(void*, void*, std::uint32_t);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x00433070U))(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B2B98U)),
      nullptr, value);
}

void __cdecl default_release_fixed_action_command_handlers_slot_2(
    std::uint32_t value) noexcept {
  draw_pause_record_transition(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B3C80U)),
      nullptr, value);
}

void __cdecl default_finalize_fixed() noexcept {
  finalize_dialog_pause_layout(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B3C80U)),
      nullptr);
}

void __cdecl default_restore_fixed() noexcept {
  restore_pause_screen(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B3C80U)),
      nullptr);
}

std::uint8_t* __cdecl default_copy_text_to_fixed(
    const std::uint8_t* source) noexcept {
  using RawEntry = std::uint8_t*(__fastcall*)(
      void*, void*, std::uint8_t*, const std::uint8_t*);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x004179A5U))(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x00492F90U)),
      nullptr,
      reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(0x00496CA0U)),
      source);
}

void __cdecl default_cleanup_inactive_units() noexcept {
  using RawEntry = void(__fastcall*)(void*, void*);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0044CC03U))(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B3D08U)),
      nullptr);
}

void __cdecl default_render_status() noexcept {
  using RawEntry = std::uint32_t(__cdecl*)();
  (void)reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00428B11U))();
}

void __cdecl default_fade_palette() noexcept {
  using RawEntry = void(__cdecl*)();
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0041E405U))();
}

void __cdecl default_configure_fixed(
    std::uint32_t first, std::uint32_t second) noexcept {
  using RawEntry = void(__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x0045503FU))(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B4250U)),
      nullptr, first, second);
}

void __cdecl default_apply_fixed_window_value(
    std::uint32_t first, std::uint32_t second) noexcept {
  using RawEntry = void(__cdecl*)(std::uint32_t, std::uint32_t);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x0041A1B0U))(
      first, second);
}

void __cdecl default_select_runtime_mode(
    std::uint32_t value) noexcept {
  using RawEntry = void(__cdecl*)(std::uint32_t);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x0042B7C6U))(
      value);
}

void __cdecl default_select_fixed_direct_sound(
    std::uint32_t first, std::uint32_t second) noexcept {
  using RawEntry = void(__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x00474A07U))(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B69B0U)),
      nullptr, first, second);
}

void __cdecl default_apply_fixed_4b3c80_pair(
    std::uint32_t first, std::uint32_t second) noexcept {
  using RawEntry = void(__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x00448524U))(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B3C80U)),
      nullptr, first, second);
}

void __cdecl default_build_pause_pair(
    std::uint32_t first, std::uint32_t second) noexcept {
  build_dialog_pause_pair(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B3C80U)),
      nullptr, first, second);
}

void __cdecl default_apply_action_record_byte(
    std::uint32_t index, std::uint32_t value) noexcept {
  using RawEntry = void(__fastcall*)(
      void*, void*, std::uint32_t);
  const auto record = static_cast<std::uintptr_t>(0x004A1B68U) +
      static_cast<std::uint16_t>(index) * 0x48U;
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x00418C50U))(
      reinterpret_cast<void*>(record), nullptr, value);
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
    &default_search_actions,
    &default_target_matches,
    &default_configure_status,
    &default_copy_text,
    &default_runtime_text,
    &default_display_text,
    &default_transform_notice_text,
    &default_transform_dialog_text,
    &default_target_rectangle_matches,
    &default_call_fixed_action_command_handlers_slot_1,
    &default_call_fixed_action_command_handlers_slot_2,
    &default_clear_fixed,
    &default_apply_fixed_4b3d08_text,
    &default_set_scenario_mode,
    &default_release_fixed_action_command_handlers_slot_1,
    &default_release_fixed_action_command_handlers_slot_2,
    &default_finalize_fixed,
    &default_restore_fixed,
    &default_copy_text_to_fixed,
    &default_cleanup_inactive_units,
    &default_render_status,
    &default_fade_palette,
    &default_configure_fixed,
    &default_apply_fixed_window_value,
    &default_select_runtime_mode,
    &default_select_fixed_direct_sound,
    &default_apply_fixed_4b3c80_pair,
    &default_build_pause_pair,
    &default_apply_action_record_byte,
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

std::uint32_t __cdecl sequence_command_mode_byte_match(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 0x48U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  if (hooks.mode_is_three() == 0U) return 0U;
  return field_u8_default_action_mode(fixed_condition_state()) ==
                 static_cast<std::uint8_t>(value)
             ? 1U
             : 0U;
}

std::uint32_t __cdecl compare_sequence_runtime_word(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto expected = hooks.parse(packed_command, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(expected) == 0x8000U) return 5U;
  const auto actual = hooks.runtime_text(
      1U, reinterpret_cast<const char*>(
              static_cast<std::uintptr_t>(0x0048B3ACU)));
  return static_cast<std::uint16_t>(actual) ==
                 static_cast<std::uint16_t>(expected)
             ? 1U
             : 0U;
}

std::uint32_t __cdecl sequence_command_index_predicate_pairs(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  std::uint32_t result = 1U;
  auto count = hooks.parse(packed_command, nullptr, 0x35U);
  if (static_cast<std::uint16_t>(count) == 0x8000U) return 5U;
  for (std::uint32_t index = 0;
       index < static_cast<std::uint16_t>(count); ++index) {
    const auto operand = hooks.parse(packed_command, nullptr, 1U);
    if (static_cast<std::uint16_t>(operand) == 0x8000U) return 5U;
    result &= indexed_u32_nonzero(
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
    result &= indexed_u32_nonzero(
                  packed_command, static_cast<std::uint16_t>(operand)) == 0U
                  ? 1U
                  : 0U;
  }
  return result;
}

std::uint32_t __cdecl compare_sequence_global_value(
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
  const auto* const state = global_state();
  if (selector == 0U) {
    value = read_available_action_value(state);
  } else if (selector == 1U) {
    value = unsigned_byte_half(state);
  } else if (selector == 2U) {
    value = configuration_byte_12(state);
  }

  switch (static_cast<std::uint16_t>(comparison)) {
    case 0: return value >= right ? 1U : 0U;
    case 1: return value < right ? 1U : 0U;
    default: return value == right ? 1U : 0U;
  }
}

std::uint32_t __cdecl compare_sequence_indexed_value(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto expected = hooks.parse(packed_command, nullptr, 2U);
  if (static_cast<std::uint16_t>(expected) == 0x8000U) return 5U;
  if ((field_u16_compare_session_mode0(global_state()) & 0x20U) == 0U) return 0U;

  std::uint32_t value = 0;
  copy_indexed_table_value(
      packed_command, nullptr, 1U, &value, sizeof(value));
  return static_cast<std::uint16_t>(value) ==
                 static_cast<std::uint16_t>(expected)
             ? 1U
             : 0U;
}

std::uint32_t __cdecl sequence_action_search(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto first = hooks.parse(packed_command, nullptr, 2U);
  if (static_cast<std::uint16_t>(first) == 0x8000U) return 5U;
  const auto second = hooks.parse(packed_command, nullptr, 2U);
  if (static_cast<std::uint16_t>(second) == 0x8000U) return 5U;
  const auto direct = hooks.parse(packed_command, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(direct) == 0x8000U) return 5U;

  const auto first_unit = static_cast<std::uint16_t>(first);
  const auto second_unit = static_cast<std::uint16_t>(second);
  if (first_unit == 0xffffU || second_unit == 0xffffU) return 0U;
  if (global_byte_4ac63c_equals_3() == 0U) return 0U;

  const auto direct_match = static_cast<std::int32_t>(
      static_cast<std::uint16_t>(direct) == 0xffffU
          ? 0U
          : static_cast<std::uint16_t>(direct));
  return hooks.search_actions(first_unit, second_unit, direct_match) != 0U
             ? 1U
             : 0U;
}

std::uint32_t __cdecl sequence_action_target_match(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto selector = hooks.parse(packed_command, nullptr, 2U);
  if (static_cast<std::uint16_t>(selector) == 0x8000U) return 5U;
  const auto x = hooks.parse(packed_command, nullptr, 4U);
  if (x == 0x80000000U) return 5U;
  const auto y = hooks.parse(packed_command, nullptr, 4U);
  if (y == 0x80000000U) return 5U;
  if (global_byte_4ac63c_equals_3() == 0U) return 0U;

  const auto value = static_cast<std::uint16_t>(selector);
  if (value > 0x200U && (value < 0x400U || value > 0x402U)) return 0U;
  return hooks.target_matches(
             value, static_cast<std::uint8_t>(x),
             static_cast<std::uint8_t>(y)) != 0U
             ? 1U
             : 0U;
}

std::uint32_t __cdecl sequence_action_rectangle_match(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto selector = hooks.parse(packed_command, nullptr, 2U);
  if (static_cast<std::uint16_t>(selector) == 0x8000U) return 5U;
  const auto first_x = hooks.parse(packed_command, nullptr, 4U);
  if (first_x == 0x80000000U) return 5U;
  const auto first_y = hooks.parse(packed_command, nullptr, 4U);
  if (first_y == 0x80000000U) return 5U;
  const auto second_x = hooks.parse(packed_command, nullptr, 4U);
  if (second_x == 0x80000000U) return 5U;
  const auto second_y = hooks.parse(packed_command, nullptr, 4U);
  if (second_y == 0x80000000U) return 5U;

  if (hooks.mode_is_three() == 0U) return 0U;
  const auto low_selector = static_cast<std::uint16_t>(selector);
  if (low_selector > 0x200U &&
      (low_selector < 0x400U || low_selector > 0x402U)) {
    return 0U;
  }
  return hooks.target_rectangle_matches(
             low_selector, static_cast<std::uint8_t>(first_x),
             static_cast<std::uint8_t>(first_y),
             static_cast<std::uint8_t>(second_x),
             static_cast<std::uint8_t>(second_y)) != 0U
             ? 1U
             : 0U;
}

std::uint32_t __cdecl compare_sequence_command_dword(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 4U);
  if (value == 0x80000000U) return 5U;
  return value == field_u32_compare_sequence_command_dword(packed_command) ? 1U : 0U;
}

std::uint32_t __cdecl validate_sequence_text_operand(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  return hooks.parse(packed_command, nullptr, 5U) == 0x80000000U ? 5U : 1U;
}

std::uint32_t __cdecl store_sequence_command_predicate(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto index = hooks.parse(packed_command, nullptr, 4U);
  if (index == 0x80000000U) return 5U;
  const auto value = hooks.parse(packed_command, nullptr, 0x27U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  store_indexed_u32_default_store_indexed_dword(
      packed_command, index, static_cast<std::uint16_t>(value) != 0U ? 1U : 0U);
  return 1U;
}
std::uint32_t __cdecl apply_sequence_dialog_word(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 0x2EU);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  (void)set_dialog_action_word(
      static_cast<std::uint16_t>(value));
  return 1U;
}

std::uint32_t __cdecl store_sequence_command_dword(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 0x36U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  store_u32_store_sequence_command_dword(packed_command, static_cast<std::uint16_t>(value));
  return 1U;
}

std::uint32_t __cdecl present_sequence_text(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto source = hooks.parse(packed_command, nullptr, 5U);
  if (source == 0x80000000U) return 5U;
  std::array<std::uint8_t, 0x404> text{};
  hooks.copy_text(text.data(),
                  reinterpret_cast<const std::uint8_t*>(
                      static_cast<std::uintptr_t>(source)));
  (void)hooks.runtime_text(
      2U, reinterpret_cast<const char*>(text.data()));
  return 1U;
}

std::uint32_t __cdecl present_sequence_wrapped_text(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto source = hooks.parse(packed_command, nullptr, 5U);
  if (source == 0x80000000U) return 5U;
  std::array<std::uint8_t, 0x404> text{};
  hooks.copy_text(text.data(),
                  reinterpret_cast<const std::uint8_t*>(
                      static_cast<std::uintptr_t>(source)));
  (void)hooks.display_text(text.data(), 0xffffU, 0x20U);
  return 1U;
}

std::uint32_t __cdecl present_sequence_notice_text(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto source = hooks.parse(packed_command, nullptr, 5U);
  if (source == 0x80000000U) return 5U;
  std::array<std::uint8_t, 0x404> text{};
  hooks.copy_text(text.data(),
                  reinterpret_cast<const std::uint8_t*>(
                      static_cast<std::uintptr_t>(source)));
  hooks.transform_notice_text(
      reinterpret_cast<const char*>(text.data()));
  return 1U;
}

std::uint32_t __cdecl present_sequence_dialog_text(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto source = hooks.parse(packed_command, nullptr, 5U);
  if (source == 0x80000000U) return 5U;
  hooks.transform_dialog_text(
      reinterpret_cast<const char*>(
          static_cast<std::uintptr_t>(source)));
  return 1U;
}

std::uint32_t __cdecl configure_status_position(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto identifier = hooks.parse(packed_command, nullptr, 2U);
  if (static_cast<std::uint16_t>(identifier) == 0x8000U) return 5U;
  const auto x = hooks.parse(packed_command, nullptr, 0x0dU);
  if (static_cast<std::uint16_t>(x) == 0x8000U) return 5U;
  const auto y = hooks.parse(packed_command, nullptr, 0x2bU);
  if (static_cast<std::uint16_t>(y) == 0x8000U) return 5U;

  const auto tagged = static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(identifier) | 0x1000U);
  (void)hooks.configure_status(
      tagged, static_cast<std::uint16_t>(x),
      static_cast<std::uint16_t>(y));
  return 1U;
}

std::uint32_t __cdecl configure_status_position_without_y(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto identifier = hooks.parse(packed_command, nullptr, 2U);
  if (static_cast<std::uint16_t>(identifier) == 0x8000U) return 5U;
  const auto x = hooks.parse(packed_command, nullptr, 0x0dU);
  if (static_cast<std::uint16_t>(x) == 0x8000U) return 5U;

  const auto tagged = static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(identifier) | 0x1000U);
  (void)hooks.configure_status(
      tagged, static_cast<std::uint16_t>(x), 0xffffU);
  return 1U;
}

std::uint32_t __cdecl reset_status_objects_command() noexcept {
  action_command_handler_dependencies().reset_status_objects();
  return 1U;
}

std::uint32_t __cdecl compare_unit_configuration_byte(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto unit = hooks.parse(packed_command, nullptr, 2U);
  if (static_cast<std::uint16_t>(unit) == 0x8000U) return 5U;
  const auto expected = hooks.parse(packed_command, nullptr, 0x0eU);
  if (static_cast<std::uint16_t>(expected) == 0x8000U) return 5U;
  const auto non_matching_result =
      hooks.parse(packed_command, nullptr, 0x3aU);
  if (static_cast<std::uint16_t>(non_matching_result) == 0x8000U) return 5U;

  const auto* const record = differential_action_record(
      static_cast<std::uint16_t>(unit));
  const bool matches =
      configuration_byte_2a(record) == static_cast<std::uint16_t>(expected);
  const bool requested =
      static_cast<std::uint16_t>(non_matching_result) != 0U;
  return matches == requested ? 1U : 0U;
}

std::uint32_t __cdecl call_fixed_state_and_compare_five(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  hooks.call_fixed_action_command_handler_dependencies_slot_1();
  std::uint32_t value = 0;
  copy_indexed_table_value(
      packed_command, nullptr, 5U, &value, sizeof(value));
  return value == 1U ? 1U : 0U;
}

std::uint32_t __cdecl call_fixed_state_and_compare_six(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  hooks.call_fixed_action_command_handler_dependencies_slot_2();
  std::uint32_t value = 0;
  copy_indexed_table_value(
      packed_command, nullptr, 6U, &value, sizeof(value));
  return value == 1U ? 1U : 0U;
}

std::uint32_t __cdecl copy_sequence_text_to_fixed(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto source = hooks.parse(packed_command, nullptr, 5U);
  if (source == 0x80000000U) return 5U;
  (void)hooks.copy_text_to_fixed(
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(source)));
  return 1U;
}

std::uint32_t __cdecl apply_fixed_state_text_in_mode_three(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto source = hooks.parse(packed_command, nullptr, 5U);
  if (source == 0x80000000U) return 5U;
  if (hooks.mode_is_three() != 0U) {
    hooks.apply_fixed_4b3d08_text(
        reinterpret_cast<const char*>(
            static_cast<std::uintptr_t>(source)));
  }
  return 1U;
}

std::uint32_t __cdecl set_scenario_mode_main(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 0x1bU);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  hooks.set_scenario_mode_action_command_handler_dependencies(
      static_cast<std::uint16_t>(value));
  return 1U;
}

std::uint32_t __cdecl release_indexed_fixed_entries(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 2U);
  const auto index = static_cast<std::uint16_t>(value);
  if (index == 0x8000U) return 5U;
  if (index >= 0x200U) return 0U;
  hooks.release_fixed_action_command_handler_dependencies_slot_1(index);
  return 1U;
}

std::uint32_t __cdecl release_fixed_entry(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  hooks.release_fixed_action_command_handler_dependencies_slot_2(
      static_cast<std::uint16_t>(value));
  return 1U;
}

std::uint32_t __cdecl finalize_fixed_command_state() noexcept {
  action_command_handler_dependencies().finalize_fixed_action_command_handler_dependencies();
  return 1U;
}

std::uint32_t __cdecl restore_fixed_command_state() noexcept {
  action_command_handler_dependencies().restore_fixed();
  return 1U;
}

std::uint32_t __cdecl cleanup_inactive_units_in_mode_three() noexcept {
  auto& hooks = action_command_handler_dependencies();
  if (hooks.mode_is_three() != 0U) {
    hooks.cleanup_inactive_units();
  }
  return 1U;
}

std::uint32_t __cdecl clear_fixed_command_state() noexcept {
  action_command_handler_dependencies().clear_fixed_action_command_handler_dependencies();
  return 1U;
}

std::uint32_t __cdecl render_status_in_mode_two() noexcept {
  auto& hooks = action_command_handler_dependencies();
  if (read_global_byte_render_status_in_mode_two() == 2U) {
    hooks.render_status_action_command_handler_dependencies();
  } else {
    hooks.fade_palette();
  }
  return 1U;
}

std::uint32_t __cdecl configure_fixed_pair(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto first = hooks.parse(packed_command, nullptr, 4U);
  if (first == 0x80000000U) return 5U;
  const auto second = hooks.parse(packed_command, nullptr, 4U);
  if (second == 0x80000000U) return 5U;
  hooks.configure_fixed(
      static_cast<std::uint8_t>(first),
      static_cast<std::uint8_t>(second));
  return 1U;
}

std::uint32_t __cdecl apply_runtime_mode_value(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 0x12U);
  const auto mode = static_cast<std::uint16_t>(value);
  if (mode == 0x8000U) return 5U;
  if (mode < 3U) {
    hooks.apply_fixed_window_value(mode, 1U);
  }
  hooks.select_runtime_mode(mode);
  return 1U;
}

std::uint32_t __cdecl select_fixed_direct_sound_main(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto first = hooks.parse(packed_command, nullptr, 0x1eU);
  if (static_cast<std::uint16_t>(first) == 0x8000U) return 5U;
  const auto second = hooks.parse(packed_command, nullptr, 4U);
  if (second == 0x80000000U) return 5U;
  hooks.select_fixed_direct_sound_action_command_handler_dependencies(
      static_cast<std::uint16_t>(first), second);
  return 1U;
}

std::uint32_t __cdecl apply_fixed_command_pair(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto first = hooks.parse(packed_command, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(first) == 0x8000U) return 5U;
  const auto second = hooks.parse(packed_command, nullptr, 0x4cU);
  if (static_cast<std::uint16_t>(second) == 0x8000U) return 5U;
  hooks.apply_fixed_4b3c80_pair(
      static_cast<std::uint16_t>(first),
      static_cast<std::uint8_t>(second));
  return 1U;
}

std::uint32_t __cdecl request_dialog_pause_actions(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto first = hooks.parse(packed_command, nullptr, 2U);
  if (static_cast<std::uint16_t>(first) == 0x8000U) return 5U;

  const auto second = hooks.parse(packed_command, nullptr, 2U);
  if (static_cast<std::uint16_t>(second) == 0x8000U) return 5U;

  const auto first_word = static_cast<std::uint16_t>(first);
  const auto second_word = static_cast<std::uint16_t>(second);
  if (first_word >= 0x200U || second_word >= 0x200U ||
      first_word == second_word) {
    return 0U;
  }

  hooks.build_pause_pair(first_word, second_word);
  return 1U;
}

std::uint32_t __cdecl apply_action_record_byte_main(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto index = hooks.parse(packed_command, nullptr, 2U);
  if (static_cast<std::uint16_t>(index) == 0x8000U) return 5U;
  const auto value = hooks.parse(packed_command, nullptr, 0x13U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  hooks.apply_action_record_byte_action_command_handler_dependencies(
      static_cast<std::uint16_t>(index),
      static_cast<std::uint8_t>(value));
  return 1U;
}

std::uint32_t __cdecl parse_condition_byte_04(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 0x22U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  hooks.store_condition_byte_04(nullptr, nullptr, value);
  return 1U;
}

std::uint32_t __cdecl parse_condition_byte_11(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 0x47U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  hooks.store_condition_byte_11(nullptr, nullptr, value);
  return 1U;
}

std::uint32_t __cdecl store_mode_gated_condition_byte(
    std::uint8_t value) noexcept {
  auto& hooks = action_command_handler_dependencies();
  if (hooks.mode_is_three() == 0U) return 0xffffffffU;
  hooks.store_condition_byte_01(nullptr, nullptr, value);
  return 1U;
}

std::uint32_t __cdecl store_condition_byte_two() noexcept {
  (void)store_mode_gated_condition_byte(2U);
  return 1U;
}

std::uint32_t __cdecl store_condition_byte_three() noexcept {
  (void)store_mode_gated_condition_byte(3U);
  return 1U;
}

std::uint32_t __cdecl clear_indexed_command_dwords(
    void* const object) noexcept {
  auto& hooks = action_command_handler_dependencies();
  for (std::uint32_t index = 0; index < 0x100U; ++index) {
    hooks.store_indexed_dword(object, index, 0U);
  }
  return 1U;
}

std::uint32_t __cdecl parse_delay_dword(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 4U);
  if (value == 0x80000000U) return 5U;
  hooks.wait_delay(value);
  return 1U;
}

std::uint32_t __cdecl parse_status_reset_word(
    void* const packed_command) noexcept {
  auto& hooks = action_command_handler_dependencies();
  const auto value = hooks.parse(packed_command, nullptr, 0x37U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;
  hooks.reset_status_objects();
  set_configuration_byte_07(global_state(), value);
  return 9U;
}

}  // namespace caocao::native
