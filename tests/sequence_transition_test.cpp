#include <caocao/native/game_globals.hpp>
#include <caocao/native/sequence_transition.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <string>
#include <vector>

namespace {

struct Fake {
  std::uint32_t open_result = 1;
  std::uint32_t size = 0;
  std::uint32_t previous_retry = 0;
  bool allocation_succeeds = true;
  std::uint32_t read_result = 0;
  std::uint32_t load_result = 1;
  std::array<std::uint8_t, 0x40> buffer{};
  std::vector<int> trace;
  std::vector<std::array<std::uint32_t, 4>> reads;
  std::array<char, 16> opened_name{};
  std::uint32_t freed = 0;
  std::size_t errors = 0;
  std::vector<std::string> error_arguments;
};

Fake fake;

void check(bool condition, int code) {
  if (!condition) std::exit(code);
}

std::uint32_t open_file(
    void* handle, const char* path, std::uint16_t mode) noexcept {
  *static_cast<std::uint32_t*>(handle) = fake.open_result != 0U ? 0x1234U : 0U;
  fake.trace.push_back(1);
  if (mode != 0U) std::exit(10);
  std::strncpy(fake.opened_name.data(), path, fake.opened_name.size() - 1U);
  return fake.open_result;
}

std::uint32_t file_size(void*) noexcept {
  fake.trace.push_back(2);
  return fake.size;
}

std::uint32_t swap_retry(std::uint32_t value) noexcept {
  fake.trace.push_back(value == 0U ? 3 : 4);
  return value == 0U ? fake.previous_retry : 0U;
}

std::uint32_t allocate(std::uint32_t size) noexcept {
  fake.trace.push_back(5);
  check(size == fake.size, 11);
  return fake.allocation_succeeds
             ? static_cast<std::uint32_t>(
                   reinterpret_cast<std::uintptr_t>(fake.buffer.data()))
             : 0U;
}

std::uint32_t read_file(
    void*, std::uint32_t offset, void* buffer,
    std::uint32_t size) noexcept {
  fake.trace.push_back(6);
  fake.reads.push_back({offset, static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(buffer)), size, fake.read_result});
  return fake.read_result;
}

std::uint32_t close_handle(void*) noexcept {
  fake.trace.push_back(7);
  return 1;
}

std::uint32_t load_sequence(
    std::uint8_t* sequence, const std::uint8_t* record) noexcept {
  fake.trace.push_back(8);
  check(sequence != nullptr && record == fake.buffer.data(), 12);
  return fake.load_result;
}

std::uint32_t release_handle(void*) noexcept {
  fake.trace.push_back(9);
  return 1;
}

void free_block(std::uint32_t block) noexcept {
  fake.trace.push_back(10);
  fake.freed = block;
}

void show_error(const char* text, const char* filename) noexcept {
  fake.trace.push_back(11);
  ++fake.errors;
  const auto allocation_error =
      static_cast<std::uint8_t>(text[0]) == 0xC4U;
  fake.error_arguments.push_back(
      allocation_error
          ? std::string{}
          : std::string(filename));
}

void install(
    std::uint8_t transition_byte,
    std::uint32_t open_result,
    std::uint32_t size,
    bool allocation_succeeds,
    std::uint32_t read_result,
    std::uint32_t load_result) {
  fake = {};
  fake.open_result = open_result;
  fake.size = size;
  fake.previous_retry = 0x55AAU;
  fake.allocation_succeeds = allocation_succeeds;
  fake.read_result = read_result;
  fake.load_result = load_result;
  caocao::native::sequence_transition_dependencies() = {
      &open_file,
      &file_size,
      &swap_retry,
      &allocate,
      &read_file,
      &close_handle,
      &load_sequence,
      &release_handle,
      &free_block,
      &show_error,
  };
  auto* const global = caocao::native::global_state_4b0770();
  std::fill(global, global + 0x10U, std::uint8_t{0});
  global[7] = transition_byte;
  caocao::native::sequence_transition_even_name_48b390() = {
      'R', '_', 'x', 'x', '.', 'E', 'E', 'X', 0};
  caocao::native::sequence_transition_odd_name_48b3a0() = {
      'S', '_', 'x', 'x', '.', 'E', 'E', 'X', 0};
}

bool trace_is(std::initializer_list<int> expected) {
  return fake.trace == std::vector<int>(expected);
}

}  // namespace

int main() {
  install(0U, 0U, 0U, true, 0U, 0U);
  check(caocao::native::refresh_sequence_record_417ed2() == 0U, 20);
  check(std::strcmp(fake.opened_name.data(), "R_00.EEX") == 0, 21);
  check(trace_is({1, 11, 9}), 22);
  check(fake.error_arguments == std::vector<std::string>{"R_00.EEX"}, 35);

  install(21U, 0U, 0U, true, 0U, 0U);
  check(caocao::native::refresh_sequence_record_417ed2() == 0U, 23);
  check(std::strcmp(fake.opened_name.data(), "S_10.EEX") == 0, 24);

  install(19U, 1U, 10U, false, 0U, 0U);
  check(caocao::native::refresh_sequence_record_417ed2() == 0U, 25);
  check(trace_is({1, 2, 3, 5, 4, 11, 9}), 26);
  check(fake.error_arguments == std::vector<std::string>{""}, 36);

  install(19U, 1U, 10U, true, 9U, 1U);
  check(caocao::native::refresh_sequence_record_417ed2() == 0U, 27);
  check(trace_is({1, 2, 3, 5, 4, 6, 7, 10, 11, 9}), 28);
  check(fake.error_arguments == std::vector<std::string>{"S_09.EEX"}, 37);
  check(fake.reads.size() == 1U && fake.reads[0][0] == 0U &&
            fake.reads[0][2] == 10U, 29);

  install(19U, 1U, 10U, true, 10U, 0U);
  check(caocao::native::refresh_sequence_record_417ed2() == 0U, 30);
  check(trace_is({1, 2, 3, 5, 4, 6, 7, 8, 10, 11, 9}), 31);
  check(fake.error_arguments == std::vector<std::string>{"S_09.EEX"}, 38);

  install(19U, 1U, 10U, true, 10U, 1U);
  check(caocao::native::refresh_sequence_record_417ed2() == 1U, 32);
  check(trace_is({1, 2, 3, 5, 4, 6, 7, 8, 9}), 33);
  check(fake.errors == 0U && fake.freed == 0U, 34);

  caocao::native::reset_sequence_transition_dependencies();
  return 0;
}
