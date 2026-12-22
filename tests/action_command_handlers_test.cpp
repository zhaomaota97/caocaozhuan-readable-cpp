#include <caocao/native/action_command_handlers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_scanning.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace {

void expect(bool condition, const char* message) {
  if (condition) return;
  std::cerr << message << '\n';
  std::exit(1);
}

struct Trace {
  std::uint32_t parse_selector = 0;
  std::uint32_t parsed_value = 0;
  std::vector<std::uint32_t> parsed_values;
  std::size_t parsed_index = 0;
  std::uint8_t mode = 0;
  std::vector<std::pair<std::uint8_t, std::uint32_t>> stores;
  std::vector<std::pair<std::uint32_t, std::uint32_t>> indexed;
  std::uint32_t delayed = 0;
  std::uint32_t resets = 0;
  std::uint32_t search_result = 0;
  std::vector<std::array<std::uint32_t, 3>> searches;
  std::uint8_t target_result = 0;
  std::vector<std::array<std::uint32_t, 3>> targets;
  std::uint32_t status_result = 0;
  std::vector<std::array<std::uint32_t, 3>> statuses;
  std::uint32_t runtime_result = 0;
  std::vector<std::pair<std::uint32_t, std::string>> runtime_texts;
  std::vector<std::pair<std::string, std::array<std::uint32_t, 2>>> displayed;
  std::vector<std::string> notice_texts;
  std::vector<std::string> dialog_texts;
  std::uint32_t rectangle_result = 0;
  std::vector<std::array<std::uint32_t, 5>> rectangles;
  std::size_t call_44c658 = 0;
  std::size_t call_44c74d = 0;
  std::size_t finalize_4b3c80 = 0;
  std::size_t restore_4b3c80 = 0;
  std::vector<std::uint32_t> scenario_modes;
  std::vector<std::uint32_t> indexed_releases_4b2b98;
  std::vector<std::uint32_t> fixed_releases_4b3c80;
  std::vector<std::string> fixed_applied_texts;
  std::vector<std::string> fixed_copied_texts;
  std::size_t cleanup_44cc03 = 0;
  std::size_t render_428b11 = 0;
  std::size_t fade_41e405 = 0;
  std::vector<std::array<std::uint32_t, 2>> fixed_45503f;
  std::vector<std::array<std::uint32_t, 2>> window_41a1b0;
  std::vector<std::uint32_t> runtime_modes_42b7c6;
  std::vector<std::array<std::uint32_t, 2>> sound_474a07;
  std::vector<std::array<std::uint32_t, 2>> fixed_448524;
  std::vector<std::array<std::uint32_t, 2>> pause_pairs;
  std::vector<std::array<std::uint32_t, 2>> action_bytes_418c50;
};

Trace trace;

std::uint32_t __fastcall parse_entry(
    void*, void*, std::uint32_t selector) noexcept {
  trace.parse_selector = selector;
  if (trace.parsed_index < trace.parsed_values.size()) {
    return trace.parsed_values[trace.parsed_index++];
  }
  return trace.parsed_value;
}

std::uint8_t __cdecl mode_entry() noexcept { return trace.mode; }

void __fastcall store_04_entry(void*, void*, std::uint32_t value) noexcept {
  trace.stores.emplace_back(4, value);
}

void __fastcall store_01_entry(void*, void*, std::uint32_t value) noexcept {
  trace.stores.emplace_back(1, value);
}

void __fastcall store_11_entry(void*, void*, std::uint32_t value) noexcept {
  trace.stores.emplace_back(0x11, value);
}

void __cdecl delay_entry(std::uint32_t amount) noexcept {
  trace.delayed = amount;
}

void indexed_entry(void*, std::uint32_t index,
                   std::uint32_t value) noexcept {
  trace.indexed.emplace_back(index, value);
}

void __cdecl reset_entry() noexcept { ++trace.resets; }

std::uint32_t __cdecl search_entry(
    std::uint32_t first, std::uint32_t second,
    std::int32_t direct) noexcept {
  trace.searches.push_back({first, second,
                            static_cast<std::uint32_t>(direct)});
  return trace.search_result;
}

std::uint8_t __cdecl target_entry(
    std::uint32_t selector, std::uint8_t x,
    std::uint8_t y) noexcept {
  trace.targets.push_back({selector, x, y});
  return trace.target_result;
}

std::uint32_t __cdecl status_entry(
    std::uint16_t identifier, std::uint16_t first,
    std::uint16_t second) noexcept {
  trace.statuses.push_back({identifier, first, second});
  return trace.status_result;
}

std::uint32_t __cdecl runtime_text_entry(
    std::uint32_t level, const char* text) noexcept {
  trace.runtime_texts.emplace_back(
      level, level == 1U ? std::string("<fixed>") : std::string(text));
  return trace.runtime_result;
}

std::uint32_t __cdecl display_text_entry(
    const std::uint8_t* text, std::uint32_t first,
    std::uint32_t second) noexcept {
  trace.displayed.emplace_back(
      reinterpret_cast<const char*>(text),
      std::array<std::uint32_t, 2>{first, second});
  return 0U;
}

void __cdecl notice_text_entry(const char* text) noexcept {
  trace.notice_texts.emplace_back(text);
}

void __cdecl dialog_text_entry(const char* text) noexcept {
  trace.dialog_texts.emplace_back(text);
}

