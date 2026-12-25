#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/sequence_control_flow.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <initializer_list>
#include <vector>

namespace {

struct Fake {
  std::uint32_t reload_result = 0;
  std::vector<std::uint32_t> read_results;
  std::size_t read_index = 0;
  std::uint32_t state_result = 0;
  std::int32_t marked_index = -1;
  std::uint16_t marker_result = 0;
  std::uint16_t record_state = 0;
  std::size_t marker_calls = 0;
  std::size_t record_state_calls = 0;
  void* increment_object = nullptr;
  std::size_t increment_calls = 0;
  std::vector<int> trace;
};

Fake fake;

void check(bool condition, int code) {
  if (!condition) std::exit(code);
}

std::uint32_t __fastcall reload(void*, void*) noexcept {
  fake.trace.push_back(1);
  return fake.reload_result;
}

std::uint32_t __fastcall read_process_sequence_state(
    void*, void*, std::uint32_t terminal_scan,
    std::int32_t entry_index) noexcept {
  check(terminal_scan == 1U && entry_index == 0, 10);
  if (fake.read_index >= fake.read_results.size()) std::exit(11);
  fake.trace.push_back(fake.read_index == 0U ? 2 : 3);
  return fake.read_results[fake.read_index++];
}

std::uint32_t state_sequence_control_flow_dependencies(const void*) noexcept {
  fake.trace.push_back(4);
  return fake.state_result;
}

std::uint16_t marker_sequence_control_flow_dependencies(const void* object) noexcept {
  ++fake.marker_calls;
  const auto index = static_cast<std::int32_t>(
      (static_cast<const std::uint8_t*>(object) -
       static_cast<const std::uint8_t*>(
           caocao::native::status_record_object(0U))) /
      0x40U);
  return index == fake.marked_index ? fake.marker_result : 0U;
}

std::uint16_t record_state_process_sequence_status(const void*) noexcept {
  ++fake.record_state_calls;
  return fake.record_state;
}

std::uint32_t __cdecl refresh_install() noexcept {
  fake.trace.push_back(5);
  return 0;
}

void increment_sequence_control_flow_dependencies(void* object) noexcept {
  fake.trace.push_back(6);
  fake.increment_object = object;
  ++fake.increment_calls;
}

void virtual_reset_0(void*) noexcept {
  fake.trace.push_back(7);
}

std::uint32_t __fastcall begin_install(void*, void*) noexcept {
  fake.trace.push_back(8);
  return 0;
}

std::uint32_t __fastcall commit_install(void*, void*) noexcept {
  fake.trace.push_back(9);
  return 0;
}

void install(std::uint32_t reload_result,
             std::vector<std::uint32_t> reads,
             std::uint32_t state_result) {
  fake = {reload_result, std::move(reads), 0U, state_result};
  fake.trace.clear();
  caocao::native::sequence_control_flow_dependencies() = {
      &reload,
      &read_process_sequence_state,
      &state_sequence_control_flow_dependencies,
      &marker_sequence_control_flow_dependencies,
      &record_state_process_sequence_status,
      &refresh_install,
      &increment_sequence_control_flow_dependencies,
      &virtual_reset_0,
      &begin_install,
      &commit_install,
  };
  auto* const global = caocao::native::global_state();
  std::fill(global, global + 0x10U, std::uint8_t{0});
}

bool trace_is(std::initializer_list<int> expected) {
  return fake.trace == std::vector<int>(expected);
}

}  // namespace

int main() {
  std::array<std::uint8_t, 0x30> object{};

  install(0U, {}, 1U);
  check(caocao::native::process_sequence_control(
            object.data(), nullptr) == 0U, 20);
  check(trace_is({1, 4}), 21);

  install(1U, {2U}, 1U);
  check(caocao::native::process_sequence_control(
            object.data(), nullptr) == 2U, 22);
  check(trace_is({1, 2, 4}), 23);

  install(1U, {4U, 1U}, 0U);
  check(caocao::native::process_sequence_control(
            object.data(), nullptr) == 1U, 24);
  check(trace_is({1, 2, 6, 5, 7, 8, 9, 4, 3}), 25);
  check(reinterpret_cast<std::uintptr_t>(fake.increment_object) ==
            0x004B0770U &&
            fake.increment_calls == 1U, 26);

  install(0U, {4U}, 0U);
  check(caocao::native::process_sequence_control(
            object.data(), nullptr) == 4U, 27);
  check(trace_is({1, 4, 2, 6, 5, 7, 8, 9}), 28);

  install(1U, {4U, 4U}, 0U);
  check(caocao::native::process_sequence_control(
            object.data(), nullptr) == 4U, 29);
  check(trace_is({1, 2, 6, 5, 7, 8, 9, 4,
                  3, 6, 5, 7, 8, 9}), 30);
  check(fake.increment_calls == 2U, 31);

  install(0U, {4U}, 0U);
  check(caocao::native::process_sequence_control(
            object.data(), nullptr) == 4U, 33);
  check(reinterpret_cast<std::uintptr_t>(fake.increment_object) ==
            0x004B0770U, 34);

  install(1U, {}, 1U);
  fake.marked_index = 5;
  fake.marker_result = 0x8000U;
  fake.record_state = 2U;
  check(caocao::native::process_sequence_status(
            object.data(), nullptr) == 6U, 40);
  check(fake.marker_calls == 0x80U && fake.record_state_calls == 1U &&
            fake.trace.empty(), 41);

  install(1U, {}, 1U);
  fake.marked_index = 5;
  fake.marker_result = 0x8000U;
  fake.record_state = 1U;
  check(caocao::native::process_sequence_status(
            object.data(), nullptr) == 6U, 42);
  check(fake.record_state_calls == 2U && fake.trace.empty(), 43);

  install(1U, {}, 1U);
  fake.marked_index = 5;
  fake.marker_result = 0x8000U;
  fake.record_state = 0U;
  check(caocao::native::process_sequence_status(
            object.data(), nullptr) == 6U, 44);
  check(fake.record_state_calls == 3U && fake.trace.empty(), 45);

  install(1U, {2U}, 1U);
  fake.marked_index = 5;
  fake.marker_result = 0x7FFFU;
  fake.record_state = 2U;
  check(caocao::native::process_sequence_status(
            object.data(), nullptr) == 2U, 46);
  check(fake.record_state_calls == 0U && trace_is({1, 2, 4}), 47);

  install(0U, {}, 1U);
  fake.marked_index = 5;
  fake.marker_result = 0x8000U;
  fake.record_state = 3U;
  check(caocao::native::process_sequence_status(
            object.data(), nullptr) == 0U, 48);
  check(fake.record_state_calls == 3U && trace_is({1, 4}), 49);

  caocao::native::reset_sequence_control_flow_dependencies();
  return 0;
}
