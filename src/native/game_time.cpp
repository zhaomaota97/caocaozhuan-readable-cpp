#include <caocao/native/game_time.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {

namespace {

std::uint32_t __stdcall system_get_tick_count() noexcept {
  return static_cast<std::uint32_t>(::GetTickCount());
}

GetTickCountEntry tick_count_entry = &system_get_tick_count;

}  // namespace

void set_get_tick_count_entry(GetTickCountEntry entry) noexcept {
  tick_count_entry = entry;
}

GetTickCountEntry get_tick_count_entry_function() noexcept {
  return tick_count_entry;
}

std::uint32_t tick_count_divided_by_50_47eb97() noexcept {
  return tick_count_entry() / 50U;
}

}  // namespace caocao::native
