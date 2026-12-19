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
  if (tick_count_divided_by_50_47eb97() != 0U) return 2;
  fixed_tick_count = 49U;
  if (tick_count_divided_by_50_47eb97() != 0U) return 3;
  fixed_tick_count = 50U;
  if (tick_count_divided_by_50_47eb97() != 1U) return 4;
  fixed_tick_count = 0xffffffffU;
  if (tick_count_divided_by_50_47eb97() != 0x051eb851U) return 5;

  set_get_tick_count_entry(previous);
  return 0;
}