std::uint32_t __cdecl rectangle_entry(
    std::uint32_t selector, std::uint8_t first_x, std::uint8_t first_y,
    std::uint8_t second_x, std::uint8_t second_y) noexcept {
  trace.rectangles.push_back(
      {selector, first_x, first_y, second_x, second_y});
  return trace.rectangle_result;
}

void __cdecl call_44c658_entry() noexcept { ++trace.call_44c658; }
void __cdecl call_44c74d_entry() noexcept { ++trace.call_44c74d; }
void __cdecl finalize_4b3c80_entry() noexcept { ++trace.finalize_4b3c80; }
void __cdecl restore_4b3c80_entry() noexcept { ++trace.restore_4b3c80; }

void __cdecl scenario_mode_entry(std::uint32_t value) noexcept {
  trace.scenario_modes.push_back(value);
}

void __cdecl indexed_release_entry(std::uint32_t value) noexcept {
  trace.indexed_releases_4b2b98.push_back(value);
}

void __cdecl fixed_release_entry(std::uint32_t value) noexcept {
  trace.fixed_releases_4b3c80.push_back(value);
}

void __cdecl fixed_text_entry(const char* text) noexcept {
  trace.fixed_applied_texts.emplace_back(text);
}

std::uint8_t* __cdecl fixed_copy_entry(const std::uint8_t* source) noexcept {
  trace.fixed_copied_texts.emplace_back(
      reinterpret_cast<const char*>(source));
  return const_cast<std::uint8_t*>(source);
}

void __cdecl cleanup_44cc03_entry() noexcept { ++trace.cleanup_44cc03; }
void __cdecl render_428b11_entry() noexcept { ++trace.render_428b11; }
void __cdecl fade_41e405_entry() noexcept { ++trace.fade_41e405; }

void __cdecl fixed_45503f_entry(
    std::uint32_t first, std::uint32_t second) noexcept {
  trace.fixed_45503f.push_back({first, second});
}

void __cdecl window_41a1b0_entry(
    std::uint32_t first, std::uint32_t second) noexcept {
  trace.window_41a1b0.push_back({first, second});
}

void __cdecl runtime_mode_42b7c6_entry(std::uint32_t value) noexcept {
  trace.runtime_modes_42b7c6.push_back(value);
}

void __cdecl sound_474a07_entry(
    std::uint32_t first, std::uint32_t second) noexcept {
  trace.sound_474a07.push_back({first, second});
}

void __cdecl fixed_448524_entry(
    std::uint32_t first, std::uint32_t second) noexcept {
  trace.fixed_448524.push_back({first, second});
}

void __cdecl pause_pair_entry(
    std::uint32_t first, std::uint32_t second) noexcept {
  trace.pause_pairs.push_back({first, second});
}

void __cdecl action_418c50_entry(
    std::uint32_t first, std::uint32_t second) noexcept {
  trace.action_bytes_418c50.push_back({first, second});
}

void install_trace() {
  trace = {};
  auto& hooks = caocao::native::action_command_handler_dependencies();
  hooks.parse = &parse_entry;
  hooks.mode_is_three = &mode_entry;
  hooks.store_condition_byte_01 = &store_01_entry;
  hooks.store_condition_byte_04 = &store_04_entry;
  hooks.store_condition_byte_11 = &store_11_entry;
  hooks.wait_delay = &delay_entry;
  hooks.store_indexed_dword = &indexed_entry;
  hooks.reset_status_objects = &reset_entry;
  hooks.search_actions = &search_entry;
  hooks.target_matches = &target_entry;
  hooks.configure_status = &status_entry;
  hooks.runtime_text = &runtime_text_entry;
  hooks.display_text = &display_text_entry;
  hooks.transform_notice_text = &notice_text_entry;
  hooks.transform_dialog_text = &dialog_text_entry;
  hooks.target_rectangle_matches = &rectangle_entry;
  hooks.call_fixed_4b3d08_44c658 = &call_44c658_entry;
  hooks.call_fixed_4b3d08_44c74d = &call_44c74d_entry;
  hooks.clear_fixed_4b3d08_44bac2 = &call_44c74d_entry;
  hooks.apply_fixed_4b3d08_text_44bd27 = &fixed_text_entry;
  hooks.set_scenario_mode_42f754 = &scenario_mode_entry;
  hooks.release_fixed_4b2b98_433070 = &indexed_release_entry;
  hooks.release_fixed_4b3c80_4490da = &fixed_release_entry;
  hooks.finalize_fixed_4b3c80_4498e0 = &finalize_4b3c80_entry;
  hooks.restore_fixed_4b3c80_448ff5 = &restore_4b3c80_entry;
  hooks.copy_text_to_fixed_496ca0 = &fixed_copy_entry;
  hooks.cleanup_inactive_units_44cc03 = &cleanup_44cc03_entry;
  hooks.render_status_428b11 = &render_428b11_entry;
  hooks.fade_palette_41e405 = &fade_41e405_entry;
  hooks.configure_fixed_4b4250_45503f = &fixed_45503f_entry;
  hooks.apply_fixed_window_value_41a1b0 = &window_41a1b0_entry;
  hooks.select_runtime_mode_42b7c6 = &runtime_mode_42b7c6_entry;
  hooks.select_fixed_direct_sound_474a07 = &sound_474a07_entry;
  hooks.apply_fixed_4b3c80_pair_448524 = &fixed_448524_entry;
  hooks.build_pause_pair = &pause_pair_entry;
  hooks.apply_action_record_byte_418c50 = &action_418c50_entry;
}

}  // namespace

