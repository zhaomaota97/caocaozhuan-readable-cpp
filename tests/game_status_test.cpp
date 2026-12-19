#include <caocao/native/game_status.hpp>

#include <caocao/native/game_globals.hpp>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
void check(std::uint32_t actual, std::uint32_t expected) {
  if (actual != expected) std::abort();
}

std::uint16_t read_word(const std::uint8_t* bytes) {
  std::uint16_t value = 0;
  std::memcpy(&value, bytes, sizeof(value));
  return value;
}
}  // namespace

int main() {
  using namespace caocao::native;
  seed_differential_game_status_state(0x00426f52U, 1U);
  age_game_status_slots_426f52(3U);
  auto state = game_status_snapshot();
  check(state.age_bytes_498060[3], 0U);
  check(state.age_bytes_498060[0], 1U);
  check(state.age_bytes_498060[1], 0xffU);
  check(state.age_bytes_498060[2], 34U);
  check(state.age_bytes_498060[5], 0xffU);

  seed_differential_game_status_state(0x00426bd5U, 0U);
  reset_game_status_objects_426bd5();
  state = game_status_snapshot();
  for (std::size_t index = 0; index < 0x80; ++index) {
    const auto offset = index * 0x40;
    check(state.objects_49cf68[offset + 0x10], 0U);
    check(state.objects_49cf68[offset + 0x28], 0U);
    check(state.objects_49cf68[offset + 0x2e], 0U);
  }

  seed_differential_game_status_state(0x00426bd5U, 0U);
  check(reset_game_status_return_one_413652(), 1U);
  state = game_status_snapshot();
  for (std::size_t index = 0; index < 0x80; ++index) {
    const auto offset = index * 0x40;
    check(state.objects_49cf68[offset + 0x10], 0U);
    check(state.objects_49cf68[offset + 0x28], 0U);
    check(state.objects_49cf68[offset + 0x2e], 0U);
  }

  seed_differential_game_status_state(0x00426c32U, 0U);
  reset_game_status_426c32();
  state = game_status_snapshot();
  for (const auto value : state.state_bytes_49efb0) check(value, 0xffU);
  for (const auto value : state.age_bytes_498060) check(value, 0U);
  check(state.selected_word_49cee4, 0xffffU);

  seed_differential_game_status_state(0x00427040U, 0U);
  check(select_highest_status_slot_427040(), 14U);
  seed_differential_game_status_state(0x00427040U, 1U);
  check(select_highest_status_slot_427040(), 0U);
  seed_differential_game_status_state(0x00427040U, 2U);
  check(select_highest_status_slot_427040(), 3U);
  seed_differential_game_status_state(0x00427040U, 3U);
  check(select_highest_status_slot_427040(), 13U);
  seed_differential_game_status_state(0x00427040U, 4U);
  check(select_highest_status_slot_427040(), 5U);

  seed_differential_game_status_state(0x00427e77U, 0U);
  select_status_objects_427e77();
  check(selected_status_object_count_498074(), 0U);

  seed_differential_game_status_state(0x00427e77U, 1U);
  select_status_objects_427e77();
  check(selected_status_object_count_498074(), 4U);
  state = game_status_snapshot();
  check(state.selected_object_offsets_49efc0[0], 0x0000U);
  check(state.selected_object_offsets_49efc0[1], 0x0040U);
  check(state.selected_object_offsets_49efc0[2], 0x0fc0U);
  check(state.selected_object_offsets_49efc0[3], 0x1fc0U);

  seed_differential_game_status_state(0x00427e77U, 2U);
  select_status_objects_427e77();
  check(selected_status_object_count_498074(), 0x80U);
  state = game_status_snapshot();
  check(state.selected_object_offsets_49efc0[0x7f], 0x1fc0U);

  seed_differential_game_status_state(0x00427e77U, 3U);
  select_status_objects_427e77();
  check(selected_status_object_count_498074(), 0x40U);

  seed_differential_game_status_state(0x00427c37U, 0U);
  sort_status_objects_427c37();
  check(selected_status_object_count_498074(), 0U);

  seed_differential_game_status_state(0x00427c37U, 1U);
  sort_status_objects_427c37();
  state = game_status_snapshot();
  check(selected_status_object_count_498074(), 4U);
  check(state.selected_object_offsets_49efc0[0], 0x00c0U);
  check(state.selected_object_offsets_49efc0[1], 0x0040U);
  check(state.selected_object_offsets_49efc0[2], 0x0000U);
  check(state.selected_object_offsets_49efc0[3], 0x0080U);
  check(read_word(state.objects_49cf68.data() + 0x00U + 0x26U), 0x0022U);
  check(read_word(state.objects_49cf68.data() + 0x40U + 0x26U), 0x0008U);
  check(read_word(state.objects_49cf68.data() + 0x80U + 0x26U), 0x005bU);
  check(read_word(state.objects_49cf68.data() + 0xc0U + 0x26U), 0x0111U);

  const auto* selected_zero =
      static_cast<const std::uint8_t*>(selected_status_object(0U));
  const auto* selected_three =
      static_cast<const std::uint8_t*>(selected_status_object(3U));
  check(selected_zero != nullptr, 1U);
  check(selected_three != nullptr, 1U);
  check(read_word(selected_zero + 0x26U), 0x0111U);
  check(read_word(selected_three + 0x26U), 0x005bU);
  check(selected_status_object(4U) == nullptr, 1U);

  set_differential_global_value(0x00498070U, 0x00000003U);
  check(allocate_first_clear_bit_4284c5(), 2U);
  check(global_state_snapshot().value_498070, 0x00000007U);
  set_differential_global_value(0x00498070U, 0xffffffffU);
  check(allocate_first_clear_bit_4284c5(), 0xffffU);
  check(global_state_snapshot().value_498070, 0xffffffffU);

  seed_differential_status_word_table();
  reduce_status_word_table_427f8e();
  auto words = status_word_table_snapshot();
  for (std::size_t index = 0; index < words.size(); ++index) {
    const auto source = static_cast<std::uint16_t>(index * 40503U + 0x5a5aU);
    check(words[index], (source & 2U) >> 1U);
  }
  reduce_status_word_table_427f8e();
  words = status_word_table_snapshot();
  for (const auto value : words) check(value, 0U);
  return 0;
}
