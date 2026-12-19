#include <caocao/native/game_status.hpp>
#include <caocao/native/status_records.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>

namespace {

using namespace caocao::native;

std::array<std::uint16_t, 16> random_values{};
std::array<std::uint16_t, 16> validation_values{};
std::size_t random_count = 0U;
std::size_t validation_count = 0U;
bool validation_arguments_match = true;

void check(bool condition) {
  if (!condition) std::abort();
}

std::uint32_t __cdecl render_status_map() noexcept {
  return 0U;
}

std::uint32_t __cdecl scripted_random(std::uint32_t limit) noexcept {
  if (limit != 100U || random_count >= random_values.size()) return 0xffffU;
  return random_values[random_count++];
}

std::uint16_t __cdecl scripted_validation(
    std::uint16_t* x, std::uint16_t* y, std::uint32_t width,
    std::uint32_t height, std::uint32_t direction) noexcept {
  if (x == nullptr || y == nullptr || width != 3U || height != 3U ||
      direction != 4U || validation_count >= validation_values.size()) {
    validation_arguments_match = false;
    return 0xffffU;
  }
  return validation_values[validation_count++];
}

void reset_scripts() {
  random_values.fill(0U);
  validation_values.fill(0U);
  random_count = 0U;
  validation_count = 0U;
  validation_arguments_match = true;
  status_record_dependencies().render_status_map_428b05 =
      &render_status_map;
  status_record_dependencies().random_modulo_47fb13 = &scripted_random;
  status_record_dependencies().validate_map_footprint_42830a =
      &scripted_validation;
}

void set_word(std::uint32_t address, std::uint16_t value) {
  set_differential_game_status_word(address, value);
}

void seed_record(std::uint16_t index, std::uint16_t active,
                 std::uint16_t x, std::uint16_t y) {
  const auto base = 0x0049cf68U + static_cast<std::uint32_t>(index) * 0x40U;
  set_word(base + 0x28U, active);
  set_word(base + 0x04U, x);
  set_word(base + 0x06U, y);
}

void expect_candidate(std::uint16_t mode, std::uint16_t x,
                      std::uint16_t y) {
  std::uint16_t actual_x = 0xffffU;
  std::uint16_t actual_y = 0xffffU;
  choose_free_record_position_428dab(&actual_x, &actual_y, mode);
  check(actual_x == x && actual_y == y);
  check(validation_arguments_match);
}

}  // namespace

int main() {
  reset_scripts();
  seed_differential_game_status_state(0U, 0U);

  random_values[0] = 17U;
  random_values[1] = 29U;
  validation_values[0] = 0U;
  expect_candidate(0U, 17U, 29U);
  check(random_count == 2U && validation_count == 1U);

  reset_scripts();
  random_values[0] = 17U;
  random_values[1] = 29U;
  validation_values[0] = 0U;
  seed_record(0U, 0x0000U, 17U, 29U);
  seed_record(1U, 0x8000U, 18U, 29U);
  expect_candidate(1U, 17U, 29U);
  check(random_count == 2U && validation_count == 1U);

  reset_scripts();
  random_values[0] = 17U;
  random_values[1] = 29U;
  random_values[2] = 41U;
  random_values[3] = 43U;
  validation_values[0] = 0U;
  validation_values[1] = 0U;
  seed_record(0U, 0x8000U, 17U, 29U);
  expect_candidate(1U, 41U, 43U);
  check(random_count == 4U && validation_count == 2U);

  reset_scripts();
  random_values[0] = 17U;
  random_values[1] = 29U;
  random_values[2] = 51U;
  random_values[3] = 53U;
  validation_values[0] = 0U;
  validation_values[1] = 0U;
  seed_record(127U, 0x8001U, 17U, 29U);
  expect_candidate(1U, 51U, 53U);
  check(random_count == 4U && validation_count == 2U);

  reset_scripts();
  random_values[0] = 1U;
  random_values[1] = 2U;
  random_values[2] = 3U;
  random_values[3] = 4U;
  validation_values[0] = 0xffffU;
  validation_values[1] = 0U;
  expect_candidate(2U, 3U, 4U);
  check(random_count == 4U && validation_count == 2U);

  reset_scripts();
  random_values[0] = 65U;
  random_values[1] = 67U;
  validation_values[0] = 0U;
  expect_candidate(0xffffU, 65U, 67U);
  check(random_count == 2U && validation_count == 1U);

  reset_status_record_dependencies();
  return 0;
}