int main() {
  using namespace caocao::native;
  std::array<std::uint8_t, 8> object{};

  global_state_4b0770()[0] = 0;
  global_state_4b0770()[1] = 0;
  global_state_4b0770()[2] = 0x72;
  global_state_4b0770()[3] = 0x07;
  set_differential_global_value(0x004b0770U, 0x800U);
  expect(read_global_4b0770() == 0x800U,
         "differential word storage should update the first word");
  expect(read_global_word_4b0772() == 0x0772U,
         "differential word storage must preserve the adjacent word");
  set_flag_word_4b3d10(0x55667788U);
  expect(flag_word_4b3d10() == 0x55667788U,
         "the flag word accessor should round-trip");
  expect(fixed_condition_state_4b3d08()[0x08] == 0x88U &&
             fixed_condition_state_4b3d08()[0x09] == 0x77U,
         "the flag word should occupy the contiguous fixed state object");

  install_trace();
  trace.parsed_value = 0x1234U;
  expect(parse_condition_byte_04_414ec4(object.data()) == 1U,
         "condition byte 04 should parse");
  expect(trace.parse_selector == 0x22U,
         "condition byte 04 should use selector 0x22");
  expect(trace.stores == std::vector<std::pair<std::uint8_t,
                                                std::uint32_t>>{{4U, 0x1234U}},
         "condition byte 04 should store the parsed word");

  trace.parsed_value = 0x18000U;
  trace.stores.clear();
  expect(parse_condition_byte_04_414ec4(object.data()) == 5U,
         "condition byte 04 should reject the sentinel");
  expect(trace.stores.empty(),
         "a rejected condition byte 04 must not be stored");

  trace.parsed_value = 0xabU;
  expect(parse_condition_byte_11_414f03(object.data()) == 1U,
         "condition byte 11 should parse");
  expect(trace.parse_selector == 0x47U,
         "condition byte 11 should use selector 0x47");
  expect(trace.stores == std::vector<std::pair<std::uint8_t,
                                                std::uint32_t>>{{0x11U, 0xabU}},
         "condition byte 11 should store the parsed byte");

  trace.parsed_value = 0x18000U;
  trace.stores.clear();
  expect(parse_condition_byte_11_414f03(object.data()) == 5U,
         "condition byte 11 should reject the sentinel");
  expect(trace.stores.empty(),
         "a rejected condition byte 11 must not be stored");

  trace.mode = 0U;
  expect(store_mode_gated_condition_byte_455ffd(0xa5U) == 0xffffffffU,
         "mode-gated storage should fail outside mode three");
  expect(trace.stores.empty(),
         "a mode-gated rejection must not store");

  trace.mode = 1U;
  expect(store_mode_gated_condition_byte_455ffd(0xa5U) == 1U,
         "mode-gated storage should succeed in mode three");
  expect(trace.stores == std::vector<std::pair<std::uint8_t,
                                                std::uint32_t>>{{1U, 0xa5U}},
         "mode-gated storage should use condition byte 01");

  trace.stores.clear();
  expect(store_condition_byte_two_415795() == 1U,
         "condition wrapper two should always return one");
  expect(trace.stores == std::vector<std::pair<std::uint8_t,
                                                std::uint32_t>>{{1U, 2U}},
         "condition wrapper two should store two");

  trace.stores.clear();
  expect(store_condition_byte_three_415890() == 1U,
         "condition wrapper three should always return one");
  expect(trace.stores == std::vector<std::pair<std::uint8_t,
                                                std::uint32_t>>{{1U, 3U}},
         "condition wrapper three should store three");

  trace.mode = 0U;
  trace.stores.clear();
  expect(store_condition_byte_two_415795() == 1U,
         "condition wrapper two should still return one when gated");
  expect(trace.stores.empty(),
         "condition wrapper two should respect the mode gate");

  trace.indexed.clear();
  expect(clear_indexed_command_dwords_415ad7(object.data()) == 1U,
         "indexed command clearing should succeed");
  expect(trace.indexed.size() == 0x100U,
         "indexed command clearing should visit 256 entries");
  for (std::uint32_t index = 0; index < 0x100U; ++index) {
    expect(trace.indexed[index].first == index &&
               trace.indexed[index].second == 0U,
           "indexed command clearing should visit consecutive indices");
  }

  trace.parsed_value = 0x89abcdefU;
  expect(parse_delay_dword_415b0f(object.data()) == 1U,
         "delay dword should parse");
  expect(trace.parse_selector == 4U,
         "delay dword should use selector four");
  expect(trace.delayed == 0x89abcdefU,
         "delay dword should preserve all bits");

  trace.parsed_value = 0x80000000U;
  trace.delayed = 0U;
  expect(parse_delay_dword_415b0f(object.data()) == 5U,
         "delay dword should reject the sentinel");
  expect(trace.delayed == 0U,
         "a rejected delay must not wait");

  trace.parsed_value = 0x12345678U;
  trace.resets = 0U;
  trace.stores.clear();
  global_state_4b0770()[7] = 0;
  expect(parse_status_reset_word_415c67(object.data()) == 9U,
         "status reset should return nine after success");
  expect(trace.parse_selector == 0x37U,
         "status reset should use selector 0x37");
  expect(trace.resets == 1U,
         "status reset should reset status objects exactly once");
  expect(global_state_4b0770()[7] == 0x78U,
         "status reset should truncate the parsed value to byte seven");

  trace.parsed_value = 0x18000U;
  trace.resets = 0U;
  trace.stores.clear();
  expect(parse_status_reset_word_415c67(object.data()) == 5U,
         "status reset should reject the sentinel");
  expect(trace.resets == 0U && trace.stores.empty(),
         "a rejected status reset must have no side effects");

  trace.parsed_value = 0x12000U;
  trace.mode = 0U;
  expect(sequence_command_mode_byte_match_4116ee(object.data()) == 0U,
         "mode byte match should fail outside mode three");
  trace.mode = 1U;
  fixed_condition_state_4b3d08()[0x10] = 0x34U;
  trace.parsed_value = 0x1234U;
  expect(sequence_command_mode_byte_match_4116ee(object.data()) == 1U,
         "mode byte match should compare the low parsed byte");
  fixed_condition_state_4b3d08()[0x10] = 0x35U;
  expect(sequence_command_mode_byte_match_4116ee(object.data()) == 0U,
         "mode byte match should reject unequal bytes");
  trace.parsed_value = 0x18000U;
  expect(sequence_command_mode_byte_match_4116ee(object.data()) == 5U,
         "mode byte match should reject the sentinel");
  expect(trace.parse_selector == 0x48U,
         "mode byte match should use selector 0x48");

  trace.parsed_value = 0U;
  expect(sequence_command_index_predicate_pairs_4117a1(object.data()) == 1U,
         "zero-length index predicate pairs should succeed");
  trace.parsed_value = 0x18000U;
  expect(sequence_command_index_predicate_pairs_4117a1(object.data()) == 5U,
         "index predicate pairs should reject a count sentinel");

  std::array<std::uint8_t, 0x2040> wide_object{};
  store_u32_4184eb(wide_object.data(), 0x12345678U);
  trace.parsed_value = 0x12345678U;
  expect(compare_sequence_command_dword_411fa5(wide_object.data()) == 1U,
         "sequence dword comparison should match offset 0x2038");
  trace.parsed_value = 0x12345679U;
  expect(compare_sequence_command_dword_411fa5(wide_object.data()) == 0U,
         "sequence dword comparison should reject a different value");
  trace.parsed_value = 0x80000000U;
  expect(compare_sequence_command_dword_411fa5(wide_object.data()) == 5U,
         "sequence dword comparison should reject its sentinel");

  trace.parsed_value = 0x12345678U;
  expect(validate_sequence_text_operand_411fdc(object.data()) == 1U,
         "text operand validation should accept a non-sentinel value");
  expect(trace.parse_selector == 5U,
         "text operand validation should use selector five");
  trace.parsed_value = 0x80000000U;
  expect(validate_sequence_text_operand_411fdc(object.data()) == 5U,
         "text operand validation should reject its sentinel");

  trace.parsed_value = 0x2345U;
  set_differential_global_value(0x004ac63cU, 0U);
  expect(apply_sequence_dialog_word_41431e(object.data()) == 1U,
         "dialog word command should succeed");
  expect(read_global_word_4b0772() == 0x2345U,
         "dialog word command should store the parsed word");
  trace.parsed_value = 0x18000U;
  expect(apply_sequence_dialog_word_41431e(object.data()) == 5U,
         "dialog word command should reject the sentinel");

  trace.parsed_value = 0x3456U;
  expect(store_sequence_command_dword_414361(wide_object.data()) == 1U,
         "sequence command dword store should succeed");
  expect(field_u32_418531(wide_object.data()) == 0x3456U,
         "sequence command dword store should write offset 0x203c");
  trace.parsed_value = 0x18000U;
  expect(store_sequence_command_dword_414361(wide_object.data()) == 5U,
         "sequence command dword store should reject the sentinel");
  trace.parsed_values = {7U, 2U};
  trace.parsed_index = 0;
  store_indexed_u32_4184d1(wide_object.data(), 7, 0);
  expect(store_sequence_command_predicate_4142b2(wide_object.data()) == 1U,
         "sequence predicate store should succeed");
  expect(indexed_u32_nonzero_4184b2(wide_object.data(), 7) == 1U,
         "sequence predicate store should write one for a nonzero value");
  trace.parsed_values = {7U, 0U};
  trace.parsed_index = 0;
  expect(store_sequence_command_predicate_4142b2(wide_object.data()) == 1U,
         "sequence predicate store should accept zero");
  expect(indexed_u32_nonzero_4184b2(wide_object.data(), 7) == 0U,
         "sequence predicate store should write zero for a zero value");
  trace.parsed_values = {7U, 0x18000U};
  trace.parsed_index = 0;
  expect(store_sequence_command_predicate_4142b2(wide_object.data()) == 5U,
         "sequence predicate store should reject a value sentinel");
  trace.parsed_values = {0x80000000U};
  trace.parsed_index = 0;
  expect(store_sequence_command_predicate_4142b2(wide_object.data()) == 5U,
         "sequence predicate store should reject an index sentinel");
  reset_action_command_handler_dependencies();

  const auto check = [](bool condition) {
    static std::size_t index = 0;
    ++index;
    if (!condition) {
      std::cerr << index << '\n';
      std::exit(2);
    }
  };
  install_trace();
  std::memset(global_state_4b0770(), 0, 0x30);
  const std::uint32_t global_dword = 10U;
  std::memcpy(global_state_4b0770() + 0x0c, &global_dword,
              sizeof(global_dword));
  trace.parsed_values = {0U, 10U, 0U};
  trace.parsed_index = 0;
  check(compare_sequence_global_value_4118d4(object.data()) == 1U);
  trace.parsed_values = {0U, 11U, 0U};
  trace.parsed_index = 0;
  check(compare_sequence_global_value_4118d4(object.data()) == 0U);
  trace.parsed_values = {0U, 11U, 1U};
  trace.parsed_index = 0;
  check(compare_sequence_global_value_4118d4(object.data()) == 1U);
  trace.parsed_values = {0U, 10U, 2U};
  trace.parsed_index = 0;
  check(compare_sequence_global_value_4118d4(object.data()) == 1U);
  global_state_4b0770()[7] = 21U;
  trace.parsed_values = {1U, 10U, 2U};
  trace.parsed_index = 0;
  check(compare_sequence_global_value_4118d4(object.data()) == 1U);
  global_state_4b0770()[0x12] = 12U;
  trace.parsed_values = {2U, 12U, 1U};
  trace.parsed_index = 0;
  check(compare_sequence_global_value_4118d4(object.data()) == 0U);
  trace.parsed_values = {3U, 0U, 2U};
  trace.parsed_index = 0;
  check(compare_sequence_global_value_4118d4(object.data()) == 1U);
  trace.parsed_values = {0x8000U};
  trace.parsed_index = 0;
  check(compare_sequence_global_value_4118d4(object.data()) == 5U);
  trace.parsed_values = {0U, 0x80000000U};
  trace.parsed_index = 0;
  check(compare_sequence_global_value_4118d4(object.data()) == 5U);
  trace.parsed_values = {0U, 0U, 0x8000U};
  trace.parsed_index = 0;
  check(compare_sequence_global_value_4118d4(object.data()) == 5U);

  std::array<std::uint32_t, 2> table{};
  std::uint32_t indexed_value = 0x12345678U;
  std::array<std::uint8_t, 0x2040> indexed_object{};
  table[1] = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(&indexed_value));
  const auto table_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(table.data()));
  std::memcpy(indexed_object.data() + 0x1c, &table_address,
              sizeof(table_address));
  global_state_4b0770()[0] = 0x20U;
  trace.parsed_value = 0x5678U;
  check(compare_sequence_indexed_value_4119e7(indexed_object.data()) == 1U);
  trace.parsed_value = 0x5679U;
  check(compare_sequence_indexed_value_4119e7(indexed_object.data()) == 0U);
  global_state_4b0770()[0] = 0U;
  check(compare_sequence_indexed_value_4119e7(indexed_object.data()) == 0U);
  trace.parsed_value = 0x8000U;
  check(compare_sequence_indexed_value_4119e7(indexed_object.data()) == 5U);
  trace.parsed_values = {5U, 6U, 0U};
  trace.parsed_index = 0;
  trace.search_result = 7U;
  set_differential_global_value(0x004ac63cU, 3U);
  check(sequence_action_search_411a54(object.data()) == 1U);
  check(trace.searches.size() == 1U);
  check(trace.searches[0] == std::array<std::uint32_t, 3>{5U, 6U, 0U});
  trace.parsed_values = {5U, 6U, 0xffffU};
  trace.parsed_index = 0;
  trace.searches.clear();
  check(sequence_action_search_411a54(object.data()) == 1U);
  check(trace.searches[0] == std::array<std::uint32_t, 3>{5U, 6U, 0U});
  set_differential_global_value(0x004ac63cU, 2U);
  trace.parsed_values = {5U, 6U, 0U};
  trace.parsed_index = 0;
  trace.searches.clear();
  check(sequence_action_search_411a54(object.data()) == 0U);
  check(trace.searches.empty());
  set_differential_global_value(0x004ac63cU, 3U);
  trace.parsed_values = {0xffffU, 6U, 0U};
  trace.parsed_index = 0;
  check(sequence_action_search_411a54(object.data()) == 0U);
  trace.parsed_values = {5U, 0x8000U};
  trace.parsed_index = 0;
  check(sequence_action_search_411a54(object.data()) == 5U);

  trace.parsed_values = {0x200U, 0x1234U, 0x5678U};
  trace.parsed_index = 0;
  trace.target_result = 1U;
  check(sequence_action_target_match_411b50(object.data()) == 1U);
  check(trace.targets.size() == 1U);
  check(trace.targets[0] ==
        std::array<std::uint32_t, 3>{0x200U, 0x34U, 0x78U});
  trace.parsed_values = {0x201U, 0U, 0U};
  trace.parsed_index = 0;
  trace.targets.clear();
  check(sequence_action_target_match_411b50(object.data()) == 0U);
  check(trace.targets.empty());
  trace.parsed_values = {0x400U, 0U, 0U};
  trace.parsed_index = 0;
  check(sequence_action_target_match_411b50(object.data()) == 1U);
  trace.parsed_values = {0x403U, 0U, 0U};
  trace.parsed_index = 0;
  check(sequence_action_target_match_411b50(object.data()) == 0U);
  trace.parsed_values = {0x200U, 0x80000000U};
  trace.parsed_index = 0;
  check(sequence_action_target_match_411b50(object.data()) == 5U);

  trace.parsed_values = {0x2345U, 0x1234U, 0xabcdU};
  trace.parsed_index = 0;
  check(configure_status_position_4134c9(object.data()) == 1U);
  check(trace.statuses.size() == 1U);
  check(trace.statuses[0] ==
        std::array<std::uint32_t, 3>{0x3345, 0x1234, 0xabcd});
  trace.parsed_values = {0x0123U, 0xfffeU};
  trace.parsed_index = 0;
  check(configure_status_position_without_y_413567(object.data()) == 1U);
  check(trace.statuses.back() ==
        std::array<std::uint32_t, 3>{0x1123, 0xfffe, 0xffff});
  trace.parsed_values = {0x8000U};
  trace.parsed_index = 0;
  check(configure_status_position_4134c9(object.data()) == 5U);

  trace.resets = 0U;
  check(reset_status_objects_command_413652() == 1U);
  check(trace.resets == 1U);

  auto* const action = differential_action_record_4a1b68(5U);
  action[0x2a] = 9U;
  trace.parsed_values = {5U, 9U, 1U};
  trace.parsed_index = 0;
  check(compare_unit_configuration_byte_415cbf(object.data()) == 1U);
  trace.parsed_values = {5U, 9U, 0U};
  trace.parsed_index = 0;
  check(compare_unit_configuration_byte_415cbf(object.data()) == 0U);
  trace.parsed_values = {5U, 8U, 0U};
  trace.parsed_index = 0;
  check(compare_unit_configuration_byte_415cbf(object.data()) == 1U);
  trace.parsed_values = {5U, 8U, 1U};
  trace.parsed_index = 0;
  check(compare_unit_configuration_byte_415cbf(object.data()) == 0U);
  trace.parsed_values = {5U, 8U, 0x8000U};
  trace.parsed_index = 0;
  check(compare_unit_configuration_byte_415cbf(object.data()) == 5U);

  trace.runtime_result = 0x1234U;
  trace.runtime_texts.clear();
  trace.parsed_values = {0x81234U};
  trace.parsed_index = 0;
  const auto runtime_first = compare_sequence_runtime_word_411748(object.data());
  check(runtime_first == 1U);
  check(trace.runtime_texts.size() == 1U);
  check(trace.runtime_texts[0].first == 1U);
  trace.parsed_values = {0x81235U};
  trace.parsed_index = 0;
  check(compare_sequence_runtime_word_411748(object.data()) == 0U);
  trace.parsed_values = {0x8000U};
  trace.parsed_index = 0;
  trace.runtime_texts.clear();
  check(compare_sequence_runtime_word_411748(object.data()) == 5U);
  check(trace.runtime_texts.empty());

  trace.mode = 1U;
  trace.rectangle_result = 1U;
  trace.parsed_values = {0x0200U, 0x0102U, 0x0304U, 0x0506U, 0x0708U};
  trace.parsed_index = 0;
  trace.rectangles.clear();
  check(sequence_action_rectangle_match_411c36(object.data()) == 1U);
  check(trace.rectangles.size() == 1U);
  check(trace.rectangles[0] ==
        std::array<std::uint32_t, 5>{0x200U, 2U, 4U, 6U, 8U});
  trace.parsed_values = {0x0400U, 0x0102U, 0x0304U, 0x0506U, 0x0708U};
  trace.parsed_index = 0;
  check(sequence_action_rectangle_match_411c36(object.data()) == 1U);
  trace.parsed_values = {0x0201U, 0U, 0U, 0U, 0U};
  trace.parsed_index = 0;
  trace.rectangles.clear();
  check(sequence_action_rectangle_match_411c36(object.data()) == 0U);
  check(trace.rectangles.empty());
  trace.mode = 0U;
  trace.parsed_values = {0x0200U, 0U, 0U, 0U, 0U};
  trace.parsed_index = 0;
  check(sequence_action_rectangle_match_411c36(object.data()) == 0U);
  trace.mode = 1U;
  trace.parsed_values = {0x0200U, 0x80000000U};
  trace.parsed_index = 0;
  check(sequence_action_rectangle_match_411c36(object.data()) == 5U);

  std::array<std::uint32_t, 7> command_lookup{};
  std::uint32_t command_lookup_value = 1U;
  command_lookup[5] = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(&command_lookup_value));
  command_lookup[6] = command_lookup[5];
  const auto command_lookup_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(command_lookup.data()));
  std::memcpy(wide_object.data() + 0x1c, &command_lookup_address,
              sizeof(command_lookup_address));
  check(call_fixed_state_and_compare_five_411d63(wide_object.data()) == 1U);
  check(trace.call_44c658 == 1U);
  command_lookup_value = 0U;
  check(call_fixed_state_and_compare_five_411d63(wide_object.data()) == 0U);
  check(trace.call_44c658 == 2U);
  command_lookup_value = 1U;
  check(call_fixed_state_and_compare_six_411d8e(wide_object.data()) == 1U);
  check(trace.call_44c74d == 1U);

  std::array<std::uint8_t, 8> fixed_source{{'T', 'X', 0, 0, 0, 0, 0, 0}};
  trace.parsed_values = {static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(fixed_source.data()))};
  trace.parsed_index = 0;
  trace.fixed_copied_texts.clear();
  check(copy_sequence_text_to_fixed_413bd1(object.data()) == 1U);
  check(trace.parse_selector == 5U);
  check(trace.fixed_copied_texts == std::vector<std::string>{"TX"});
  trace.parsed_values = {0x80000000U};
  trace.parsed_index = 0;
  check(copy_sequence_text_to_fixed_413bd1(object.data()) == 5U);
  check(trace.fixed_copied_texts.size() == 1U);

  trace.parsed_values = {static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(fixed_source.data()))};
  trace.parsed_index = 0;
  trace.mode = 0U;
  trace.fixed_applied_texts.clear();
  check(apply_fixed_state_text_in_mode_three_413c0e(object.data()) == 1U);
  check(trace.fixed_applied_texts.empty());
  trace.parsed_values = {static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(fixed_source.data()))};
  trace.parsed_index = 0;
  trace.mode = 1U;
  check(apply_fixed_state_text_in_mode_three_413c0e(object.data()) == 1U);
  check(trace.fixed_applied_texts == std::vector<std::string>{"TX"});
  trace.parsed_values = {0x80000000U};
  trace.parsed_index = 0;
  check(apply_fixed_state_text_in_mode_three_413c0e(object.data()) == 5U);

  trace.parsed_values = {0x10002U};
  trace.parsed_index = 0;
  trace.scenario_modes.clear();
  check(set_scenario_mode_4121ed(object.data()) == 1U);
  check(trace.parse_selector == 0x1bU);
  check(trace.scenario_modes == std::vector<std::uint32_t>{2U});
  trace.parsed_values = {0x18000U};
  trace.parsed_index = 0;
  check(set_scenario_mode_4121ed(object.data()) == 5U);
  check(trace.scenario_modes.size() == 1U);

  trace.parsed_values = {0x1ffU};
  trace.parsed_index = 0;
  trace.indexed_releases_4b2b98.clear();
  check(release_indexed_fixed_entries_4172bb(object.data()) == 1U);
  check(trace.indexed_releases_4b2b98 ==
        std::vector<std::uint32_t>{0x1ffU});
  trace.parsed_values = {0x200U};
  trace.parsed_index = 0;
  check(release_indexed_fixed_entries_4172bb(object.data()) == 0U);
  check(trace.indexed_releases_4b2b98.size() == 1U);
  trace.parsed_values = {0x18000U};
  trace.parsed_index = 0;
  check(release_indexed_fixed_entries_4172bb(object.data()) == 5U);

  trace.parsed_values = {0x12345678U};
  trace.parsed_index = 0;
  trace.fixed_releases_4b3c80.clear();
  check(release_fixed_entry_4176bc(object.data()) == 1U);
  check(trace.parse_selector == 0x26U);
  check(trace.fixed_releases_4b3c80 ==
        std::vector<std::uint32_t>{0x5678U});
  trace.parsed_values = {0x18000U};
  trace.parsed_index = 0;
  check(release_fixed_entry_4176bc(object.data()) == 5U);
  check(trace.fixed_releases_4b3c80.size() == 1U);

  trace.finalize_4b3c80 = 0U;
  trace.restore_4b3c80 = 0U;
  check(finalize_fixed_command_state_4175e8() == 1U);
  check(restore_fixed_command_state_4176a8() == 1U);
  check(trace.finalize_4b3c80 == 1U && trace.restore_4b3c80 == 1U);

  trace.mode = 0U;
  check(cleanup_inactive_units_in_mode_three_415771() == 1U);
  check(trace.cleanup_44cc03 == 0U);
  trace.mode = 1U;
  check(cleanup_inactive_units_in_mode_three_415771() == 1U);
  check(trace.cleanup_44cc03 == 1U);
  trace.call_44c74d = 0U;
  check(clear_fixed_command_state_416c97() == 1U);
  check(trace.call_44c74d == 1U);

  write_global_byte_4ac63c_40b900(2U);
  check(render_status_in_mode_two_413ebd() == 1U);
  check(trace.render_428b11 == 1U && trace.fade_41e405 == 0U);
  write_global_byte_4ac63c_40b900(1U);
  check(render_status_in_mode_two_413ebd() == 1U);
  check(trace.render_428b11 == 1U && trace.fade_41e405 == 1U);

  trace.parsed_values = {0x4142U, 0x4344U};
  trace.parsed_index = 0;
  check(configure_fixed_pair_414257(object.data()) == 1U);
  check(trace.fixed_45503f ==
        std::vector<std::array<std::uint32_t, 2>>{{0x42U, 0x44U}});
  trace.parsed_values = {0x4142U, 0x80000000U};
  trace.parsed_index = 0;
  check(configure_fixed_pair_414257(object.data()) == 5U);

  trace.parsed_values = {2U};
  trace.parsed_index = 0;
  check(apply_runtime_mode_value_4158af(object.data()) == 1U);
  check(trace.window_41a1b0 ==
        std::vector<std::array<std::uint32_t, 2>>{{2U, 1U}});
  check(trace.runtime_modes_42b7c6 == std::vector<std::uint32_t>{2U});
  trace.parsed_values = {3U};
  trace.parsed_index = 0;
  check(apply_runtime_mode_value_4158af(object.data()) == 1U);
  check(trace.window_41a1b0.size() == 1U);
  check(trace.runtime_modes_42b7c6 ==
        std::vector<std::uint32_t>{2U, 3U});
  trace.parsed_values = {0x18000U};
  trace.parsed_index = 0;
  check(apply_runtime_mode_value_4158af(object.data()) == 5U);

  trace.parsed_values = {0x12345U, 0x89abcdefU};
  trace.parsed_index = 0;
  check(select_fixed_direct_sound_4157b4(object.data()) == 1U);
  check(trace.sound_474a07 ==
        std::vector<std::array<std::uint32_t, 2>>{{0x2345U, 0x89abcdefU}});
  trace.parsed_values = {0x18000U};
  trace.parsed_index = 0;
  check(select_fixed_direct_sound_4157b4(object.data()) == 5U);

  trace.parsed_values = {0x12345U, 0x6789U};
  trace.parsed_index = 0;
  check(apply_fixed_command_pair_4177b6(object.data()) == 1U);
  check(trace.fixed_448524 ==
        std::vector<std::array<std::uint32_t, 2>>{{0x2345U, 0x89U}});
  trace.parsed_values = {0x18000U};
  trace.parsed_index = 0;
  check(apply_fixed_command_pair_4177b6(object.data()) == 5U);

  trace.parsed_values = {0x12340001U, 0x56780002U};
  trace.parsed_index = 0;
  check(request_dialog_pause_actions(object.data()) == 1U);
  check(trace.parse_selector == 2U);
  check(trace.pause_pairs ==
        std::vector<std::array<std::uint32_t, 2>>{{1U, 2U}});
  trace.parsed_values = {0x12348000U, 2U};
  trace.parsed_index = 0;
  check(request_dialog_pause_actions(object.data()) == 5U);
  check(trace.pause_pairs.size() == 1U);
  trace.parsed_values = {1U, 0x56788000U};
  trace.parsed_index = 0;
  check(request_dialog_pause_actions(object.data()) == 5U);
  check(trace.pause_pairs.size() == 1U);
  trace.parsed_values = {0x200U, 2U};
  trace.parsed_index = 0;
  check(request_dialog_pause_actions(object.data()) == 0U);
  trace.parsed_values = {1U, 0x201U};
  trace.parsed_index = 0;
  check(request_dialog_pause_actions(object.data()) == 0U);
  trace.parsed_values = {0x12340007U, 0x56780007U};
  trace.parsed_index = 0;
  check(request_dialog_pause_actions(object.data()) == 0U);
  check(trace.pause_pairs.size() == 1U);

  trace.parsed_values = {5U, 0x1234U};
  trace.parsed_index = 0;
  check(apply_action_record_byte_4135de(object.data()) == 1U);
  check(trace.action_bytes_418c50 ==
        std::vector<std::array<std::uint32_t, 2>>{{5U, 0x34U}});
  trace.parsed_values = {0x8000U};
  trace.parsed_index = 0;
  check(apply_action_record_byte_4135de(object.data()) == 5U);

  std::array<std::uint8_t, 8> message{{'A', 'B', 0, 0, 0, 0, 0, 0}};
  const std::array<std::uint8_t, 8> line_marker{{'A', 0x01, 0x0a, 0x26, 'B', 0, 0, 0}};
  std::array<std::uint8_t, 8> copied{};
  std::array<std::uint8_t, 8> direct_copied{};
  copy_text_until_line_marker_4179a5(
      nullptr, direct_copied.data(), line_marker.data());
  check(action_command_handler_dependencies().copy_text(
            copied.data(), line_marker.data()) == copied.data());
  check(copied[0] == 'A' && copied[1] == 0x01U && copied[2] == 0U);
  trace.parsed_values = {static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(message.data()))};
  trace.parsed_index = 0;
  trace.runtime_texts.clear();
  check(present_sequence_text_413a05(object.data()) == 1U);
  check(trace.runtime_texts.size() == 1U);
  check(trace.runtime_texts[0] ==
        std::pair<std::uint32_t, std::string>{2U, "AB"});

  trace.displayed.clear();
  trace.parsed_values = {static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(message.data()))};
  trace.parsed_index = 0;
  check(present_sequence_wrapped_text_413a5a(object.data()) == 1U);
  check(trace.displayed.size() == 1U);
  check(trace.displayed[0].first == "AB");
  check(trace.displayed[0].second ==
        std::array<std::uint32_t, 2>{0xffffU, 0x20U});

  trace.notice_texts.clear();
  message = {{'C', 'D', 0, 0, 0, 0, 0, 0}};
  trace.parsed_values = {static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(message.data()))};
  trace.parsed_index = 0;
  check(present_sequence_notice_text_413ab4(object.data()) == 1U);
  check(trace.notice_texts == std::vector<std::string>{"CD"});

  trace.dialog_texts.clear();
  message = {{'E', 0x0a, 0x26, 'F', 0, 0, 0, 0}};
  trace.parsed_values = {static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(message.data()))};
  trace.parsed_index = 0;
  check(present_sequence_dialog_text_413b07(object.data()) == 1U);
  check(trace.dialog_texts == std::vector<std::string>{"E\n&F"});

  trace.parsed_values = {0x80000000U};
  trace.parsed_index = 0;
  trace.runtime_texts.clear();
  trace.displayed.clear();
  trace.notice_texts.clear();
  trace.dialog_texts.clear();
  check(present_sequence_text_413a05(object.data()) == 5U);
  trace.parsed_index = 0;
  check(present_sequence_wrapped_text_413a5a(object.data()) == 5U);
  trace.parsed_index = 0;
  check(present_sequence_notice_text_413ab4(object.data()) == 5U);
  trace.parsed_index = 0;
  check(present_sequence_dialog_text_413b07(object.data()) == 5U);
  check(trace.runtime_texts.empty());
  check(trace.displayed.empty());
  check(trace.notice_texts.empty());
  check(trace.dialog_texts.empty());
  reset_action_command_handler_dependencies();
  std::cout << "action command handlers: ok\n";
  return 0;
}
