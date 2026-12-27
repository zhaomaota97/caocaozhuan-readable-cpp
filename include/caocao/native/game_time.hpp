#pragma once

#include <cstdint>

namespace caocao::native {

using GetTickCountEntry = std::uint32_t(__stdcall*)();

enum class GameSpeed : std::uint32_t {
  half = 50,
  normal = 100,
  double_speed = 200,
  triple_speed = 300,
  quintuple_speed = 500,
};

void set_get_tick_count_entry(GetTickCountEntry entry) noexcept;
GetTickCountEntry get_tick_count_entry_function() noexcept;

// Select the readable-host extension's global game clock rate. Changing the
// rate preserves the current virtual time, so animation deadlines remain
// monotonic instead of jumping backwards or far into the future.
void set_game_speed(GameSpeed speed) noexcept;
GameSpeed game_speed() noexcept;

// Restore normal speed and anchor the virtual clock to the current native
// millisecond reading. Intended for isolated tests and host initialization.
void reset_game_speed() noexcept;

std::uint32_t tick_count_divided_by_50() noexcept;

}  // namespace caocao::native
