#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace {

void expect_equal(std::uint32_t actual, std::uint32_t expected) {
  if (actual != expected) {
    std::fprintf(stderr, "expected 0x%08x, got 0x%08x\n", expected, actual);
    std::abort();
  }
}

void expect_byte(const std::array<std::uint8_t, 128>& object, std::size_t offset,
                 std::uint8_t expected) {
  if (object[offset] != expected) std::abort();
}

}  // namespace

int main() {
  using namespace caocao::native;

  expect_equal(byte_table_426871(0), 0x0048B920U);
  expect_equal(byte_table_426871(0x10000), 0x0048B920U);
  expect_equal(byte_table_426871(0xffff), 0x0048B920U + 9U * 0xffffU);

  expect_equal(record_index_42689a(0x0049CF68U), 0);
  expect_equal(record_index_42689a(0x0049CFA8U), 1);
  expect_equal(record_index_42689a(0x0049CF28U), 0xffffffffU);

  expect_equal(high_nibble_4268aa(0x12345678U), 0x5000U);
  expect_equal(low_twelve_bits_4268bc(0x12345678U), 0x0678U);
  expect_equal(record_address_426aa8(0xffff), 0x0049CF68U + 0x003FFFC0U);

  expect_equal(classify_byte_406906(0), 0);
  expect_equal(classify_byte_406906(38), 12);
  expect_equal(classify_byte_406906(39), 13);
  expect_equal(classify_byte_406906(52), 26);
  expect_equal(classify_byte_406906(53), 27);
  expect_equal(classify_byte_406906(127), 27);
  expect_equal(classify_byte_406906(128), 27);
  expect_equal(classify_byte_406906(255), 27);
  expect_equal(classify_byte_406906(256), 0);
  expect_equal(constant_u16_4284bc(), 1);
  const std::uint8_t object[] = {0xa5};
  expect_equal(first_byte_40b8b0(object), 0xa5);
  expect_equal(constant_pointer_40e230(nullptr), 0x00486988U);
  expect_equal(constant_pointer_40e2b0(nullptr), 0x00486978U);
  expect_equal(constant_pointer_40e450(nullptr), 0x00486a98U);
  expect_equal(constant_u16_42a4e7(nullptr), 0);
  std::uint8_t pair[16]{};
  pair[0] = 0xff;
  pair[4] = 0xff;
  void* returned = initialize_u32_pair_47fa78(pair, 0x11223344U);
  if (returned != pair) std::abort();
  std::uint32_t first = 0;
  std::uint32_t second = 0;
  std::memcpy(&first, pair, sizeof(first));
  std::memcpy(&second, pair + 4, sizeof(second));
  expect_equal(first, 0x11223344U);
  expect_equal(second, 0x11223344U);
  expect_equal(block_slice_offset_47f9e2(pair, 0x4001U, 0, 4), 1U);
  expect_equal(block_slice_offset_47f9e2(pair, 0x8000U, 0, 4), 0U);
  std::array<std::uint8_t, 0x20> container{};
  container.fill(0xccU);
  std::uint32_t capacity = 0x100U;
  std::uint32_t data = 0x12345000U;
  std::memcpy(container.data() + 0x04, &capacity, sizeof(capacity));
  std::memcpy(container.data() + 0x0c, &data, sizeof(data));
  container[0x10] = 1U;
  expect_equal(container_extent_pointer_47fa40(
                   container.data(), 0x10U, 0, 0), 0x12345010U);
  expect_equal(container_extent_pointer_47fa40(
                   container.data(), 0x200U, 0, 0), 0x12345100U);
  expect_equal(container_initial_probe_40e090(container.data()),
               0x12345000U);
  container[0x10] = 2U;
  expect_equal(container_extent_pointer_47fa40(
                   container.data(), 0x4001U, 0, 4), 0x100U);
  container[0x10] = 3U;
  expect_equal(container_extent_pointer_47fa40(
                   container.data(), 0x10U, 0, 0), 0U);
  container[0x10] = 4U;
  expect_equal(container_extent_pointer_47fa40(
                   container.data(), 0x10U, 0, 0), 0x12345010U);
  container[0x10] = 0U;
  expect_equal(container_extent_pointer_47fa40(
                   container.data(), 0x10U, 0, 0), 0U);
  expect_equal(constant_4112df(), 6);
  expect_equal(static_cast<std::uint32_t>(pointer_self_45f710(pair)),
               static_cast<std::uint32_t>(
                   reinterpret_cast<std::uintptr_t>(pair)));
  expect_equal(static_cast<std::uint32_t>(pointer_offset_42aad0(pair)),
               static_cast<std::uint32_t>(
                   reinterpret_cast<std::uintptr_t>(pair) + 4));

  const std::uint8_t empty_digits[] = {0};
  const std::uint8_t* digit_cursor = empty_digits;
  expect_equal(parse_digits_advancing_40ea71(&digit_cursor), 0);
  if (digit_cursor != empty_digits) std::abort();
  const std::uint8_t digits[] = {'0', '0', '1', '2', '3', '4', 'x'};
  digit_cursor = digits;
  expect_equal(parse_digits_advancing_40ea71(&digit_cursor), 1234);
  if (digit_cursor != digits + 6) std::abort();
  const std::uint8_t overflowing_digits[] = {
      '4', '2', '9', '4', '9', '6', '7', '2', '9', '7', ':'};
  digit_cursor = overflowing_digits;
  expect_equal(parse_digits_advancing_40ea71(&digit_cursor), 1);
  if (digit_cursor != overflowing_digits + 10) std::abort();

  std::array<std::uint8_t, 8> copied{{0xcc, 0xcc, 0xcc, 0xcc,
                                       0xcc, 0xcc, 0xcc, 0xcc}};
  const std::uint8_t source_string[] = {0x80, 0x7f, 'A', 0, 0x55};
  if (copy_c_string_481190(copied.data(), source_string) != copied.data()) {
    std::abort();
  }
  const std::uint8_t expected_copy[] = {0x80, 0x7f, 'A', 0, 0xcc};
  if (std::memcmp(copied.data(), expected_copy, sizeof(expected_copy)) != 0) {
    std::abort();
  }
  expect_equal(map_code_page_to_windows_codepage_483730(0x3a4), 0x411);
  expect_equal(map_code_page_to_windows_codepage_483730(0x3a8), 0x804);
  expect_equal(map_code_page_to_windows_codepage_483730(0x3b5), 0x412);
  expect_equal(map_code_page_to_windows_codepage_483730(0x3b6), 0x404);
  expect_equal(map_code_page_to_windows_codepage_483730(0x3a5), 0);
  std::array<std::uint8_t, 64> indexed_member{};
  const auto nested_pointer = reinterpret_cast<std::uintptr_t>(
      indexed_member.data() + 32);
  std::memcpy(indexed_member.data(), &nested_pointer, sizeof(nested_pointer));
  const std::uint32_t active_parameters[] = {10, 0, 20};
  std::memcpy(indexed_member.data() + 32, active_parameters,
              sizeof(active_parameters));
  const std::uint32_t nested_value = 7;
  std::memcpy(indexed_member.data() + 52, &nested_value,
              sizeof(nested_value));
  expect_equal(indexed_member_address_4826f0(
                   reinterpret_cast<std::uintptr_t>(indexed_member.data()),
                   indexed_member.data() + 32),
               reinterpret_cast<std::uintptr_t>(indexed_member.data()) + 17);
  const std::uint32_t inactive_parameters[] = {10, 0xffffffffU, 20};
  std::memcpy(indexed_member.data() + 32, inactive_parameters,
              sizeof(inactive_parameters));
  expect_equal(indexed_member_address_4826f0(
                   reinterpret_cast<std::uintptr_t>(indexed_member.data()),
                   indexed_member.data() + 32),
               reinterpret_cast<std::uintptr_t>(indexed_member.data()) + 10);

  std::array<std::uint8_t, 128> stores{};
  stores.fill(0xcc);
  store_u32_455d93(stores.data(), 0x11223344U);
  store_u32_455fb4(stores.data(), 0xa1b2c30fU);
  store_u8_41df10(stores.data(), 0xa1b2c30bU);
  store_u8_41df50(stores.data(), 0xa1b2c30aU);
  store_u16_42af90(stores.data(), 0xa1b2c3d4U);
  store_u8_zero_42c430(stores.data());
  expect_byte(stores, 0x00, 0x44);
  expect_byte(stores, 0x03, 0x11);
  expect_byte(stores, 0x04, 0xcc);
  expect_byte(stores, 0x24, 0x0a);
  expect_byte(stores, 0x25, 0x0b);
  expect_byte(stores, 0x30, 0xd4);
  expect_byte(stores, 0x31, 0xc3);
  expect_byte(stores, 0x32, 0xcc);
  expect_byte(stores, 0x38, 0x0f);
  expect_byte(stores, 0x3b, 0xa1);
  expect_byte(stores, 0x3c, 0xcc);
  expect_byte(stores, 0x78, 0x00);
  expect_byte(stores, 0x79, 0xcc);

  expect_equal(write_global_4bc014(0x11111111U), 0x11111111U);
  expect_equal(clear_global_4bcb88(), 0);
  expect_equal(write_global_48ecd4(0x22222222U), 0x22222222U);
  expect_equal(exchange_global_4bcc48(0x33333333U), 0);
  expect_equal(exchange_global_4bcc48(0x44444444U), 0x33333333U);
  expect_equal(write_global_48ecd4(0), 0);
  expect_equal(next_random_47fae7(), 0);
  expect_equal(global_state_snapshot().value_48ecd4, 0x00003039U);
  expect_equal(write_global_48ecd4(0x22222222U), 0x22222222U);
  const auto globals = global_state_snapshot();
  expect_equal(globals.value_4bc014, 0x11111111U);
  expect_equal(globals.value_4bcb88, 0);
  expect_equal(globals.value_48ecd4, 0x22222222U);
  expect_equal(globals.value_4bcc48, 0x44444444U);
  expect_equal(globals.value_4abf98, 0x4abf98U);
  expect_equal(globals.value_4af4bc, 0x4af4bcU);
  expect_equal(globals.value_498074, 0x8074U);
  expect_equal(globals.value_4ae4c0, 1);
  expect_equal(globals.value_497ae0, 0);
  expect_equal(consume_global_4ae4c0(), 1);
  expect_equal(consume_global_4ae4c0(), 0);
  set_differential_global_value(0x00497ae0U, 0xffffU);
  expect_equal(global_497ae0_is_not_ffff(), 0);
  std::array<std::uint8_t, 32> match_object{};
  match_object.fill(0xcc);
  expect_equal(match_one_and_global_word_41f480(
                   match_object.data(), 1, 0x5678), 0);
  expect_equal(match_object[0x14], 0xcc);
  set_differential_global_value(0x00497ae0U, 0x5678);
  expect_equal(match_one_and_global_word_41f480(
                   match_object.data(), 2, 0x5678), 0);
  expect_equal(match_object[0x14], 0xcc);
  expect_equal(match_one_and_global_word_41f480(
                   match_object.data(), 1, 0x5678), 1);
  expect_equal(match_object[0x14], 0);
  expect_equal(match_object[0x15], 0);
  expect_equal(match_object[0x16], 0);
  expect_equal(match_object[0x17], 0);
  set_differential_global_value(0x00497ae0U, 0);
  expect_equal(global_497ae0_is_not_ffff(), 1);
  clear_initialization_globals_4297a8();
  expect_equal(global_state_snapshot().value_4abf98, 0);
  expect_equal(global_state_snapshot().value_4af4bc, 0);
  expect_equal(global_state_snapshot().value_498074, 0);

  set_differential_global_value(0x004bd044U, 70);
  set_differential_global_value(0x004b9220U + 70U * 4U, 0x11223344U);
  set_differential_global_value(0x004b9ae0U + 70U * 4U, 0x55667788U);
  std::uint32_t surface_width = 0;
  std::uint32_t surface_height = 0;
  read_selected_surface_dimensions_47d1a5(&surface_width, &surface_height);
  expect_equal(surface_width, 0x11223344U);
  expect_equal(surface_height, 0x55667788U);

  set_selected_surface_mode_47d1ca(0);
  auto renderer_state = renderer_global_state_snapshot();
  expect_equal(renderer_state.surface_mode_4b88b8, 0);
  expect_equal(renderer_state.surface_mask_4b8278, 1);
  set_selected_surface_mode_47d1ca(1);
  expect_equal(renderer_global_state_snapshot().surface_mask_4b8278, 3);
  set_selected_surface_mode_47d1ca(2);
  expect_equal(renderer_global_state_snapshot().surface_mask_4b8278, 7);
  set_selected_surface_mode_47d1ca(3);
  expect_equal(renderer_global_state_snapshot().surface_mask_4b8278, 15);
  set_selected_surface_mode_47d1ca(4);
  renderer_state = renderer_global_state_snapshot();
  expect_equal(renderer_state.surface_mode_4b88b8, 4);
  expect_equal(renderer_state.surface_mask_4b8278, 15);
  set_selected_surface_mode_47d1ca(0x80000000U);
  expect_equal(renderer_global_state_snapshot().surface_mask_4b8278, 1);

  set_differential_global_value(0x004bcde8U, 0x11111111U);
  set_differential_global_value(0x004bcee4U, 0x22222222U);
  set_differential_global_value(0x004bcff0U, 0x33333333U);
  set_differential_global_value(0x004bd884U, 0x44444444U);
  set_differential_global_value(0x004bcff4U, 0x55555555U);
  set_differential_global_value(0x004bcff8U, 0x66666666U);
  set_differential_global_value(0x004bcffcU, 0x77777777U);
  set_differential_global_value(0x004bd000U, 0x88888888U);
  clear_text_conversion_state_483790();
  renderer_state = renderer_global_state_snapshot();
  for (const std::uint8_t byte : renderer_state.text_conversion_block_4bcde8) {
    expect_equal(byte, 0);
  }
  expect_equal(renderer_state.text_codepage_4bcff0, 0);
  expect_equal(renderer_state.text_wide_encoding_4bd884, 0);
  expect_equal(renderer_state.text_default_char_4bcff4, 0);
  expect_equal(renderer_state.text_lead_byte_1_4bcff8, 0);
  expect_equal(renderer_state.text_lead_byte_2_4bcffc, 0);
  expect_equal(renderer_state.text_lead_byte_3_4bd000, 0);

  expect_equal(resolve_code_page_4836e0(437), 437);
  expect_equal(global_state_snapshot().value_4bd004, 0);
  set_differential_global_value(0x004bccd0U, 936);
  expect_equal(resolve_code_page_4836e0(-4), 936);
  expect_equal(global_state_snapshot().value_4bccd0, 936);
  expect_equal(global_state_snapshot().value_4bd004, 1);
  expect_equal(resolve_code_page_4836e0(-5), 0xfffffffbU);
  expect_equal(global_state_snapshot().value_4bd004, 0);

  expect_equal(initialize_code_page_4834d0(936), 0U);
  auto text_state = renderer_global_state_snapshot();
  expect_equal(text_state.text_codepage_4bcff0, 936U);
  expect_equal(text_state.text_wide_encoding_4bd884, 1U);
  expect_equal(text_state.text_default_char_4bcff4, 0x804U);
  expect_equal(text_state.text_lead_byte_1_4bcff8, 0xa3daa3c1U);
  expect_equal(text_state.text_lead_byte_2_4bcffc, 0x20U);
  expect_equal(text_state.text_lead_byte_3_4bd000, 0U);
  expect_equal(text_state.text_conversion_block_4bcde8[0x42], 0x18U);
  expect_equal(text_state.text_conversion_block_4bcde8[0x62], 0x28U);
  expect_equal(text_state.text_case_mapping_4bcef0[0x41], 0x61U);
  expect_equal(text_state.text_case_mapping_4bcef0[0x61], 0x41U);
  expect_equal(text_state.text_mapping_api_mode_4bd018, 1U);
  expect_equal(text_state.text_string_type_api_mode_4bd020, 1U);

  set_differential_global_value(0x004bcef0U, 0x11223344U);
  expect_equal(initialize_code_page_4834d0(936), 0U);
  expect_equal(text_case_mapping_byte_4bcef0(0), 0x44U);

  expect_equal(initialize_code_page_4834d0(9999), 0xffffffffU);
  text_state = renderer_global_state_snapshot();
  expect_equal(text_state.text_codepage_4bcff0, 936U);
  expect_equal(global_state_snapshot().value_4bd004, 0U);
  return 0;
}
