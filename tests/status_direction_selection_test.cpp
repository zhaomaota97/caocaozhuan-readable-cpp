#include <caocao/native/game_status.hpp>
#include <caocao/native/status_occupancy.hpp>

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <sstream>

namespace {

std::array<std::uint16_t, 64> costs{};
std::uint16_t valid_mask = 0U;
std::string trace;

void expect_equal(std::uint32_t actual, std::uint32_t expected,
                  int line) {
  if (actual == expected) return;
  std::fprintf(stderr, "%d %u %u\n", line, expected, actual);
  std::abort();
}

std::uint32_t __fastcall query_container(
    void*, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  std::ostringstream output;
  output << "query=" << offset << ':' << first << ':' << count << ';';
  trace += output.str();
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      costs.data()));
}

std::uint16_t __cdecl read_map_word(std::uint32_t offset) noexcept {
  std::ostringstream output;
  output << "word=" << offset << ';';
  trace += output.str();
  return 8U;
}

std::uint16_t __cdecl validate(
    std::uint16_t* x, std::uint16_t* y, std::uint32_t width,
    std::uint32_t height, std::uint32_t direction) noexcept {
  std::ostringstream output;
  output << "validate=" << *x << ':' << *y << ':' << width << ':'
         << height << ':' << direction << ';';
  trace += output.str();
  *x = static_cast<std::uint16_t>(direction + 1U);
  *y = 1U;
  return ((valid_mask >> direction) & 1U) != 0U ? 0U : 0xffffU;
}

void reset(std::uint16_t base, std::uint16_t mask,
           std::uint16_t initial,
           const std::array<std::uint16_t, 4>& direction_costs) {
  trace.clear();
  costs.fill(0U);
  costs[0] = initial;
  for (std::uint16_t direction = 0U; direction < 4U; ++direction) {
    costs[8U + direction + 1U] = direction_costs[direction];
  }
  valid_mask = mask;
  auto& dependencies =
      caocao::native::status_occupancy_dependencies();
  dependencies.query_container_47fa40 = &query_container;
  dependencies.read_map_word_426bb6 = &read_map_word;
  dependencies.validate_footprint_42830a = &validate;
  caocao::native::set_status_direction_word_498058(base);
}

}  // namespace

int main() {
  reset(0U, 0x0fU, 0U, {0U, 0U, 0U, 0U});
  expect_equal(caocao::native::select_status_direction_42836e(
                   0U, 0U, 2U, 2U), 0xffffU, __LINE__);
  expect_equal(trace == "query=0:0:4;word=2;", 1U, __LINE__);

  reset(3U, 0x0fU, 9U, {7U, 5U, 5U, 4U});
  expect_equal(caocao::native::select_status_direction_42836e(
                   0U, 0U, 2U, 2U), 3U, __LINE__);

  reset(3U, 0x0fU, 9U, {4U, 5U, 5U, 4U});
  expect_equal(caocao::native::select_status_direction_42836e(
                   0U, 0U, 2U, 2U), 3U, __LINE__);

  reset(1U, 0x04U, 9U, {1U, 2U, 3U, 0U});
  expect_equal(caocao::native::select_status_direction_42836e(
                   0U, 0U, 2U, 2U), 2U, __LINE__);

  reset(0xffffU, 0x0fU, 4U, {1U, 2U, 3U, 2U});
  expect_equal(caocao::native::select_status_direction_42836e(
                   0U, 0U, 2U, 2U), 0U, __LINE__);

  reset(0U, 0U, 1U, {0U, 0U, 0U, 0U});
  expect_equal(caocao::native::select_status_direction_42836e(
                   0U, 0U, 2U, 2U), 0xffffU, __LINE__);

  caocao::native::reset_status_occupancy_dependencies();
  caocao::native::set_status_direction_word_498058(0U);
  return 0;
}
