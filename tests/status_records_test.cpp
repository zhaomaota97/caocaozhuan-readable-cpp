#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/status_records.hpp>

#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace {

using namespace caocao::native;

std::uint32_t render_calls = 0U;

void check(bool condition) {
  if (!condition) std::abort();
}

std::uint32_t __cdecl render_status_map() noexcept {
  ++render_calls;
  return 0U;
}

void set_word(std::uint32_t address, std::uint16_t value) {
  set_differential_game_status_word(address, value);
}

void set_u32(std::uint32_t address, std::uint32_t value) {
  set_differential_game_status_value(address, value);
}

void seed_record(std::uint16_t index, std::uint16_t identifier,
                 std::uint16_t active, std::uint16_t state,
                 std::uint16_t x, std::uint16_t y) {
  const auto base = 0x0049cf68U + static_cast<std::uint32_t>(index) * 0x40U;
  set_word(base + 0x28U, active);
  set_word(base + 0x3aU, identifier);
  set_word(base + 0x2eU, state);
  set_word(base + 0x1eU, x);
  set_word(base + 0x20U, y);
}

std::uint16_t record_word(std::uint16_t index, std::size_t offset) {
  const auto snapshot = game_status_snapshot();
  std::uint16_t value = 0U;
  std::memcpy(&value,
              snapshot.objects_49cf68.data() +
                  static_cast<std::size_t>(index) * 0x40U + offset,
              sizeof(value));
  return value;
}

std::uint32_t record_u32(std::uint16_t index, std::size_t offset) {
  const auto snapshot = game_status_snapshot();
  std::uint32_t value = 0U;
  std::memcpy(&value,
              snapshot.objects_49cf68.data() +
                  static_cast<std::size_t>(index) * 0x40U + offset,
              sizeof(value));
  return value;
}

}  // namespace

int main() {
  seed_differential_game_status_state(0x0042896aU, 0U);
  seed_record(0U, 0x1000U, 0x0001U, 0U, 0U, 0U);
  seed_record(5U, 0x1000U, 0x8001U, 2U, 0x0012U, 0x0034U);

  check(lookup_status_record_42896a(0x1000) == 5U);

  const std::uint16_t identifier[2] = {0x1000U, 0U};
  auto* coordinates = static_cast<std::uint32_t*>(
      status_record_coordinates_4289f8(identifier));
  check(coordinates == status_record_coordinates_49ced8());
  check(coordinates[0] == 0x0012U && coordinates[1] == 0x0034U);
  check(classify_status_record_428a69(identifier) == 3U);

  set_differential_game_status_value(0x0049cee4U, 0x1234U);
  check(clear_status_record_428b22(0x1000) == 0U);
  check(record_word(5U, 0x28U) == 0U);
  check(game_status_snapshot().selected_word_49cee4 == 0xffffU);

  seed_differential_game_status_state(0x0042896aU, 0U);
  seed_record(7U, 0x1001U, 0x8001U, 0U, 0U, 0U);
  set_word(0x0049cf68U + 7U * 0x40U + 0x1aU, 0xaaaaU);
  set_word(0x0049cf68U + 7U * 0x40U + 0x2cU, 0xbbbbU);
  set_word(0x0049cf68U + 7U * 0x40U + 0x2eU, 0xccccU);
  set_differential_byte_table_byte(0x1000U, 1U, 0x5aU);
  status_record_dependencies().render_status_map_428b05 =
      &render_status_map;
  render_calls = 0U;
  check(configure_status_record_428b87(0x1001, 0x1000, 9) == 0U);
  check(render_calls == 1U);
  check(record_word(7U, 0x1aU) == 0U);
  check(record_word(7U, 0x2cU) == 0x1000U);
  check(record_word(7U, 0x2eU) == 9U);
  check(record_word(7U, 0x2aU) == 0x005aU);
  check(record_u32(7U, 0x34U) == 0x00494920U);

  render_calls = 0U;
  check(configure_status_record_428b87(0x7777, 0x1000, 9) ==
        0xffffffffU);
  check(render_calls == 0U);

  const std::uint16_t missing[2] = {0x7777U, 0U};
  check(status_record_coordinates_4289f8(missing) == nullptr);
  check(classify_status_record_428a69(missing) == 0xffU);
  check(clear_status_record_428b22(0x7777) == 0xffffU);

  set_u32(0x0049cf68U + 7U * 0x40U + 0x2cU, 0x00091000U);
  check(configure_status_record_428b87(0x1001, -1, -1) == 0U);
  check(record_word(7U, 0x2cU) == 0x1000U);
  check(record_word(7U, 0x2eU) == 9U);

  seed_differential_game_status_state(0U, 0U);
  set_differential_game_status_word(0x0049cee4U, 0x1234U);
  auto* initializer_record = status_record_object_426aa8(9U);
  const auto initial_flags = record_word(9U, 0x28U);
  set_differential_byte_table_byte(0x1002U, 1U, 0x6dU);
  check(initialize_status_record_428c1e(
            0x1000U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 0x1002U,
            initializer_record) == 9U);
  check(game_status_snapshot().selected_word_49cee4 == 9U);
  check(record_word(9U, 0x00U) == 0U);
  check(record_word(9U, 0x02U) == 0U);
  check(record_word(9U, 0x04U) == 4U);
  check(record_word(9U, 0x06U) == 5U);
  check(record_word(9U, 0x08U) == 6U);
  check(record_word(9U, 0x0aU) == 7U);
  check(record_word(9U, 0x0cU) == 8U);
  check(record_word(9U, 0x0eU) == 9U);
  check(record_word(9U, 0x16U) == 0U);
  check(record_word(9U, 0x18U) == 0U);
  check(record_word(9U, 0x1aU) == 0U);
  check(record_word(9U, 0x1eU) == 0xffffU);
  check(record_word(9U, 0x20U) == 0xffffU);
  check(record_word(9U, 0x22U) == 0xffffU);
  check(record_word(9U, 0x24U) == 0xffffU);
  check(record_word(9U, 0x28U) ==
        static_cast<std::uint16_t>((initial_flags & 0xfffeU) | 1U));
  check(record_word(9U, 0x2aU) == 0x006dU);
  check(record_word(9U, 0x2cU) == 0x1002U);
  check(record_word(9U, 0x2eU) == 10U);
  check(record_word(9U, 0x30U) == 4U);
  check(record_u32(9U, 0x34U) == 0x00494932U);
  check(record_word(9U, 0x3cU) == 0xffffU);

  seed_differential_game_status_state(0U, 0U);
  set_differential_game_status_word(0x0049cee4U, 0x1234U);
  initializer_record = status_record_object_426aa8(9U);
  set_word(0x0049cf68U + 9U * 0x40U + 0x28U, 0xaaaaU);
  check(initialize_status_record_428c1e(
            0x1005U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0x1000U,
            initializer_record) == 9U);
  check(game_status_snapshot().selected_word_49cee4 == 0x1234U);
  check((record_word(9U, 0x28U) & 0x4001U) == 0x4001U);
  check(record_word(9U, 0x28U) == 0xeaabU);

  reset_status_record_dependencies();
  return 0;
}
