#include <caocao/native/timing_wait.hpp>

#include <caocao/native/game_time.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeTimingDeadline = 0x004B1B18U;
constexpr std::uintptr_t kNativeTimingEpoch = 0x004B1B1CU;

std::uint32_t deadline_timing_deadline = 0;
std::uint32_t epoch = 0;

std::uint32_t __cdecl default_timing_tick() noexcept {
  return tick_count_divided_by_50();
}

void __cdecl default_timing_pump() noexcept {
  pump_window_message();
}

TimingTickEntry timing_tick_entry = &default_timing_tick;
TimingPumpEntry timing_pump_entry = &default_timing_pump;

std::uint32_t& timing_deadline_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeTimingDeadline);
  }
  return deadline_timing_deadline;
}

std::uint32_t& timing_epoch_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeTimingEpoch);
  }
  return epoch;
}

TimingTickEntry active_timing_tick_entry() noexcept {
  return native_image_is_mapped() ? &default_timing_tick : timing_tick_entry;
}

TimingPumpEntry active_timing_pump_entry() noexcept {
  return native_image_is_mapped() ? &default_timing_pump : timing_pump_entry;
}

std::uint32_t load_deadline(const void* timing) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, timing, sizeof(value));
  return value;
}

void store_deadline(void* timing, std::uint32_t value) noexcept {
  std::memcpy(timing, &value, sizeof(value));
}

}  // namespace

std::uint32_t timing_deadline() noexcept {
  return timing_deadline_storage();
}

void set_timing_deadline_start_global_timing_delay(std::uint32_t value) noexcept {
  timing_deadline_storage() = value;
}

void* timing_deadline_object() noexcept {
  return &timing_deadline_storage();
}

std::uint32_t timing_epoch() noexcept {
  return timing_epoch_storage();
}

void set_timing_epoch(std::uint32_t value) noexcept {
  timing_epoch_storage() = value;
}

TimingTickEntry get_timing_tick_entry() noexcept {
  return active_timing_tick_entry();
}

void set_timing_tick_entry(TimingTickEntry entry) noexcept {
  timing_tick_entry = entry;
}

TimingPumpEntry get_timing_pump_entry() noexcept {
  return active_timing_pump_entry();
}

void set_timing_pump_entry(TimingPumpEntry entry) noexcept {
  timing_pump_entry = entry;
}

void reset_timing_wait_dependencies() noexcept {
  timing_tick_entry = &default_timing_tick;
  timing_pump_entry = &default_timing_pump;
}

void capture_timing_epoch() noexcept {
  timing_epoch_storage() = active_timing_tick_entry()();
}

std::uint32_t elapsed_timing_ticks() noexcept {
  return active_timing_tick_entry()() - timing_epoch_storage();
}

void __fastcall set_timing_deadline_timing_wait(
    void* timing, void*, std::uint32_t amount) noexcept {
  store_deadline(timing, active_timing_tick_entry()() + amount);
}

void __fastcall set_timing_deadline_default_set_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_timing_wait(timing, nullptr, amount);
}

std::uint32_t __fastcall remaining_timing_ticks(
    const void* timing, void*) noexcept {
  const auto first_tick = active_timing_tick_entry()();
  const auto deadline = load_deadline(timing);
  const auto selected_tick =
      static_cast<std::int32_t>(first_tick) <
              static_cast<std::int32_t>(deadline)
          ? active_timing_tick_entry()()
          : deadline;
  return deadline - selected_tick;
}

bool __fastcall wait_timing_ready(
    const void* timing, void*) noexcept {
  return remaining_timing_ticks(timing, nullptr) == 0U;
}

void wait_for_timing() noexcept {
  while (!wait_timing_ready(timing_deadline_object(), nullptr)) {
    active_timing_pump_entry()();
  }
}

}  // namespace caocao::native
