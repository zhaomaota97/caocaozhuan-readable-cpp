#include <caocao/native/game_time.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstdint>
#include <mutex>

namespace caocao::native {

namespace {

std::uint32_t __stdcall system_get_tick_count() noexcept {
  return static_cast<std::uint32_t>(::GetTickCount());
}

GetTickCountEntry tick_count_entry = &system_get_tick_count;

struct GameSpeedClock {
  std::mutex mutex;
  std::uint32_t anchor_raw_milliseconds = 0U;
  std::uint32_t anchor_scaled_milliseconds = 0U;
  GameSpeed speed = GameSpeed::normal;
};

GameSpeedClock speed_clock;

std::uint32_t scaled_milliseconds_locked(std::uint32_t raw) noexcept {
  const auto elapsed = raw - speed_clock.anchor_raw_milliseconds;
  const auto percent = static_cast<std::uint32_t>(speed_clock.speed);
  const auto scaled_delta = static_cast<std::uint32_t>(
      (static_cast<std::uint64_t>(elapsed) * percent) / 100U);
  return speed_clock.anchor_scaled_milliseconds + scaled_delta;
}

bool valid_speed(GameSpeed speed) noexcept {
  switch (speed) {
    case GameSpeed::half:
    case GameSpeed::normal:
    case GameSpeed::double_speed:
    case GameSpeed::triple_speed:
    case GameSpeed::quintuple_speed:
      return true;
    default:
      return false;
  }
}

}  // namespace

void set_get_tick_count_entry(GetTickCountEntry entry) noexcept {
  tick_count_entry = entry;
}

GetTickCountEntry get_tick_count_entry_function() noexcept {
  return tick_count_entry;
}

void set_game_speed(GameSpeed speed) noexcept {
  if (!valid_speed(speed)) return;
  const auto raw = tick_count_entry();
  const std::lock_guard<std::mutex> lock(speed_clock.mutex);
  const auto scaled = scaled_milliseconds_locked(raw);
  speed_clock.anchor_raw_milliseconds = raw;
  speed_clock.anchor_scaled_milliseconds = scaled;
  speed_clock.speed = speed;
}

GameSpeed game_speed() noexcept {
  const std::lock_guard<std::mutex> lock(speed_clock.mutex);
  return speed_clock.speed;
}

void reset_game_speed() noexcept {
  const auto raw = tick_count_entry();
  const std::lock_guard<std::mutex> lock(speed_clock.mutex);
  speed_clock.anchor_raw_milliseconds = raw;
  speed_clock.anchor_scaled_milliseconds = 0U;
  speed_clock.speed = GameSpeed::normal;
}

std::uint32_t tick_count_divided_by_50() noexcept {
  const auto raw = tick_count_entry();
  const std::lock_guard<std::mutex> lock(speed_clock.mutex);
  return scaled_milliseconds_locked(raw) / 50U;
}

}  // namespace caocao::native
