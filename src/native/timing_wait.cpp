#include <caocao/native/timing_wait.hpp>

#include <caocao/native/game_time.hpp>
#include <caocao/native/input_queue.hpp>

#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t deadline_4b1b18 = 0;
std::uint32_t epoch_4b1b1c = 0;

std::uint32_t __cdecl default_timing_tick() noexcept {
  return tick_count_divided_by_50_47eb97();
}

void __cdecl default_timing_pump() noexcept {
  pump_window_message_47eac4();
}

TimingTickEntry timing_tick_entry = &default_timing_tick;
TimingPumpEntry timing_pump_entry = &default_timing_pump;

std::uint32_t load_deadline(const void* timing) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, timing, sizeof(value));
  return value;
}

void store_deadline(void* timing, std::uint32_t value) noexcept {
  std::memcpy(timing, &value, sizeof(value));
}

}  // namespace

std::uint32_t timing_deadline_4b1b18() noexcept {
  return deadline_4b1b18;
}

void set_timing_deadline_4b1b18(std::uint32_t value) noexcept {
  deadline_4b1b18 = value;
}

void* timing_deadline_object_4b1b18() noexcept {
  return &deadline_4b1b18;
}

std::uint32_t timing_epoch_4b1b1c() noexcept {
  return epoch_4b1b1c;
}

void set_timing_epoch_4b1b1c(std::uint32_t value) noexcept {
  epoch_4b1b1c = value;
}

TimingTickEntry get_timing_tick_entry() noexcept {
  return timing_tick_entry;
}

void set_timing_tick_entry(TimingTickEntry entry) noexcept {
  timing_tick_entry = entry;
}

TimingPumpEntry get_timing_pump_entry() noexcept {
  return timing_pump_entry;
}

void set_timing_pump_entry(TimingPumpEntry entry) noexcept {
  timing_pump_entry = entry;
}

void reset_timing_wait_dependencies() noexcept {
  timing_tick_entry = &default_timing_tick;
  timing_pump_entry = &default_timing_pump;
}

void capture_timing_epoch_42c4ac() noexcept {
  epoch_4b1b1c = timing_tick_entry();
}

std::uint32_t elapsed_timing_ticks_42c4bb() noexcept {
  return timing_tick_entry() - epoch_4b1b1c;
}

void __fastcall set_timing_deadline_42c45f(
    void* timing, void*, std::uint32_t amount) noexcept {
  store_deadline(timing, timing_tick_entry() + amount);
}

void __fastcall set_timing_deadline_403340(
    void* timing, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_42c45f(timing, nullptr, amount);
}

std::uint32_t __fastcall remaining_timing_ticks_42c479(
    const void* timing, void*) noexcept {
  const auto first_tick = timing_tick_entry();
  const auto deadline = load_deadline(timing);
  const auto selected_tick =
      static_cast<std::int32_t>(first_tick) <
              static_cast<std::int32_t>(deadline)
          ? timing_tick_entry()
          : deadline;
  return deadline - selected_tick;
}

bool __fastcall wait_timing_ready_42f7f0(
    const void* timing, void*) noexcept {
  return remaining_timing_ticks_42c479(timing, nullptr) == 0U;
}

void wait_for_timing_42c4e0() noexcept {
  while (!wait_timing_ready_42f7f0(&deadline_4b1b18, nullptr)) {
    timing_pump_entry();
  }
}

}  // namespace caocao::native
