#include <caocao/native/game_globals.hpp>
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
  std::vector<int> trace;
};

Fake fake;

void check(bool condition, int code) {
  if (!condition) std::exit(code);
}

std::uint32_t __fastcall reload_4100a1(void*, void*) noexcept {
  fake.trace.push_back(1);
  return fake.reload_result;
}

std::uint32_t __fastcall read_41084e(
    void*, void*, std::uint32_t terminal_scan,
    std::int32_t entry_index) noexcept {
  check(terminal_scan == 1U && entry_index == 0, 10);
  if (fake.read_index >= fake.read_results.size()) std::exit(11);
  fake.trace.push_back(fake.read_index == 0U ? 2 : 3);
  return fake.read_results[fake.read_index++];
}

std::uint32_t state_410950(const void*) noexcept {
  fake.trace.push_back(4);
  return fake.state_result;
}

std::uint32_t __cdecl refresh_417ed2() noexcept {
  fake.trace.push_back(5);
  return 0;
}

void increment_418e30(void* object) noexcept {
  fake.trace.push_back(6);
  auto* const byte = static_cast<std::uint8_t*>(object) + 7U;
  *byte = static_cast<std::uint8_t>(*byte + 1U);
}

void virtual_reset_0(void*) noexcept {
  fake.trace.push_back(7);
}

std::uint32_t __fastcall begin_417966(void*, void*) noexcept {
  fake.trace.push_back(8);
  return 0;
}

std::uint32_t __fastcall commit_417980(void*, void*) noexcept {
  fake.trace.push_back(9);
  return 0;
}

void install(std::uint32_t reload_result,
             std::vector<std::uint32_t> reads,
             std::uint32_t state_result) {
  fake = {reload_result, std::move(reads), 0U, state_result, {}};
  caocao::native::sequence_control_flow_dependencies() = {
      &reload_4100a1,
      &read_41084e,
      &state_410950,
      &refresh_417ed2,
      &increment_418e30,
      &virtual_reset_0,
      &begin_417966,
      &commit_417980,
  };
  auto* const global = caocao::native::global_state_4b0770();
  std::fill(global, global + 0x10U, std::uint8_t{0});
}

bool trace_is(std::initializer_list<int> expected) {
  return fake.trace == std::vector<int>(expected);
}

}  // namespace

int main() {
  std::array<std::uint8_t, 0x30> object{};

  install(0U, {}, 1U);
  check(caocao::native::process_sequence_control_4180c1(
            object.data(), nullptr) == 0U, 20);
  check(trace_is({1, 4}), 21);

  install(1U, {2U}, 1U);
  check(caocao::native::process_sequence_control_4180c1(
            object.data(), nullptr) == 2U, 22);
  check(trace_is({1, 2, 4}), 23);

  install(1U, {4U, 1U}, 0U);
  check(caocao::native::process_sequence_control_4180c1(
            object.data(), nullptr) == 1U, 24);
  check(trace_is({1, 2, 6, 5, 7, 8, 9, 4, 3}), 25);
  check(caocao::native::global_state_4b0770()[7] == 1U, 26);

  install(0U, {4U}, 0U);
  check(caocao::native::process_sequence_control_4180c1(
            object.data(), nullptr) == 4U, 27);
  check(trace_is({1, 4, 2, 6, 5, 7, 8, 9}), 28);

  install(1U, {4U, 4U}, 0U);
  check(caocao::native::process_sequence_control_4180c1(
            object.data(), nullptr) == 4U, 29);
  check(trace_is({1, 2, 6, 5, 7, 8, 9, 4,
                  3, 6, 5, 7, 8, 9}), 30);

  install(0U, {4U}, 0U);
  caocao::native::global_state_4b0770()[7] = 0xFFU;
  check(caocao::native::process_sequence_control_4180c1(
            object.data(), nullptr) == 4U, 31);
  check(caocao::native::global_state_4b0770()[7] == 0U, 32);

  caocao::native::reset_sequence_control_flow_dependencies();
  return 0;
}
