#include <caocao/native/game_time.hpp>

#include <cstdint>

namespace {

std::uint32_t fixed_tick_count = 0;

std::uint32_t __stdcall get_fixed_tick_count() noexcept {
  return fixed_tick_count;
}

}  // namespace

int main() {
  using namespace caocao::native;
  const auto previous = get_tick_count_entry_function();
  if (previous == nullptr) return 1;
  set_get_tick_count_entry(&get_fixed_tick_count);

  fixed_tick_count = 0U;
  reset_game_speed();
  if (tick_count_divided_by_50() != 0U) return 2;
  fixed_tick_count = 49U;
  if (tick_count_divided_by_50() != 0U) return 3;
  fixed_tick_count = 50U;
  if (tick_count_divided_by_50() != 1U) return 4;
  fixed_tick_count = 0xffffffffU;
  if (tick_count_divided_by_50() != 0x051eb851U) return 5;

  fixed_tick_count = 100U;
  set_game_speed(GameSpeed::double_speed);
  if (game_speed() != GameSpeed::double_speed) return 6;
  fixed_tick_count = 150U;
  if (tick_count_divided_by_50() != 4U) return 7;

  set_game_speed(GameSpeed::triple_speed);
  fixed_tick_count = 175U;
  if (tick_count_divided_by_50() != 5U) return 8;

  set_game_speed(GameSpeed::half);
  fixed_tick_count = 275U;
  if (tick_count_divided_by_50() != 6U) return 9;

  set_game_speed(GameSpeed::normal);
  fixed_tick_count = 276U;
  if (tick_count_divided_by_50() != 6U) return 10;

  reset_game_speed();
  set_get_tick_count_entry(previous);
  return 0;
}
